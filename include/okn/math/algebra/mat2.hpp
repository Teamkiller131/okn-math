#pragma once

#include <okn/math/common/types.hpp>
#include <okn/math/algebra/vec2.hpp>
#include <cmath>

namespace okn::math {

// 2x2 matrix, COLUMN-MAJOR storage (data[col*2 + row]). Header-only (small).
struct Mat2 {
    f32 data[4];

    constexpr Mat2() noexcept : data{1.0f, 0.0f, 0.0f, 1.0f} {}

    constexpr Mat2(f32 m00, f32 m01, f32 m10, f32 m11) noexcept
        : data{m00, m10, m01, m11} {}

    [[nodiscard]] constexpr auto get(int row, int col) const noexcept -> f32 {
        return data[col * 2 + row];
    }
    constexpr auto set(int row, int col, f32 v) noexcept -> void {
        data[col * 2 + row] = v;
    }

    static constexpr auto identity() noexcept -> Mat2 { return {}; }

    [[nodiscard]] constexpr auto operator*(const Mat2& r) const noexcept -> Mat2 {
        return {
            get(0, 0) * r.get(0, 0) + get(0, 1) * r.get(1, 0),
            get(0, 0) * r.get(0, 1) + get(0, 1) * r.get(1, 1),
            get(1, 0) * r.get(0, 0) + get(1, 1) * r.get(1, 0),
            get(1, 0) * r.get(0, 1) + get(1, 1) * r.get(1, 1),
        };
    }
    [[nodiscard]] constexpr auto operator*(const Vec2& v) const noexcept -> Vec2 {
        return {get(0, 0) * v.x + get(0, 1) * v.y, get(1, 0) * v.x + get(1, 1) * v.y};
    }

    [[nodiscard]] constexpr auto determinant() const noexcept -> f32 {
        return get(0, 0) * get(1, 1) - get(0, 1) * get(1, 0);
    }
    [[nodiscard]] constexpr auto inverse() const noexcept -> Mat2 {
        const f32 det = determinant();
        if (det == 0.0f) { return identity(); }
        const f32 inv = 1.0f / det;
        return {get(1, 1) * inv, -get(0, 1) * inv, -get(1, 0) * inv, get(0, 0) * inv};
    }

    [[nodiscard]] static auto rotation(f32 angle_rad) noexcept -> Mat2 {
        const f32 c = std::cos(angle_rad), s = std::sin(angle_rad);
        return {c, -s, s, c};
    }
};

} // namespace okn::math
