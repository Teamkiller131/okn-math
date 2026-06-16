#include <okn/math/algebra/quat.hpp>

#include <okn/math/common/constants.hpp>
#include <cmath>

namespace okn::math {

auto Quat::operator*(const Quat& r) const noexcept -> Quat {
    return {
        w * r.x + x * r.w + y * r.z - z * r.y,
        w * r.y - x * r.z + y * r.w + z * r.x,
        w * r.z + x * r.y - y * r.x + z * r.w,
        w * r.w - x * r.x - y * r.y - z * r.z,
    };
}

auto Quat::operator*=(const Quat& r) noexcept -> Quat& {
    *this = (*this) * r;
    return *this;
}

auto Quat::length() const noexcept -> f32 {
    return std::sqrt(length_squared());
}

auto Quat::normalize() const -> Quat {
    const f32 len_sq = length_squared();
    if (len_sq <= 0.0f) { return identity(); }
    const f32 inv = 1.0f / std::sqrt(len_sq);
    return {x * inv, y * inv, z * inv, w * inv};
}

auto Quat::inverse() const noexcept -> Quat {
    const f32 len_sq = length_squared();
    if (len_sq <= 0.0f) { return identity(); }
    const f32 inv = 1.0f / len_sq;
    return {-x * inv, -y * inv, -z * inv, w * inv};  // conjugate / |q|^2
}

auto Quat::to_mat3() const noexcept -> Mat3 {
    const f32 xx = x * x, yy = y * y, zz = z * z;
    const f32 xy = x * y, xz = x * z, yz = y * z;
    const f32 wx = w * x, wy = w * y, wz = w * z;
    return {
        1.0f - 2.0f * (yy + zz), 2.0f * (xy - wz),        2.0f * (xz + wy),
        2.0f * (xy + wz),        1.0f - 2.0f * (xx + zz), 2.0f * (yz - wx),
        2.0f * (xz - wy),        2.0f * (yz + wx),        1.0f - 2.0f * (xx + yy),
    };
}

auto Quat::to_mat4() const noexcept -> Mat4 {
    const f32 xx = x * x, yy = y * y, zz = z * z;
    const f32 xy = x * y, xz = x * z, yz = y * z;
    const f32 wx = w * x, wy = w * y, wz = w * z;
    return {
        1.0f - 2.0f * (yy + zz), 2.0f * (xy - wz),        2.0f * (xz + wy),        0.0f,
        2.0f * (xy + wz),        1.0f - 2.0f * (xx + zz), 2.0f * (yz - wx),        0.0f,
        2.0f * (xz - wy),        2.0f * (yz + wx),        1.0f - 2.0f * (xx + yy), 0.0f,
        0.0f,                    0.0f,                    0.0f,                    1.0f,
    };
}

auto Quat::rotate(const Vec3& v) const noexcept -> Vec3 {
    // v' = v + 2w(q x v) + 2 q x (q x v), with q = (x,y,z) the vector part.
    const Vec3 q{x, y, z};
    const Vec3 t = Vec3::cross(q, v) * 2.0f;
    return v + t * w + Vec3::cross(q, t);
}

auto Quat::angle_z() const noexcept -> f32 {
    return std::atan2(2.0f * (w * z + x * y), 1.0f - 2.0f * (y * y + z * z));
}

auto Quat::identity() noexcept -> Quat {
    return {0.0f, 0.0f, 0.0f, 1.0f};
}

auto Quat::from_axis_angle(const Vec3& axis, f32 angle_rad) noexcept -> Quat {
    const Vec3 n = axis.normalized();
    const f32 half = angle_rad * 0.5f;
    const f32 s = std::sin(half);
    return {n.x * s, n.y * s, n.z * s, std::cos(half)};
}

// Intrinsic rotations applied X then Y then Z, i.e. q = qz * qy * qx, so a point
// is rotated about X first. (Yaw=Z, pitch=Y, roll=X convention.)
auto Quat::from_euler(f32 x_rad, f32 y_rad, f32 z_rad) noexcept -> Quat {
    const f32 hx = x_rad * 0.5f, hy = y_rad * 0.5f, hz = z_rad * 0.5f;
    const f32 cx = std::cos(hx), sx = std::sin(hx);
    const f32 cy = std::cos(hy), sy = std::sin(hy);
    const f32 cz = std::cos(hz), sz = std::sin(hz);
    return {
        sx * cy * cz - cx * sy * sz,
        cx * sy * cz + sx * cy * sz,
        cx * cy * sz - sx * sy * cz,
        cx * cy * cz + sx * sy * sz,
    };
}

auto Quat::slerp(const Quat& a, const Quat& b, f32 t) noexcept -> Quat {
    f32 d = a.dot(b);
    Quat end = b;
    if (d < 0.0f) { end = b.negate(); d = -d; }   // shortest path

    if (d > 0.9995f) {                              // nearly parallel -> lerp
        const Quat r{
            a.x + (end.x - a.x) * t,
            a.y + (end.y - a.y) * t,
            a.z + (end.z - a.z) * t,
            a.w + (end.w - a.w) * t,
        };
        return r.normalize();
    }

    const f32 theta_0 = std::acos(d);
    const f32 theta = theta_0 * t;
    const f32 sin_theta_0 = std::sin(theta_0);
    const f32 s0 = std::cos(theta) - d * std::sin(theta) / sin_theta_0;
    const f32 s1 = std::sin(theta) / sin_theta_0;
    return {
        a.x * s0 + end.x * s1,
        a.y * s0 + end.y * s1,
        a.z * s0 + end.z * s1,
        a.w * s0 + end.w * s1,
    };
}

auto Quat::operator==(const Quat& rhs) const noexcept -> bool {
    return x == rhs.x && y == rhs.y && z == rhs.z && w == rhs.w;
}
auto Quat::operator!=(const Quat& rhs) const noexcept -> bool { return !(*this == rhs); }

auto normalize(const Quat& q) -> Quat { return q.normalize(); }

} // namespace okn::math
