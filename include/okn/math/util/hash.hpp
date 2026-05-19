#pragma once

#include <okn/math/common/types.hpp>
#include <okn/math/algebra/vec2.hpp>
#include <okn/math/algebra/vec3.hpp>
#include <okn/math/algebra/vec4.hpp>

namespace okn::math {

auto hash_combine(u64 seed, u64 value) -> u64;
auto hash_vec2(const Vec2& v) -> u64;
auto hash_vec3(const Vec3& v) -> u64;
auto hash_vec4(const Vec4& v) -> u64;

} // namespace okn::math
