#include "headset/headset.hpp"

#include <algorithm>
#include <stdexcept>

namespace fpn {

namespace {

ovrEyeType toOvr(Eye eye) { return eye == Eye::Left ? ovrEye_Left : ovrEye_Right; }

Pose fromOvr(const ovrPosef& pose) {
    const ovrVector3f& p = pose.Position;
    const ovrQuatf& q = pose.Orientation;
    return {{p.x, p.y, p.z}, {q.x, q.y, q.z, q.w}};
}

ovrPosef toOvr(const Pose& pose) {
    const Vector3& p = pose.position;
    const Quaternion& q = pose.orientation;
    return {{q.x, q.y, q.z, q.w}, {p.x, p.y, p.z}};
}

// The default view of each eye is wider on one side than on the other
FieldOfView fieldOfViewOf(ovrHmd hmd) {
    const auto of = [hmd](ovrEyeType eye) {
        const ovrFovPort& fov = hmd->DefaultEyeFov[eye];
        return FieldOfView::covering(fov.UpTan, fov.DownTan, fov.LeftTan, fov.RightTan).tangent;
    };
    return {std::max(of(ovrEye_Left), of(ovrEye_Right))};
}

ovrHmd openDevice() {
    ovrHmd hmd = ovrHmd_Create(0);
    if (!hmd) {
        hmd = ovrHmd_CreateDebug(ovrHmd_DK2);  // a virtual one, without tracking
    }
    if (!hmd) {
        throw std::runtime_error("Unable to open the headset");
    }
    return hmd;
}

}  // namespace

OculusRuntime::OculusRuntime() {
    if (!ovr_Initialize()) {
        throw std::runtime_error("Unable to initialize LibOVR");
    }
}

OculusRuntime::~OculusRuntime() { ovr_Shutdown(); }

Headset::Headset(int imageSize) : hmd_(openDevice()), fieldOfView_(fieldOfViewOf(hmd_)), textures_(imageSize) {
    try {
        startTracking();
        configureRendering();
        dismissSafetyWarning();
    } catch (...) {
        ovrHmd_Destroy(hmd_);
        throw;
    }
}

Headset::~Headset() { ovrHmd_Destroy(hmd_); }

void Headset::startTracking() {
    ovrHmd_ConfigureTracking(
        hmd_, ovrTrackingCap_Orientation | ovrTrackingCap_MagYawCorrection | ovrTrackingCap_Position, 0);
}

void Headset::configureRendering() {
    ovrGLConfig config = {};
    config.OGL.Header.API = ovrRenderAPI_OpenGL;
    config.OGL.Header.BackBufferSize = hmd_->Resolution;
    config.OGL.Header.Multisample = 1;
    config.OGL.Window = GetActiveWindow();
    config.OGL.DC = wglGetCurrentDC();

    if (!(hmd_->HmdCaps & ovrHmdCap_ExtendDesktop)) {
        // In direct mode, this SDK needs a first call to ovrHmd_GetEyePoses
        // before the window is attached.
        const ovrVector3f offsets[ovrEye_Count] = {};
        ovrPosef poses[ovrEye_Count];
        ovrHmd_GetEyePoses(hmd_, 0, offsets, poses, nullptr);
        ovrHmd_AttachToWindow(hmd_, config.OGL.Window, nullptr, nullptr);
    }

    ovrHmd_SetEnabledCaps(hmd_, ovrHmdCap_LowPersistence | ovrHmdCap_DynamicPrediction);

    // The images are rendered with this field of view, so the headset has to know it
    const float t = fieldOfView_.tangent;
    const ovrFovPort fov[ovrEye_Count] = {{t, t, t, t}, {t, t, t, t}};

    if (!ovrHmd_ConfigureRendering(hmd_, &config.Config,
                                   ovrDistortionCap_TimeWarp | ovrDistortionCap_Overdrive,
                                   fov, eyes_)) {
        throw std::runtime_error("Unable to configure the distortion renderer");
    }
}

void Headset::dismissSafetyWarning() {
    ovrHSWDisplayState warning;
    ovrHmd_GetHSWDisplayState(hmd_, &warning);
    if (warning.Displayed) {
        ovrHmd_DismissHSWDisplay(hmd_);
    }
}

void Headset::beginFrame() { ovrHmd_BeginFrame(hmd_, 0); }

StereoPose Headset::eyePoses() const {
    const ovrVector3f offsets[ovrEye_Count] = {eyes_[ovrEye_Left].HmdToEyeViewOffset,
                                               eyes_[ovrEye_Right].HmdToEyeViewOffset};
    ovrPosef poses[ovrEye_Count];
    ovrHmd_GetEyePoses(hmd_, 0, offsets, poses, nullptr);
    return {fromOvr(poses[ovrEye_Left]), fromOvr(poses[ovrEye_Right])};
}

void Headset::show(const StereoPose& renderedFrom) {
    ovrPosef poses[ovrEye_Count];
    ovrTexture textures[ovrEye_Count];

    for (Eye eye : kEyes) {
        const ovrEyeType i = toOvr(eye);
        poses[i] = toOvr(renderedFrom.of(eye));

        ovrGLTexture texture = {};
        texture.OGL.Header.API = ovrRenderAPI_OpenGL;
        texture.OGL.Header.TextureSize = {textures_.size(), textures_.size()};
        texture.OGL.Header.RenderViewport = {{0, 0}, texture.OGL.Header.TextureSize};
        texture.OGL.TexId = textures_.id(eye);
        textures[i] = texture.Texture;
    }

    // Timewarp corrects the turn of the head between these poses and the current one
    ovrHmd_EndFrame(hmd_, poses, textures);

    // The distortion renderer of this SDK leaves its own shader bound
    glUseProgram(0);
}

void Headset::recenter() { ovrHmd_RecenterPose(hmd_); }

}  // namespace fpn
