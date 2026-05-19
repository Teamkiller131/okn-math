#pragma once

#include <okn/math/common/types.hpp>
#include <cstring>
#include <algorithm>

namespace okn::math {

struct Mat4 {
    f32 data[16];

    constexpr Mat4() noexcept : data{
        1.0f, 0.0f, 0.0f, 0.0f,
        0.0f, 1.0f, 0.0f, 0.0f,
        0.0f, 0.0f, 1.0f, 0.0f,
        0.0f, 0.0f, 0.0f, 1.0f
    } {}

    constexpr Mat4(
        f32 m00, f32 m01, f32 m02, f32 m03,
        f32 m10, f32 m11, f32 m12, f32 m13,
        f32 m20, f32 m21, f32 m22, f32 m23,
        f32 m30, f32 m31, f32 m32, f32 m33
    ) noexcept : data{
        m00, m10, m20, m30,
        m01, m11, m21, m31,
        m02, m12, m22, m32,
        m03, m13, m23, m33
    } {}

    [[nodiscard]] auto get(int row, int col) const noexcept -> f32 {
        return data[col * 4 + row];
    }
    auto set(int row, int col, f32 v) noexcept -> void {
        data[col * 4 + row] = v;
    }

    static constexpr auto identity() noexcept -> Mat4 { return {}; }
};

} // namespace okn::math