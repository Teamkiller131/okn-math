#pragma once

#include <okn/math/common/types.hpp>

namespace okn::math {

auto perlin_noise(f32 x, f32 y) -> f32;
auto perlin_noise(f32 x, f32 y, f32 z) -> f32;
auto value_noise(i32 x, i32 y) -> f32;

} // namespace okn::math
