# VR real-time path tracing

My master's thesis for the Master in Computer Graphics, Virtual Reality and Simulation (2015), and the same program revised in 2026.

The idea was to look at a path-traced scene through an Oculus Rift DK2. One thread
follows the head and another one renders both eyes with Maxwell Fire, the interactive
engine of Maxwell Render. The problem it studies is how a renderer that
needs time can answer to a head that does not wait.

I developed it during an internship at Next Limit, the makers of Maxwell.

| Folder | What it is |
|---|---|
| [`2015/`](2015) | The original source code, with only the useless comments removed, and the logs of its sessions |
| [`2026/`](2026) | The revision: new class model, newest pose first, tests |

## How it worked in 2015

```
head pose → queue of poses → Maxwell (right eye 1 s, left eye 1 s) → two PNG files → queue of messages → textures
```

The whole chain worked, from the head to the image in front of each eye. The logs kept its
times: in the session of
[`maxwellVR_22_8_115_3_11_52.log`](2015/data/log/maxwellVR_22_8_115_3_11_52.log) each
pair of images reached the headset between 4 and 23 seconds after its pose had been
captured. The delay grew while the head moved and shrank when it rested.

The thesis identified the two main causes: poses arrived faster than they could be
rendered, so the delay accumulated, and every image went through the disk. It proposed that
the renderer and the headset should share memory, and the 2026 version starts from there. It
also considered one thread per eye, and warned that the two eyes could then show different
moments. That is why there is still a single render thread, which delivers both images
together.

## What has changed, and why

| 2015 | 2026 | Why |
|---|---|---|
| Every pose went into a queue and was rendered in order | Only the latest pose counts ([`latest.hpp`](2026/src/core/latest.hpp)) | The image answers to where the head is now |
| One fixed second of render per eye | The render stops when there is a newer pose ([`maxwell_session.cpp`](2026/src/rendering/maxwell_session.cpp)) | No time is spent on a position that the head has already left |
| The images went from one thread to the other as PNG files | They are read from the memory of the renderer | The disk is no longer in the way, as the thesis proposed |
| Timewarp received the current pose | Each pair of images travels with the pose it was rendered from ([`stereo_frame.hpp`](2026/src/core/stereo_frame.hpp)) | Timewarp can correct the difference between the two |
| Only moving the head asked for a new image, because the quaternion was rounded to whole numbers | The angle between both orientations is measured ([`motion_detector.cpp`](2026/src/core/motion_detector.cpp)) | Turning the head asks for a new image too |
| The camera went through Euler angles, in radians that were read as degrees | The quaternion of the headset is used directly ([`pose.hpp`](2026/src/core/pose.hpp)) | If the head turns 30°, so does the camera |
| Maxwell and the headset had different fields of view | The headset says what it needs and the film is calculated from it ([`field_of_view.hpp`](2026/src/core/field_of_view.hpp)) | The scene is seen at its real size |
| The eyes were told apart by their order | Everything that belongs to an eye is asked for by its name | The code does not depend on that order |
| New textures for every image | One texture per eye, updated in place | Memory stays constant during the session |
| LibOVR was started after OpenGL | It is started first | It is the order that the SDK asks for |

### The domain model

What the program is about, before any class. The ends without a number are one.

![Domain model](docs/domain-model.png)

### The class model

The version of 2015 was built around two singletons. Now each class has one job, and what
does not depend on any SDK is on its own, so that it can be tested.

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

## Status

- **2015:** run on a Rift DK2, during the thesis.
- **2026:** the core passes its tests on any system. The application compiles against the
  headers of the original SDKs. It has not been linked or run yet: that needs Windows, a
  Rift DK2 and a Maxwell licence, so there are no new timings.
- **Next step:** to tune the thresholds and the quality steps with the headset on.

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
