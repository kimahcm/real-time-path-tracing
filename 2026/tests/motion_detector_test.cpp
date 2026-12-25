#include <numbers>

#include "check.hpp"
#include "core/motion_detector.hpp"

using namespace fpn;

namespace {

StereoPose head(const Vector3& axis, float degrees, const Vector3& position = {}) {
    const Pose pose{position, rotationAbout(axis, degrees * std::numbers::pi_v<float> / 180)};
    return {pose, pose};
}

constexpr Vector3 kAxes[] = {{1, 0, 0}, {0, 1, 0}, {0, 0, 1}};

}  // namespace

int main() {
    const MotionDetector detector;
    const StereoPose rest;

    CHECK(!detector.hasMoved(rest, rest));

    // The 2015 version did not detect any of these turns
    for (const Vector3& axis : kAxes) {
        for (int degrees = 6; degrees <= 180; ++degrees) {
            CHECK(detector.hasMoved(rest, head(axis, static_cast<float>(degrees))));
            CHECK(detector.hasMoved(rest, head(axis, static_cast<float>(-degrees))));
        }
        CHECK(!detector.hasMoved(rest, head(axis, 4)));  // timewarp is enough
    }

    // Displacement
    CHECK(detector.hasMoved(rest, head(kAxes[0], 0, {0, 0, 0.02f})));
    CHECK(!detector.hasMoved(rest, head(kAxes[0], 0, {0, 0, 0.001f})));

    // A head turns around the neck, and the eyes are displaced. The threshold for the
    // displacement must not go off before the one for the turn. Default distances of the
    // Oculus SDK: 8 cm in front of the neck and 7.5 cm above it.
    const auto nod = [](float degrees) {
        const Vector3 neckToEye{0, 0.075f, -0.0805f};
        StereoPose pose = head(kAxes[0], degrees);
        pose.left.position = pose.right.position = rotate(neckToEye, pose.left.orientation);
        return pose;
    };
    CHECK(!detector.hasMoved(nod(0), nod(4)));
    CHECK(detector.hasMoved(nod(0), nod(6)));

    // One eye is enough
    StereoPose onlyRight;
    onlyRight.right.position.x = 0.02f;
    CHECK(detector.hasMoved(rest, onlyRight));

    // A slow turn: no single step is above the threshold, but the sum is
    StereoPose lastRequested = rest;
    int requests = 0;
    for (int step = 1; step <= 300; ++step) {
        const StereoPose now = head(kAxes[1], step * 0.1f);
        if (detector.hasMoved(lastRequested, now)) {
            lastRequested = now;
            ++requests;
        }
    }
    CHECK(requests == 5 || requests == 6);  // thirty degrees, one render every five
}
