#pragma once

#include <cstddef>
#include <cstdint>
#include <vector>

namespace fpn {

// RGB, 8 bits per channel. The first row is the bottom one, as OpenGL expects.
struct Image {
    int width = 0;
    int height = 0;
    std::vector<std::uint8_t> pixels;

    // Copies an image whose first row is the top one, as renderers write it.
    static Image fromTopDown(const std::uint8_t* rgb, int width, int height);

    std::size_t rowSize() const { return static_cast<std::size_t>(width) * 3; }
};

}  // namespace fpn
