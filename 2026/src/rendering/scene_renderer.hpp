#pragma once

#include <functional>
#include <optional>
#include <string>

#include "core/field_of_view.hpp"
#include "core/image.hpp"
#include "core/pose.hpp"
#include "rendering/maxwell_session.hpp"

namespace fpn {

// Renders a Maxwell scene from any pose.
class SceneRenderer {
public:
    SceneRenderer(const std::string& licensePath, int imageSize, FieldOfView fieldOfView);

    void load(const std::string& scenePath);

    // "quality" is the sampling level of Maxwell. Blocks until it is reached.
    // Returns nothing if mustStop() interrupted it.
    std::optional<Image> render(const Pose& pose, float quality, const std::function<bool()>& mustStop);

private:
    [[noreturn]] void fail(const std::string& what);

    int imageSize_;
    FieldOfView fieldOfView_;
    MaxwellSession session_;
    Cmaxwell::Ccamera camera_;
};

}  // namespace fpn
