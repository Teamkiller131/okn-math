#include <okn/math/algebra/vec4.hpp>

#include <cmath>

namespace okn::math {

auto Vec4::normalize() const -> Vec4 {
    const f32 len_sq = length_squared();
    if (len_sq <= 0.0f) { return {}; }
    const f32 inv = 1.0f / std::sqrt(len_sq);
    return {x * inv, y * inv, z * inv, w * inv};
}

} // namespace okn::math
