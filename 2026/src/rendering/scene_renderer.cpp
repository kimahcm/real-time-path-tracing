#include "rendering/scene_renderer.hpp"

#include <stdexcept>

namespace fpn {

namespace {

// The camera of the 2015 version, except for the film. Lengths in metres.
constexpr double kShutter = 1.0 / 500.0;
constexpr float kFocalLength = 0.035f;
constexpr double kIso = 100;
constexpr double kFStop = 8;

}  // namespace

SceneRenderer::SceneRenderer(const std::string& licensePath, int imageSize, FieldOfView fieldOfView)
    : imageSize_(imageSize), fieldOfView_(fieldOfView) {
    if (session_.initLicensing(licensePath.c_str()) != 0) {
        fail("Unable to read the Maxwell licence");
    }
    if (session_.requestLicense("maxwell_node") != 0) {
        fail("Maxwell licence refused");
    }
}

void SceneRenderer::load(const std::string& scenePath) {
    if (!session_.readMXS(scenePath.c_str())) {
        fail("Unable to read the scene " + scenePath);
    }

    // Maxwell has no field of view, but a film behind a lens
    const double film = fieldOfView_.sizeAt(kFocalLength);
    camera_ = session_.addCamera("eye", 1, kShutter, film, film, kIso, "CIRCULAR", 30, 6, 25,
                                 imageSize_, imageSize_, 1.0);
    camera_.setActive();

    // RS0 is the interactive engine, Maxwell Fire
    session_.setRenderParameter("ENGINE", 3, "RS0");
    const dword threads = 2;
    session_.setRenderParameter("NUM THREADS", sizeof(threads), &threads);

    // The image is read from memory, so nothing has to be written to the disk
    const byte yes = 1;
    session_.setRenderParameter("DO NOT SAVE IMAGE FILE", sizeof(yes), &yes);
    session_.setRenderParameter("DO NOT SAVE MXI FILE", sizeof(yes), &yes);
}

std::optional<Image> SceneRenderer::render(const Pose& pose, float quality,
                                           const std::function<bool()>& mustStop) {
    const Vector3 target = pose.position + pose.forward();
    const Vector3 up = pose.up();

    Cpoint from, to;
    Cvector upwards;
    from.assign(pose.position.x, pose.position.y, pose.position.z);
    to.assign(target.x, target.y, target.z);
    upwards.assign(up.x, up.y, up.z);
    camera_.setStep(0, from, to, upwards, kFocalLength, kFStop, false);

    session_.setRenderParameter("SAMPLING LEVEL", sizeof(quality), &quality);
    return session_.run(imageSize_, imageSize_, mustStop);
}

void SceneRenderer::fail(const std::string& what) {
    const char* detail = session_.getLastErrorString();
    throw std::runtime_error(detail ? what + ": " + detail : what);
}

}  // namespace fpn
