#pragma once

#include "core/geometry.hpp"

namespace fpn {

enum class Eye { Left, Right };

inline constexpr Eye kEyes[] = {Eye::Left, Eye::Right};

// Where something is and where it looks. As in OpenGL and in the Oculus SDK, with
// no rotation it looks towards -Z and its up is +Y.
struct Pose {
    Vector3 position;
    Quaternion orientation;

    Vector3 forward() const { return rotate({0, 0, -1}, orientation); }
    Vector3 up() const { return rotate({0, 1, 0}, orientation); }
};

struct StereoPose {
    Pose left;
    Pose right;

    Pose& of(Eye eye) { return eye == Eye::Left ? left : right; }
    const Pose& of(Eye eye) const { return eye == Eye::Left ? left : right; }
};

}  // namespace fpn
