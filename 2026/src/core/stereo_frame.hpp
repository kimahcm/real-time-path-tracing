#pragma once

#include "core/image.hpp"
#include "core/pose.hpp"

namespace fpn {

// The images of both eyes, always together with the pose they were rendered from.
struct StereoFrame {
    StereoPose pose;
    Image left;
    Image right;

    Image& of(Eye eye) { return eye == Eye::Left ? left : right; }
    const Image& of(Eye eye) const { return eye == Eye::Left ? left : right; }
};

}  // namespace fpn
