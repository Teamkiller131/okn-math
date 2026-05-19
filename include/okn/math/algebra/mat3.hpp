#pragma once

#include <okn/math/common/types.hpp>

namespace okn::math {

struct Mat3 {
    f32 data[9];

    constexpr Mat3() noexcept : data{
        1.0f, 0.0f, 0.0f,
        0.0f, 1.0f, 0.0f,
        0.0f, 0.0f, 1.0f
    } {}

    constexpr Mat3(
        f32 m00, f32 m01, f32 m02,
        f32 m10, f32 m11, f32 m12,
        f32 m20, f32 m21, f32 m22
    ) noexcept : data{
        m00, m10, m20,
        m01, m11, m21,
        m02, m12, m22
    } {}

    [[nodiscard]] auto get(int row, int col) const noexcept -> f32 {
        return data[col * 3 + row];
    }
    auto set(int row, int col, f32 v) noexcept -> void {
        data[col * 3 + row] = v;
    }

    static constexpr auto identity() noexcept -> Mat3 { return {}; }
};

} // namespace okn::math