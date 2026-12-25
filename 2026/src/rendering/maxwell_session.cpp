#include "rendering/maxwell_session.hpp"

#include <cstdint>
#include <cstdio>
#include <utility>

namespace fpn {

namespace {

byte reportError(byte isError, const char* method, const char* error, const void*) {
    if (isError) {
        std::fprintf(stderr, "Maxwell: %s: %s\n", method, error);
    }
    return 0;
}

}  // namespace

MaxwellSession::MaxwellSession() : CmaxwellRender(reportError) { setInteractiveModeEnabled(true); }

std::optional<Image> MaxwellSession::run(int width, int height, const std::function<bool()>& mustStop) {
    display_ = nullptr;
    width_ = width;
    height_ = height;
    mustStop_ = &mustStop;
    image_.reset();
    stopped_ = false;
    failed_ = false;

    startRender();

    mustStop_ = nullptr;
    if (stopped_ || failed_) {
        return std::nullopt;
    }
    return std::exchange(image_, std::nullopt);
}

bool MaxwellSession::renderState(Cmessage message) {
    switch (message.id) {
        case Cmessage::START_RENDER:
            display_ = message.pStartRender->pUserDisplayRGB;
            break;
        case Cmessage::RENDER_FRAME:
            if (display_) {
                static_assert(sizeof(Crgb8) == 3);
                image_ = Image::fromTopDown(reinterpret_cast<const std::uint8_t*>(display_), width_, height_);
            }
            break;
        case Cmessage::RENDER_ERROR:
            failed_ = true;
            std::fprintf(stderr, "Maxwell: %s\n", message.pText->pString ? message.pText->pString : "unknown error");
            break;
        case Cmessage::RENDER_WARNING:
            std::fprintf(stderr, "Maxwell: %s\n", message.pText->pString ? message.pText->pString : "warning");
            break;
        default:
            break;
    }

    // END_PROCESS arrives when the work is over: from then on there is nothing to stop
    if (message.id != Cmessage::END_PROCESS && mustStop_ && (*mustStop_)()) {
        stopped_ = true;
    }
    return !stopped_;  // returning false is how Maxwell is asked to stop
}

}  // namespace fpn
