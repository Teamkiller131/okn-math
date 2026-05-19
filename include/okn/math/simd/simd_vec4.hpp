#pragma once

#include <okn/math/simd/simd_base.hpp>
#include <okn/math/algebra/vec4.hpp>

#if defined(OKN_MATH_SIMD_SSE)
    #include <xmmintrin.h>
    #include <smmintrin.h>
#endif

namespace okn::math {

class SimdVec4 {
public:
#if defined(OKN_MATH_SIMD_SSE)
    __m128 data;
#else
    f32 x = 0.0f, y = 0.0f, z = 0.0f, w = 0.0f;
#endif

    SimdVec4() noexcept;
    explicit SimdVec4(f32 x, f32 y, f32 z, f32 w) noexcept;
    explicit SimdVec4(const Vec4& v) noexcept;

    [[nodiscard]] auto operator+(const SimdVec4& rhs) const noexcept -> SimdVec4;
    [[nodiscard]] auto operator-(const SimdVec4& rhs) const noexcept -> SimdVec4;
    [[nodiscard]] auto operator*(const SimdVec4& rhs) const noexcept -> SimdVec4;
    [[nodiscard]] auto operator*(f32 scalar) const noexcept -> SimdVec4;
    [[nodiscard]] auto operator/(f32 scalar) const noexcept -> SimdVec4;

    auto operator+=(const SimdVec4& rhs) noexcept -> SimdVec4&;
    auto operator*=(f32 scalar) noexcept -> SimdVec4&;

    [[nodiscard]] auto dot(const SimdVec4& rhs) const noexcept -> f32;
    [[nodiscard]] auto length_squared() const noexcept -> f32;
    [[nodiscard]] auto length() const noexcept -> f32;
    [[nodiscard]] auto normalize() const noexcept -> SimdVec4;

    [[nodiscard]] auto to_vec4() const noexcept -> Vec4;

    static auto zero() noexcept -> SimdVec4;
};

[[nodiscard]] auto operator*(f32 scalar, const SimdVec4& v) noexcept -> SimdVec4;

} // namespace okn::math
