#pragma once

#include <okn/math/common/types.hpp>
#include <cmath>

namespace okn::math {

struct Vec3 {
    f32 x;
    f32 y;
    f32 z;

    constexpr Vec3() noexcept : x(0.0f), y(0.0f), z(0.0f) {}
    constexpr Vec3(f32 vx, f32 vy, f32 vz) noexcept : x(vx), y(vy), z(vz) {}

    friend constexpr auto operator+(const Vec3& a, const Vec3& b) noexcept -> Vec3 {
        return {a.x + b.x, a.y + b.y, a.z + b.z};
    }
    friend constexpr auto operator-(const Vec3& a, const Vec3& b) noexcept -> Vec3 {
        return {a.x - b.x, a.y - b.y, a.z - b.z};
    }
    friend constexpr auto operator*(const Vec3& a, f32 s) noexcept -> Vec3 {
        return {a.x * s, a.y * s, a.z * s};
    }
    friend constexpr auto operator*(f32 s, const Vec3& a) noexcept -> Vec3 {
        return {a.x * s, a.y * s, a.z * s};
    }
    friend constexpr auto operator/(const Vec3& a, f32 s) noexcept -> Vec3 {
        return {a.x / s, a.y / s, a.z / s};
    }
    constexpr auto operator-() const noexcept -> Vec3 {
        return {-x, -y, -z};
    }

    constexpr auto operator+=(const Vec3& other) noexcept -> Vec3& {
        x += other.x; y += other.y; z += other.z; return *this;
    }
    constexpr auto operator-=(const Vec3& other) noexcept -> Vec3& {
        x -= other.x; y -= other.y; z -= other.z; return *this;
    }
    constexpr auto operator*=(f32 s) noexcept -> Vec3& {
        x *= s; y *= s; z *= s; return *this;
    }
    constexpr auto operator/=(f32 s) noexcept -> Vec3& {
        x /= s; y /= s; z /= s; return *this;
    }

    friend constexpr auto operator==(const Vec3& a, const Vec3& b) noexcept -> bool {
        return a.x == b.x && a.y == b.y && a.z == b.z;
    }
    friend constexpr auto operator!=(const Vec3& a, const Vec3& b) noexcept -> bool {
        return !(a == b);
    }

    [[nodiscard]] auto length_sq() const noexcept -> f32 {
        return x * x + y * y + z * z;
    }
    [[nodiscard]] auto length() const noexcept -> f32 {
        return std::sqrt(length_sq());
    }
    [[nodiscard]] auto normalized() const -> Vec3 {
        f32 len_sq = length_sq();
        if (len_sq <= 0.0f) { return {}; }
        f32 inv = 1.0f / std::sqrt(len_sq);
        return {x * inv, y * inv, z * inv};
    }

    [[nodiscard]] static auto dot(const Vec3& a, const Vec3& b) noexcept -> f32 {
        return a.x * b.x + a.y * b.y + a.z * b.z;
    }
    [[nodiscard]] static auto cross(const Vec3& a, const Vec3& b) noexcept -> Vec3 {
        return {
            a.y * b.z - a.z * b.y,
            a.z * b.x - a.x * b.z,
            a.x * b.y - a.y * b.x
        };
    }

    [[nodiscard]] static auto distance(const Vec3& a, const Vec3& b) noexcept -> f32 {
        return (b - a).length();
    }
    [[nodiscard]] static auto distance_sq(const Vec3& a, const Vec3& b) noexcept -> f32 {
        return (b - a).length_sq();
    }

    [[nodiscard]] static auto lerp(const Vec3& a, const Vec3& b, f32 t) noexcept -> Vec3 {
        return a + (b - a) * t;
    }

    static constexpr auto zero() noexcept -> Vec3 { return {0.0f, 0.0f, 0.0f}; }
    static constexpr auto one() noexcept -> Vec3 { return {1.0f, 1.0f, 1.0f}; }
    static constexpr auto up() noexcept -> Vec3 { return {0.0f, 1.0f, 0.0f}; }
    static constexpr auto down() noexcept -> Vec3 { return {0.0f, -1.0f, 0.0f}; }
    static constexpr auto forward() noexcept -> Vec3 { return {0.0f, 0.0f, 1.0f}; }
    static constexpr auto back() noexcept -> Vec3 { return {0.0f, 0.0f, -1.0f}; }
    static constexpr auto right() noexcept -> Vec3 { return {1.0f, 0.0f, 0.0f}; }
    static constexpr auto left() noexcept -> Vec3 { return {-1.0f, 0.0f, 0.0f}; }
};

} // namespace okn::math
