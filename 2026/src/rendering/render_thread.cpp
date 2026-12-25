#include "rendering/render_thread.hpp"

#include <optional>
#include <utility>

namespace fpn {

namespace {

// Quality steps for a head that stays still. Maxwell starts again at every step, so
// they are few. To be tuned on the target machine.
constexpr float kQualitySteps[] = {1, 3, 5, 7};

}  // namespace

RenderThread::RenderThread(SceneRenderer& renderer, Latest<StereoPose>& poses, Latest<StereoFrame>& frames)
    : renderer_(renderer), poses_(poses), frames_(frames) {}

RenderThread::~RenderThread() { stop(); }

void RenderThread::start() {
    thread_ = std::jthread([this](std::stop_token stop) { run(stop); });
}

void RenderThread::stop() {
    if (thread_.joinable()) {
        thread_.request_stop();
        poses_.close();
        thread_.join();
    }
}

void RenderThread::run(std::stop_token stop) {
    while (poses_.wait() && !stop.stop_requested()) {
        // The first pair is only interrupted to close the program. Otherwise a head
        // that keeps moving would cancel every render and never see an image.
        bool hasImage = false;
        const auto mustStop = [&] { return stop.stop_requested() || (hasImage && poses_.hasNew()); };

        for (float quality : kQualitySteps) {
            if (!renderPair(quality, mustStop)) {
                break;
            }
            hasImage = true;
        }
    }
}

// Publishes the two images, or none.
bool RenderThread::renderPair(float quality, const std::function<bool()>& mustStop) {
    StereoFrame& frame = frames_.back();
    frame.pose = poses_.front();

    for (Eye eye : kEyes) {
        std::optional<Image> image = renderer_.render(frame.pose.of(eye), quality, mustStop);
        if (!image) {
            return false;
        }
        frame.of(eye) = std::move(*image);
    }
    frames_.publish();
    return true;
}

}  // namespace fpn
