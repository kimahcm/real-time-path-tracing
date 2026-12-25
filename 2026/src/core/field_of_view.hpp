#pragma once

#include <algorithm>

namespace fpn {

// How much is seen, the same in the four directions. It is kept as a tangent, that of
// the angle between the centre of the view and its edge, because it is what a headset
// and a camera have in common:
//
//   headset   gives the tangents directly
//   camera    tangent = (film size / 2) / focal length
struct FieldOfView {
    float tangent = 1;  // 90 degrees from edge to edge

    // The smallest one that contains a view with a different tangent on each side.
    static FieldOfView covering(float up, float down, float left, float right) {
        return {std::max({up, down, left, right})};
    }

    // Side of the square that is seen at a distance. At the focal length of a camera,
    // it is the size of its film.
    float sizeAt(float distance) const { return 2 * tangent * distance; }
};

}  // namespace fpn
