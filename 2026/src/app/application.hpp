#pragma once

#include <string>

#include "core/latest.hpp"
#include "core/motion_detector.hpp"
#include "core/stereo_frame.hpp"
#include "headset/headset.hpp"
#include "rendering/render_thread.hpp"
#include "rendering/scene_renderer.hpp"

namespace fpn {

// Puts the pieces together: the head goes to the renderer, and its images come back.
// Needs a current OpenGL context.
class Application {
public:
    Application(const std::string& licensePath, const std::string& scenePath);

    // One frame of the headset. It never waits for the renderer.
    void display();

    void recenter() { headset_.recenter(); }

private:
    // What the two threads share
    Latest<StereoPose> latestPose_;    // written here, read by the renderer
    Latest<StereoFrame> latestFrame_;  // written by the renderer, read here

    Headset headset_;
    MotionDetector motion_;
    StereoPose lastRequested_;
    bool hasRequested_ = false;

    SceneRenderer renderer_;
    RenderThread renderThread_;  // the last one, so that it stops before the rest
};

}  // namespace fpn
