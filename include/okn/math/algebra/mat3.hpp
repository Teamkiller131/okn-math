#pragma once

#include <okn/math/common/types.hpp>
#include <okn/math/algebra/vec2.hpp>
#include <okn/math/algebra/vec3.hpp>
#include <cmath>

namespace okn::math {

// 3x3 matrix, COLUMN-MAJOR storage (data[col*3 + row]). Doubles as a 2D affine
// transform: the third column carries 2D translation, the upper-left 2x2 the
// linear part.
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

    [[nodiscard]] constexpr auto get(int row, int col) const noexcept -> f32 {
        return data[col * 3 + row];
    }
    constexpr auto set(int row, int col, f32 v) noexcept -> void {
        data[col * 3 + row] = v;
    }

    static constexpr auto identity() noexcept -> Mat3 { return {}; }

    [[nodiscard]] auto operator*(const Mat3& rhs) const noexcept -> Mat3;
    [[nodiscard]] auto operator*(const Vec3& v) const noexcept -> Vec3;

    [[nodiscard]] auto transposed() const noexcept -> Mat3;
    [[nodiscard]] auto determinant() const noexcept -> f32;
    [[nodiscard]] auto inverse() const noexcept -> Mat3;        // identity if singular

    [[nodiscard]] auto operator==(const Mat3& rhs) const noexcept -> bool;
    [[nodiscard]] auto operator!=(const Mat3& rhs) const noexcept -> bool;

    // 2D affine: transform a point (applies translation) / a direction (does not).
    [[nodiscard]] auto transform_point(const Vec2& p) const noexcept -> Vec2;
    [[nodiscard]] auto transform_vector(const Vec2& v) const noexcept -> Vec2;

    [[nodiscard]] static auto translation2d(const Vec2& t) noexcept -> Mat3;
    [[nodiscard]] static auto scaling2d(const Vec2& s) noexcept -> Mat3;
    [[nodiscard]] static auto rotation2d(f32 angle_rad) noexcept -> Mat3;
};

[[nodiscard]] inline auto approx_equal(const Mat3& a, const Mat3& b,
                                       f32 eps = 1e-4f) noexcept -> bool {
    for (int i = 0; i < 9; ++i) {
        if (std::fabs(a.data[i] - b.data[i]) > eps) { return false; }
    }
    return true;
}

} // namespace okn::math
