#pragma once

#include <okn/math/common/types.hpp>
#include <okn/math/common/constants.hpp>
#include <okn/math/algebra/vec2.hpp>
#include <okn/math/algebra/vec3.hpp>
#include <algorithm>

namespace okn::math {

inline auto approx_equal(f32 a, f32 b, f32 eps = epsilon_f) -> bool {
    return std::abs(a - b) <= eps;
}

inline auto approx_zero(f32 a, f32 eps = epsilon_f) -> bool {
    return std::abs(a) <= eps;
}

inline auto approx_equal(const Vec2& a, const Vec2& b, f32 eps = epsilon_f) -> bool {
    return approx_equal(a.x, b.x, eps) &&
           approx_equal(a.y, b.y, eps);
}

inline auto approx_equal(const Vec3& a, const Vec3& b, f32 eps = epsilon_f) -> bool {
    return approx_equal(a.x, b.x, eps) &&
           approx_equal(a.y, b.y, eps) &&
           approx_equal(a.z, b.z, eps);
}

} // namespace okn::math
