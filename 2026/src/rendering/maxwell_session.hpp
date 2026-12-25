#pragma once

#include <functional>
#include <optional>

#include <maxwellrender.h>

#include "core/image.hpp"

namespace fpn {

// Maxwell calls renderState() while it works. This class listens to those calls to
// copy the image and to tell the engine when to stop.
class MaxwellSession : public CmaxwellRender {
public:
    MaxwellSession();

    // Renders the active camera and blocks until it ends. mustStop() is asked at
    // every step. Returns nothing if the image is not complete.
    std::optional<Image> run(int width, int height, const std::function<bool()>& mustStop);

    bool renderState(Cmessage message) override;

private:
    const Crgb8* display_ = nullptr;  // owned by Maxwell, valid while it renders
    int width_ = 0;
    int height_ = 0;
    const std::function<bool()>* mustStop_ = nullptr;
    std::optional<Image> image_;
    bool stopped_ = false;
    bool failed_ = false;
};

}  // namespace fpn
