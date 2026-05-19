#pragma once

#include <okn/math/common/types.hpp>
#include <okn/math/common/constants.hpp>
#include <cmath>

namespace okn::math {

class Vec2 {
public:
    f32 x = 0.0f;
    f32 y = 0.0f;

    constexpr Vec2() noexcept = default;
    constexpr Vec2(f32 x, f32 y) noexcept : x(x), y(y) {}

    [[nodiscard]] auto operator+(const Vec2& rhs) const noexcept -> Vec2 { return {x + rhs.x, y + rhs.y}; }
    [[nodiscard]] auto operator-(const Vec2& rhs) const noexcept -> Vec2 { return {x - rhs.x, y - rhs.y}; }
    [[nodiscard]] auto operator*(f32 scalar) const noexcept -> Vec2 { return {x * scalar, y * scalar}; }
    [[nodiscard]] auto operator/(f32 scalar) const noexcept -> Vec2 { return {x / scalar, y / scalar}; }
    [[nodiscard]] auto operator-() const noexcept -> Vec2 { return {-x, -y}; }

    auto operator+=(const Vec2& rhs) noexcept -> Vec2& { x += rhs.x; y += rhs.y; return *this; }
    auto operator-=(const Vec2& rhs) noexcept -> Vec2& { x -= rhs.x; y -= rhs.y; return *this; }
    auto operator*=(f32 scalar) noexcept -> Vec2& { x *= scalar; y *= scalar; return *this; }
    auto operator/=(f32 scalar) noexcept -> Vec2& { x /= scalar; y /= scalar; return *this; }

    [[nodiscard]] auto length_squared() const noexcept -> f32 { return x * x + y * y; }
    [[nodiscard]] auto length() const noexcept -> f32 { return std::sqrt(length_squared()); }
    [[nodiscard]] auto normalize() const -> Vec2;
    [[nodiscard]] auto dot(const Vec2& rhs) const noexcept -> f32 { return x * rhs.x + y * rhs.y; }

    [[nodiscard]] auto operator==(const Vec2& rhs) const noexcept -> bool { return x == rhs.x && y == rhs.y; }
    [[nodiscard]] auto operator!=(const Vec2& rhs) const noexcept -> bool { return !(*this == rhs); }
};

[[nodiscard]] inline auto operator*(f32 scalar, const Vec2& v) noexcept -> Vec2 { return v * scalar; }
[[nodiscard]] inline auto dot(const Vec2& a, const Vec2& b) noexcept -> f32 { return a.dot(b); }
[[nodiscard]] inline auto normalize(const Vec2& v) -> Vec2 { return v.normalize(); }
[[nodiscard]] inline auto distance(const Vec2& a, const Vec2& b) noexcept -> f32 { return (a - b).length(); }

} // namespace okn::math
