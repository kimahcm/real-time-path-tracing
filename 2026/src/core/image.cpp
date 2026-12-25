#include "core/image.hpp"

#include <algorithm>

namespace fpn {

Image Image::fromTopDown(const std::uint8_t* rgb, int width, int height) {
    Image image{width, height, {}};
    const std::size_t row = image.rowSize();
    image.pixels.resize(row * height);
    for (int y = 0; y < height; ++y) {
        std::copy_n(rgb + y * row, row, image.pixels.data() + (height - 1 - y) * row);
    }
    return image;
}

}  // namespace fpn
