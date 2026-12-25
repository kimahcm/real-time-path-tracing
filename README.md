# VR real-time path tracing

My master's thesis for the Master in Computer Graphics, Virtual Reality and Simulation (2015), and the same program revised in 2026.

The idea was to look at a path-traced scene through an Oculus Rift DK2. One thread
follows the head and another one renders both eyes with Maxwell Fire, the interactive
engine of Maxwell Render. The difficulty is that the head moves much faster than the
renderer can answer.

I developed it during an internship at Next Limit, the makers of Maxwell.

| Folder | What it is |
|---|---|
| [`2015/`](2015) | The original source code, with only the useless comments removed, and the logs of its sessions |
| [`2026/`](2026) | The revision: new class model, faults corrected, tests |

## What was there

```
head pose → queue of poses → Maxwell (right eye 1 s, left eye 1 s) → two PNG files → queue of messages → textures
```

The images arrived, but late. The logs show it. In the session of
[`maxwellVR_22_8_115_3_11_52.log`](2015/data/log/maxwellVR_22_8_115_3_11_52.log) each
pair of images reached the headset between 4 and 23 seconds after its pose had been
captured. The delay grew while the head moved and shrank when it rested.

> The logs call their figure "Time to update Oculus", but it is not a delay. It is the
> moment when the pose was captured, in milliseconds since the program started. The delay
> is the time of the log entry minus that moment, with a resolution of one second.

The thesis already named two of the causes: poses arrived faster than they could be
rendered, so the delay accumulated, and every image went through the disk. It proposed that
the renderer and the headset should share memory, and the 2026 version starts from there. It
also considered one thread per eye, and warned that the two eyes could then show different
moments. That is why there is still a single render thread, which delivers both images
together.

## What was wrong, and what has changed

| 2015 | Consequence | 2026 |
|---|---|---|
| Every pose went into a queue, and the oldest was rendered first | The delay grew with every movement | Only the latest pose counts ([`latest.hpp`](2026/src/core/latest.hpp)) |
| The render could not be interrupted: `renderState` always returned `true` | One fixed second per eye, even if the head had already moved | It stops when there is a newer pose ([`maxwell_session.cpp`](2026/src/rendering/maxwell_session.cpp)) |
| The images went from one thread to the other as PNG files | Disk access and decoding for every image | They are read from the memory of the renderer |
| Timewarp received the current pose instead of the one the image was rendered from | There was nothing for it to correct | Each pair of images travels with its own pose ([`stereo_frame.hpp`](2026/src/core/stereo_frame.hpp)) |
| Turning the head was not detected, because the quaternion was rounded to whole numbers | Only moving the head asked for a new image | The angle between both orientations is measured ([`motion_detector.cpp`](2026/src/core/motion_detector.cpp)) |
| The camera went through Euler angles, in radians, that were read as degrees | A turn of 30° moved the camera about half a degree | The quaternion of the headset is used directly ([`pose.hpp`](2026/src/core/pose.hpp)) |
| The camera of Maxwell and the headset had different fields of view | The scene could look bigger or smaller than it was | The headset says what it needs and the film is calculated from it ([`field_of_view.hpp`](2026/src/core/field_of_view.hpp)) |
| The right image was stored in the first place, which the SDK reserves for the left eye | The code depended on the order of the eyes. In the tests of 2015 the stereo image was judged correct, and this could not be repeated | Everything that belongs to an eye is asked for by its name |
| New textures for every image, never deleted | Memory grew during the session | One texture per eye, updated in place |
| LibOVR was started after OpenGL | The SDK asks for the opposite | It is started first |

### The domain model

What the program is about, before any class. The ends without a number are one.

![Domain model](docs/domain-model.png)

### The class model

In 2015 two singletons did almost everything, and the rest were global variables. Now each
class has one job, and what does not depend on any SDK is on its own, so that it can be
tested.

| Folder | Classes | Depends on |
|---|---|---|
| `core` | `Pose`, `StereoPose`, `Image`, `StereoFrame`, `MotionDetector`, `FieldOfView`, `Latest` | Nothing |
| `rendering` | `RenderThread`, `SceneRenderer`, `MaxwellSession` | Maxwell |
| `headset` | `OculusRuntime`, `Headset`, `EyeTextures` | LibOVR, OpenGL |
| `app` | `Application` | All of them |

![Class diagram](docs/classes.png)

### One field of view for two SDKs

Oculus gives it as tangents, one per side. Maxwell does not have one: it has a film behind
a lens, like a real camera. Both say the same, because the tangent of the angle from the
centre to the edge is half the film divided by the focal length:

```
film = 2 × focal length × tangent
```

`FieldOfView` keeps the tangent. `Headset` fills it with the widest side, so that nothing
is left out, and tells the SDK that the images will have it. `SceneRenderer` turns it into
a square film. It wastes some pixels on the narrow sides: the alternative was to shift the
lens, but the headers of Maxwell do not say in which units.

### When a new image is asked for

When the head has turned five degrees or moved one centimetre since the last request.
Timewarp covers smaller turns without rendering, so a lower threshold would only throw
work away. The two values go together: a head turns around the neck, and five degrees
already displace the eyes almost one centimetre.

### How the two threads talk

`Latest<T>` is a triple buffer: one slot is being written, another one is being read, and
the third is swapped between them with a single atomic operation. The writer never waits,
and the reader never sees half a value. There are two: one takes the pose to the renderer,
and the other brings the pair of images back.

The first pair for a new pose is never interrupted. Otherwise a head that keeps moving
would cancel every render and never see an image. From then on the quality goes up in
steps, until the head moves again.

![Sequence diagram of the 2026 version](docs/sequence.png)

## Tests

They need CMake and a C++20 compiler, on any system:

```
cmake -S 2026 -B build
cmake --build build
ctest --test-dir build
```

| Test | What it checks |
|---|---|
| `pose` | If the head turns 30°, so does the camera, on the three axes |
| `motion_detector` | It detects turns and displacements, also slow ones, and leaves the small ones to timewarp |
| `field_of_view` | The film of the camera gives the angle that the headset asks for |
| `stereo_frame` | The image is not upside down and the eyes are not crossed |
| `latest` | The reader always gets the newest value, complete and in order, also with two threads |

`latest` also passes under ThreadSanitizer.

## What has not been checked

- **The application has not been run.** It needs Windows, a Rift DK2 and a Maxwell licence.
  It has been compiled, without linking, against the headers of the original SDKs. For the
  same reason there are no new timings.
- **The thresholds and the quality steps** are first values. They have to be tuned with the
  headset on.

## Building the application

The SDKs are not distributed here: Maxwell SDK 3.1.1.0, LibOVR 0.5, GLEW 1.12 and
GLUT 3.7.6. With them, on Windows:

```
cmake -S 2026 -B build -DBUILD_APP=ON -DSDK_INCLUDE_DIRS="..." -DSDK_LIBRARIES="..."
viewer <licence.lic> <scene.mxs>
```

## Credits

- The `2015/` folder leaves out what is not mine or was not part of the program: SDKs,
  libraries, scenes, compiled files and an early draft.
