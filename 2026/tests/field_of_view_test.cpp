#include <cmath>
#include <numbers>

#include "check.hpp"
#include "core/field_of_view.hpp"

using namespace fpn;

namespace {

bool near(float a, float b) { return std::abs(a - b) < 1e-5f; }

float degreesOfCamera(float film, float focalLength) {
    return 2 * std::atan(film / 2 / focalLength) * 180 / std::numbers::pi_v<float>;
}

}  // namespace

int main() {
    // 90 degrees: the film is twice as wide as the focal length
    CHECK(near(FieldOfView{1}.sizeAt(0.035f), 0.070f));

    // There and back: the film calculated for an angle gives that angle
    for (int degrees = 40; degrees <= 120; degrees += 10) {
        const float tangent = std::tan(degrees / 2.f * std::numbers::pi_v<float> / 180);
        const float film = FieldOfView{tangent}.sizeAt(0.035f);
        CHECK(std::abs(degreesOfCamera(film, 0.035f) - degrees) < 1e-3f);
    }

    // The eyes of a headset do not see the same on every side: nothing is left out
    const FieldOfView view = FieldOfView::covering(1.2f, 1.3f, 1.0f, 0.9f);
    CHECK(near(view.tangent, 1.3f));
}
