#include "core/geometry.hpp"

#include <cmath>

namespace fpn {

namespace {

Vector3 cross(const Vector3& a, const Vector3& b) {
    return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x};
}

Vector3 scaled(const Vector3& v, float k) { return {v.x * k, v.y * k, v.z * k}; }

}  // namespace

Vector3 operator+(const Vector3& a, const Vector3& b) { return {a.x + b.x, a.y + b.y, a.z + b.z}; }
Vector3 operator-(const Vector3& a, const Vector3& b) { return {a.x - b.x, a.y - b.y, a.z - b.z}; }

float length(const Vector3& v) { return std::sqrt(v.x * v.x + v.y * v.y + v.z * v.z); }

Quaternion rotationAbout(const Vector3& unitAxis, float radians) {
    const float s = std::sin(radians / 2);
    return {unitAxis.x * s, unitAxis.y * s, unitAxis.z * s, std::cos(radians / 2)};
}

Vector3 rotate(const Vector3& v, const Quaternion& q) {
    const Vector3 axis{q.x, q.y, q.z};
    const Vector3 t = scaled(cross(axis, v), 2);
    return v + scaled(t, q.w) + cross(axis, t);
}

float angleBetween(const Quaternion& a, const Quaternion& b) {
    // The relative rotation, conjugate(a) * b. atan2 is precise for small angles,
    // where acos is not, and the absolute value makes q and -q the same rotation.
    const Vector3 va{-a.x, -a.y, -a.z};
    const Vector3 vb{b.x, b.y, b.z};
    const Vector3 v = scaled(vb, a.w) + scaled(va, b.w) + cross(va, vb);
    const float w = a.w * b.w - (va.x * vb.x + va.y * vb.y + va.z * vb.z);
    return 2 * std::atan2(length(v), std::abs(w));
}

}  // namespace fpn
