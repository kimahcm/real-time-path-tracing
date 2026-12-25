#include "core/motion_detector.hpp"

#include <numbers>

namespace fpn {

MotionDetector::MotionDetector(float degrees, float metres)
    : radians_(degrees * std::numbers::pi_v<float> / 180), metres_(metres) {}

bool MotionDetector::hasMoved(const StereoPose& from, const StereoPose& to) const {
    return hasMoved(from.left, to.left) || hasMoved(from.right, to.right);
}

bool MotionDetector::hasMoved(const Pose& from, const Pose& to) const {
    return angleBetween(from.orientation, to.orientation) > radians_ ||
           length(to.position - from.position) > metres_;
}

}  // namespace fpn
