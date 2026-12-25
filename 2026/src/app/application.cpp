#include "app/application.hpp"

namespace fpn {

namespace {

constexpr int kImageSize = 1024;

}  // namespace

Application::Application(const std::string& licensePath, const std::string& scenePath)
    : headset_(kImageSize),
      renderer_(licensePath, kImageSize, headset_.fieldOfView()),
      renderThread_(renderer_, latestPose_, latestFrame_) {
    renderer_.load(scenePath);
    renderThread_.start();
}

void Application::display() {
    headset_.beginFrame();

    const StereoPose now = headset_.eyePoses();
    if (!hasRequested_ || motion_.hasMoved(lastRequested_, now)) {
        latestPose_.back() = now;
        latestPose_.publish();
        lastRequested_ = now;
        hasRequested_ = true;
    }

    if (latestFrame_.refresh()) {
        headset_.update(latestFrame_.front());
    }

    // An image is never shown as if it were current: it goes with its own pose
    headset_.show(latestFrame_.front().pose);
}

}  // namespace fpn
