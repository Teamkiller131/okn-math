#pragma once

#include <okn/math/common/types.hpp>
#include <okn/math/common/constants.hpp>
#include <cmath>

namespace okn::math {

class Vec4 {
public:
    f32 x = 0.0f;
    f32 y = 0.0f;
    f32 z = 0.0f;
    f32 w = 0.0f;

    constexpr Vec4() noexcept = default;
    constexpr Vec4(f32 x, f32 y, f32 z, f32 w) noexcept : x(x), y(y), z(z), w(w) {}

    [[nodiscard]] auto operator+(const Vec4& rhs) const noexcept -> Vec4 { return {x + rhs.x, y + rhs.y, z + rhs.z, w + rhs.w}; }
    [[nodiscard]] auto operator-(const Vec4& rhs) const noexcept -> Vec4 { return {x - rhs.x, y - rhs.y, z - rhs.z, w - rhs.w}; }
    [[nodiscard]] auto operator*(f32 scalar) const noexcept -> Vec4 { return {x * scalar, y * scalar, z * scalar, w * scalar}; }
    [[nodiscard]] auto operator/(f32 scalar) const noexcept -> Vec4 { return {x / scalar, y / scalar, z / scalar, w / scalar}; }
    [[nodiscard]] auto operator-() const noexcept -> Vec4 { return {-x, -y, -z, -w}; }

    auto operator+=(const Vec4& rhs) noexcept -> Vec4& { x += rhs.x; y += rhs.y; z += rhs.z; w += rhs.w; return *this; }
    auto operator-=(const Vec4& rhs) noexcept -> Vec4& { x -= rhs.x; y -= rhs.y; z -= rhs.z; w -= rhs.w; return *this; }
    auto operator*=(f32 scalar) noexcept -> Vec4& { x *= scalar; y *= scalar; z *= scalar; w *= scalar; return *this; }
    auto operator/=(f32 scalar) noexcept -> Vec4& { x /= scalar; y /= scalar; z /= scalar; w /= scalar; return *this; }

    [[nodiscard]] auto length_squared() const noexcept -> f32 { return x * x + y * y + z * z + w * w; }
    [[nodiscard]] auto length() const noexcept -> f32 { return std::sqrt(length_squared()); }
    [[nodiscard]] auto normalize() const -> Vec4;
    [[nodiscard]] auto dot(const Vec4& rhs) const noexcept -> f32 { return x * rhs.x + y * rhs.y + z * rhs.z + w * rhs.w; }

    [[nodiscard]] auto operator==(const Vec4& rhs) const noexcept -> bool { return x == rhs.x && y == rhs.y && z == rhs.z && w == rhs.w; }
    [[nodiscard]] auto operator!=(const Vec4& rhs) const noexcept -> bool { return !(*this == rhs); }
};

[[nodiscard]] inline auto operator*(f32 scalar, const Vec4& v) noexcept -> Vec4 { return v * scalar; }
[[nodiscard]] inline auto dot(const Vec4& a, const Vec4& b) noexcept -> f32 { return a.dot(b); }
[[nodiscard]] inline auto normalize(const Vec4& v) -> Vec4 { return v.normalize(); }
[[nodiscard]] inline auto distance(const Vec4& a, const Vec4& b) noexcept -> f32 { return (a - b).length(); }
[[nodiscard]] inline auto lerp(const Vec4& a, const Vec4& b, f32 t) -> Vec4 { return a + (b - a) * t; }

} // namespace okn::math
