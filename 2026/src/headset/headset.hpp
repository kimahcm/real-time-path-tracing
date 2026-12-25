#pragma once

#include "headset/eye_textures.hpp"

#include <OVR_CAPI.h>
#include <OVR_CAPI_GL.h>

#include "core/field_of_view.hpp"
#include "core/pose.hpp"

namespace fpn {

// The Oculus library. The SDK asks for it to be started before OpenGL.
class OculusRuntime {
public:
    OculusRuntime();
    ~OculusRuntime();

    OculusRuntime(const OculusRuntime&) = delete;
    OculusRuntime& operator=(const OculusRuntime&) = delete;
};

// An Oculus Rift DK2: tells where the eyes are and shows them a pair of images.
// Needs a current OpenGL context.
class Headset {
public:
    explicit Headset(int imageSize);
    ~Headset();

    Headset(const Headset&) = delete;
    Headset& operator=(const Headset&) = delete;

    // Every frame: beginFrame(), then eyePoses(), and show() at the end.
    void beginFrame();

    // Where each eye is now, with the distance between them already applied.
    StereoPose eyePoses() const;

    // What the images have to cover. Both eyes use the same, for the sake of simplicity:
    // the camera of the renderer looks straight ahead and sees the same on every side.
    FieldOfView fieldOfView() const { return fieldOfView_; }

    // Replaces the images on display.
    void update(const StereoFrame& frame) { textures_.update(frame); }

    // Shows the current images. "renderedFrom" is the pose they were rendered from.
    void show(const StereoPose& renderedFrom);

    void recenter();

private:
    void startTracking();
    void configureRendering();
    void dismissSafetyWarning();

    ovrHmd hmd_ = nullptr;
    FieldOfView fieldOfView_;
    ovrEyeRenderDesc eyes_[ovrEye_Count] = {};
    EyeTextures textures_;
};

}  // namespace fpn
