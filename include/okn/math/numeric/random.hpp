#pragma once

#include <okn/math/common/types.hpp>
#include <okn/math/algebra/vec2.hpp>
#include <okn/math/algebra/vec3.hpp>

namespace okn::math {

class Random {
public:
    explicit Random(u64 seed = 0);
    auto next_u32() -> u32;
    auto next_f32() -> f32;
    auto next_f32_range(f32 min, f32 max) -> f32;
    auto next_i32_range(i32 min, i32 max) -> i32;
    auto next_vec2(const Vec2& min, const Vec2& max) -> Vec2;
    auto next_vec3(const Vec3& min, const Vec3& max) -> Vec3;
    void seed(u64 s);

private:
    u64 state_[4];
};

} // namespace okn::math
