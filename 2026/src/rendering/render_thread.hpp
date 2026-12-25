#pragma once

#include <functional>
#include <stop_token>
#include <thread>

#include "core/latest.hpp"
#include "core/stereo_frame.hpp"
#include "rendering/scene_renderer.hpp"

namespace fpn {

// Renders both eyes from the latest pose, over and over, in its own thread.
class RenderThread {
public:
    RenderThread(SceneRenderer& renderer, Latest<StereoPose>& poses, Latest<StereoFrame>& frames);
    ~RenderThread();

    void start();

    // Interrupts the render and waits for the thread. To be called from the thread
    // that writes the poses.
    void stop();

private:
    void run(std::stop_token stop);
    bool renderPair(float quality, const std::function<bool()>& mustStop);

    SceneRenderer& renderer_;
    Latest<StereoPose>& poses_;
    Latest<StereoFrame>& frames_;
    std::jthread thread_;
};

}  // namespace fpn
