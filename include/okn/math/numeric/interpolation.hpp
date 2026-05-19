#pragma once

#include <okn/math/common/types.hpp>
#include <okn/math/algebra/vec2.hpp>
#include <okn/math/algebra/vec3.hpp>
#include <okn/math/algebra/quat.hpp>

namespace okn::math {

auto lerp(f32 a, f32 b, f32 t) -> f32;
auto lerp(const Vec2& a, const Vec2& b, f32 t) -> Vec2;
auto lerp(const Vec3& a, const Vec3& b, f32 t) -> Vec3;
auto slerp(const Quat& a, const Quat& b, f32 t) -> Quat;
auto smoothstep(f32 edge0, f32 edge1, f32 x) -> f32;

} // namespace okn::math
