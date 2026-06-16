#pragma once

#include <okn/math/common/types.hpp>
#include <okn/math/algebra/vec3.hpp>
#include <okn/math/algebra/vec4.hpp>
#include <okn/math/algebra/mat3.hpp>
#include <cstring>
#include <cmath>

namespace okn::math {

// 4x4 matrix, COLUMN-MAJOR storage (data[col * 4 + row]), matching the GPU/GLSL
// convention. The (m00..m33) constructor takes arguments in ROW-major reading
// order for readability and stores them column-major.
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

    [[nodiscard]] constexpr auto get(int row, int col) const noexcept -> f32 {
        return data[col * 4 + row];
    }
    constexpr auto set(int row, int col, f32 v) noexcept -> void {
        data[col * 4 + row] = v;
    }

    static constexpr auto identity() noexcept -> Mat4 { return {}; }

    // ── Arithmetic ───────────────────────────────────────────────────────────
    [[nodiscard]] auto operator*(const Mat4& rhs) const noexcept -> Mat4;
    [[nodiscard]] auto operator*(const Vec4& v) const noexcept -> Vec4;

    // Treats p as (x,y,z,1); divides by w if the matrix is projective.
    [[nodiscard]] auto transform_point(const Vec3& p) const noexcept -> Vec3;
    // Treats v as (x,y,z,0): ignores translation, no w divide.
    [[nodiscard]] auto transform_vector(const Vec3& v) const noexcept -> Vec3;

    [[nodiscard]] auto transposed() const noexcept -> Mat4;
    [[nodiscard]] auto determinant() const noexcept -> f32;
    [[nodiscard]] auto inverse() const noexcept -> Mat4;        // identity if singular
    [[nodiscard]] auto upper_left3() const noexcept -> Mat3;    // rotation/scale block

    [[nodiscard]] auto operator==(const Mat4& rhs) const noexcept -> bool;
    [[nodiscard]] auto operator!=(const Mat4& rhs) const noexcept -> bool;

    // ── Builders ─────────────────────────────────────────────────────────────
    [[nodiscard]] static auto translation(const Vec3& t) noexcept -> Mat4;
    [[nodiscard]] static auto scaling(const Vec3& s) noexcept -> Mat4;
    [[nodiscard]] static auto rotation_x(f32 angle_rad) noexcept -> Mat4;
    [[nodiscard]] static auto rotation_y(f32 angle_rad) noexcept -> Mat4;
    [[nodiscard]] static auto rotation_z(f32 angle_rad) noexcept -> Mat4;

    // Orthographic projection mapping [l,r]x[b,t]x[n,f] to the GL clip cube
    // [-1,1]^3. (l,b,-n) -> (-1,-1,-1), (r,t,-f) -> (1,1,1).
    [[nodiscard]] static auto ortho(f32 left, f32 right, f32 bottom, f32 top,
                                    f32 z_near, f32 z_far) noexcept -> Mat4;
    // Right-handed perspective, GL depth range [-1,1].
    [[nodiscard]] static auto perspective(f32 fovy_rad, f32 aspect,
                                          f32 z_near, f32 z_far) noexcept -> Mat4;
    [[nodiscard]] static auto look_at(const Vec3& eye, const Vec3& center,
                                      const Vec3& up) noexcept -> Mat4;
};

// Element-wise approximate comparison, for tests and tolerance checks.
[[nodiscard]] inline auto approx_equal(const Mat4& a, const Mat4& b,
                                       f32 eps = 1e-4f) noexcept -> bool {
    for (int i = 0; i < 16; ++i) {
        if (std::fabs(a.data[i] - b.data[i]) > eps) { return false; }
    }
    return true;
}

} // namespace okn::math
