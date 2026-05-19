#include <okn/math/algebra/vec2.hpp>

namespace okn::math {

auto Vec2::normalize() const -> Vec2 {
    f32 len = length();
    if (len > 0.0f) {
        return {x / len, y / len};
    }
    return {0.0f, 0.0f};
}

} // namespace okn::math
