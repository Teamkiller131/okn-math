#pragma once

#include <okn/math/common/types.hpp>
#include <okn/math/algebra/vec3.hpp>
#include <okn/math/algebra/mat3.hpp>
#include <okn/math/algebra/mat4.hpp>

namespace okn::math {

class Quat {
public:
    f32 x = 0.0f;
    f32 y = 0.0f;
    f32 z = 0.0f;
    f32 w = 1.0f;

    constexpr Quat() noexcept = default;
    constexpr Quat(f32 x, f32 y, f32 z, f32 w) noexcept : x(x), y(y), z(z), w(w) {}

    [[nodiscard]] auto operator*(const Quat& rhs) const noexcept -> Quat;
    [[nodiscard]] auto operator*(f32 scalar) const noexcept -> Quat { return {x * scalar, y * scalar, z * scalar, w * scalar}; }
    [[nodiscard]] auto operator+(const Quat& rhs) const noexcept -> Quat { return {x + rhs.x, y + rhs.y, z + rhs.z, w + rhs.w}; }
    [[nodiscard]] auto operator-(const Quat& rhs) const noexcept -> Quat { return {x - rhs.x, y - rhs.y, z - rhs.z, w - rhs.w}; }

    auto operator*=(const Quat& rhs) noexcept -> Quat&;

    [[nodiscard]] auto conjugate() const noexcept -> Quat { return {-x, -y, -z, w}; }
    [[nodiscard]] auto length_squared() const noexcept -> f32 { return x * x + y * y + z * z + w * w; }
    [[nodiscard]] auto length() const noexcept -> f32;
    [[nodiscard]] auto normalize() const -> Quat;
    [[nodiscard]] auto dot(const Quat& rhs) const noexcept -> f32 { return x * rhs.x + y * rhs.y + z * rhs.z + w * rhs.w; }
    [[nodiscard]] auto inverse() const noexcept -> Quat;
    [[nodiscard]] auto negate() const noexcept -> Quat { return {-x, -y, -z, -w}; }

    [[nodiscard]] auto to_mat3() const noexcept -> Mat3;
    [[nodiscard]] auto to_mat4() const noexcept -> Mat4;

    // Rotate a vector by this (assumed unit) quaternion.
    [[nodiscard]] auto rotate(const Vec3& v) const noexcept -> Vec3;
    // Signed rotation angle about +Z (radians). For the 2D path: a sprite whose
    // physics body only spins about Z reads its facing angle from here.
    [[nodiscard]] auto angle_z() const noexcept -> f32;

    [[nodiscard]] static auto identity() noexcept -> Quat;
    [[nodiscard]] static auto from_axis_angle(const Vec3& axis, f32 angle_rad) noexcept -> Quat;
    [[nodiscard]] static auto from_euler(f32 x_rad, f32 y_rad, f32 z_rad) noexcept -> Quat;
    [[nodiscard]] static auto slerp(const Quat& a, const Quat& b, f32 t) noexcept -> Quat;

    [[nodiscard]] auto operator==(const Quat& rhs) const noexcept -> bool;
    [[nodiscard]] auto operator!=(const Quat& rhs) const noexcept -> bool;
};

[[nodiscard]] inline auto operator*(f32 scalar, const Quat& q) noexcept -> Quat { return q * scalar; }
[[nodiscard]] inline auto dot(const Quat& a, const Quat& b) noexcept -> f32 { return a.dot(b); }
[[nodiscard]] auto normalize(const Quat& q) -> Quat;

} // namespace okn::math
