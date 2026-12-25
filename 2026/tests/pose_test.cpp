#include <cmath>
#include <initializer_list>
#include <numbers>

#include "check.hpp"
#include "core/pose.hpp"

using namespace fpn;

namespace {

float radians(float degrees) { return degrees * std::numbers::pi_v<float> / 180; }

bool near(const Vector3& a, const Vector3& b) { return length(a - b) < 1e-5f; }

Pose turned(const Vector3& axis, float degrees) { return {{}, rotationAbout(axis, radians(degrees))}; }

constexpr Vector3 kX{1, 0, 0}, kY{0, 1, 0}, kZ{0, 0, 1};

}  // namespace

int main() {
    const float s = std::sin(radians(30)), c = std::cos(radians(30));

    // At rest
    CHECK(near(Pose{}.forward(), {0, 0, -1}));
    CHECK(near(Pose{}.up(), {0, 1, 0}));

    // The 2015 camera turned about half a degree in these three cases
    CHECK(near(turned(kX, 30).forward(), {0, s, -c}));  // looking up
    CHECK(near(turned(kX, 30).up(), {0, c, s}));
    CHECK(near(turned(kY, 30).forward(), {-s, 0, -c}));  // looking left
    CHECK(near(turned(kY, 30).up(), {0, 1, 0}));
    CHECK(near(turned(kZ, 30).forward(), {0, 0, -1}));  // tilting the head
    CHECK(near(turned(kZ, 30).up(), {-s, c, 0}));

    // Straight up, where Euler angles have a singularity
    CHECK(near(turned(kX, 90).forward(), {0, 1, 0}));

    // The angle between two orientations, small ones included
    for (float degrees : {0.01f, 0.5f, 1.f, 30.f, 90.f, 179.f}) {
        const float angle = angleBetween({}, turned(kY, degrees).orientation);
        CHECK(std::abs(angle - radians(degrees)) < 1e-4f);
    }

    // q and -q are the same orientation
    const Quaternion q = turned(kX, 40).orientation;
    CHECK(angleBetween(q, {-q.x, -q.y, -q.z, -q.w}) < 1e-4f);
}
