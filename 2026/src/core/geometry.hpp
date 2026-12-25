#pragma once

namespace fpn {

struct Vector3 {
    float x = 0, y = 0, z = 0;
};

Vector3 operator+(const Vector3& a, const Vector3& b);
Vector3 operator-(const Vector3& a, const Vector3& b);
float length(const Vector3& v);

// Unit quaternion. The default one does not rotate.
struct Quaternion {
    float x = 0, y = 0, z = 0, w = 1;
};

Quaternion rotationAbout(const Vector3& unitAxis, float radians);
Vector3 rotate(const Vector3& v, const Quaternion& q);

// The angle, in radians, needed to go from one orientation to the other.
float angleBetween(const Quaternion& a, const Quaternion& b);

}  // namespace fpn
