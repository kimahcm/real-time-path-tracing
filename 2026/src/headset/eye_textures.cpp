#include "headset/eye_textures.hpp"

#include <cstdint>
#include <stdexcept>
#include <vector>

namespace fpn {

EyeTextures::EyeTextures(int size) : size_(size) {
    const std::vector<std::uint8_t> black(static_cast<std::size_t>(size) * size * 3, 0);

    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    glGenTextures(1, &left_);
    glGenTextures(1, &right_);
    for (Eye eye : kEyes) {
        glBindTexture(GL_TEXTURE_2D, id(eye));
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, size, size, 0, GL_RGB, GL_UNSIGNED_BYTE, black.data());
    }
}

EyeTextures::~EyeTextures() {
    glDeleteTextures(1, &left_);
    glDeleteTextures(1, &right_);
}

void EyeTextures::update(const StereoFrame& frame) {
    for (Eye eye : kEyes) {
        const Image& image = frame.of(eye);
        if (image.width != size_ || image.height != size_) {
            throw std::invalid_argument("The image does not have the size of the eye texture");
        }
        glBindTexture(GL_TEXTURE_2D, id(eye));
        glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, size_, size_, GL_RGB, GL_UNSIGNED_BYTE, image.pixels.data());
    }
}

}  // namespace fpn
