#include <okn/math/algebra/transform.hpp>

#include <cmath>

namespace okn::math {

auto Transform::to_mat4() const noexcept -> Mat4 {
    // World = Translate * Rotate * Scale (scale applied first to the point).
    return Mat4::translation(position) * rotation.to_mat4() * Mat4::scaling(scale);
}

auto Transform::from_mat4(const Mat4& m) -> Transform {
    Transform out;
    out.position = {m.get(0, 3), m.get(1, 3), m.get(2, 3)};

    // Scale = length of each basis column.
    const Vec3 c0{m.get(0, 0), m.get(1, 0), m.get(2, 0)};
    const Vec3 c1{m.get(0, 1), m.get(1, 1), m.get(2, 1)};
    const Vec3 c2{m.get(0, 2), m.get(1, 2), m.get(2, 2)};
    f32 sx = c0.length();
    const f32 sy = c1.length();
    const f32 sz = c2.length();

    // If the basis is left-handed (negative determinant), fold the sign into sx
    // so the extracted rotation stays a proper (right-handed) rotation.
    if (m.upper_left3().determinant() < 0.0f) { sx = -sx; }
    out.scale = {sx, sy, sz};

    // Rotation = basis with scale divided out, converted to a quaternion.
    const f32 ix = (sx != 0.0f) ? 1.0f / sx : 0.0f;
    const f32 iy = (sy != 0.0f) ? 1.0f / sy : 0.0f;
    const f32 iz = (sz != 0.0f) ? 1.0f / sz : 0.0f;
    const f32 r00 = c0.x * ix, r10 = c0.y * ix, r20 = c0.z * ix;
    const f32 r01 = c1.x * iy, r11 = c1.y * iy, r21 = c1.z * iy;
    const f32 r02 = c2.x * iz, r12 = c2.y * iz, r22 = c2.z * iz;

    // Trace-based rotation-matrix -> quaternion.
    const f32 trace = r00 + r11 + r22;
    Quat q;
    if (trace > 0.0f) {
        f32 s = std::sqrt(trace + 1.0f) * 2.0f;  // s = 4*w
        q.w = 0.25f * s;
        q.x = (r21 - r12) / s;
        q.y = (r02 - r20) / s;
        q.z = (r10 - r01) / s;
    } else if (r00 > r11 && r00 > r22) {
        f32 s = std::sqrt(1.0f + r00 - r11 - r22) * 2.0f;  // s = 4*x
        q.w = (r21 - r12) / s;
        q.x = 0.25f * s;
        q.y = (r01 + r10) / s;
        q.z = (r02 + r20) / s;
    } else if (r11 > r22) {
        f32 s = std::sqrt(1.0f + r11 - r00 - r22) * 2.0f;  // s = 4*y
        q.w = (r02 - r20) / s;
        q.x = (r01 + r10) / s;
        q.y = 0.25f * s;
        q.z = (r12 + r21) / s;
    } else {
        f32 s = std::sqrt(1.0f + r22 - r00 - r11) * 2.0f;  // s = 4*z
        q.w = (r10 - r01) / s;
        q.x = (r02 + r20) / s;
        q.y = (r12 + r21) / s;
        q.z = 0.25f * s;
    }
    out.rotation = q.normalize();
    return out;
}

auto Transform::operator==(const Transform& rhs) const noexcept -> bool {
    return position == rhs.position && rotation == rhs.rotation && scale == rhs.scale;
}
auto Transform::operator!=(const Transform& rhs) const noexcept -> bool {
    return !(*this == rhs);
}

} // namespace okn::math
