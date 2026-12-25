#pragma once

#include "core/pose.hpp"

namespace fpn {

// Decides whether the head has moved enough to be worth a new render.
//
// Small turns are left to timewarp, which corrects them without rendering. It does not
// correct displacements, but a head turns around the neck, and that also displaces the
// eyes: about one centimetre every five degrees. That is why both thresholds go together.
class MotionDetector {
public:
    static constexpr float kDefaultDegrees = 5.0f;
    static constexpr float kDefaultMetres = 0.010f;

    explicit MotionDetector(float degrees = kDefaultDegrees, float metres = kDefaultMetres);

    // "from" has to be the pose of the last render that was asked for, and not that
    // of the last frame: otherwise a slow movement would never be detected.
    bool hasMoved(const StereoPose& from, const StereoPose& to) const;

private:
    bool hasMoved(const Pose& from, const Pose& to) const;

    float radians_;
    float metres_;
};

}  // namespace fpn
