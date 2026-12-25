#pragma once

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <GL/glew.h>

#include "core/stereo_frame.hpp"

namespace fpn {

// One OpenGL texture per eye, created once and updated with every new frame.
// Needs a current OpenGL context for as long as it lives.
class EyeTextures {
public:
    explicit EyeTextures(int size);
    ~EyeTextures();

    EyeTextures(const EyeTextures&) = delete;
    EyeTextures& operator=(const EyeTextures&) = delete;

    void update(const StereoFrame& frame);

    int size() const { return size_; }
    GLuint id(Eye eye) const { return eye == Eye::Left ? left_ : right_; }

private:
    int size_;
    GLuint left_ = 0;
    GLuint right_ = 0;
};

}  // namespace fpn
