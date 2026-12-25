#include "check.hpp"
#include "core/stereo_frame.hpp"

using namespace fpn;

int main() {
    // Two columns and three rows, numbered from the top
    const std::uint8_t topDown[] = {
        1, 1, 1, 2, 2, 2,  //
        3, 3, 3, 4, 4, 4,  //
        5, 5, 5, 6, 6, 6,
    };
    const Image image = Image::fromTopDown(topDown, 2, 3);

    CHECK(image.width == 2 && image.height == 3);
    CHECK(image.pixels.size() == 18);
    // Upside down for OpenGL, but not mirrored
    CHECK(image.pixels[0] == 5 && image.pixels[3] == 6);
    CHECK(image.pixels[6] == 3 && image.pixels[9] == 4);
    CHECK(image.pixels[12] == 1 && image.pixels[15] == 2);

    // Each eye gets its own image. In 2015 they were crossed.
    StereoFrame frame;
    frame.of(Eye::Left) = image;
    CHECK(frame.left.width == 2);
    CHECK(frame.right.width == 0);
}
