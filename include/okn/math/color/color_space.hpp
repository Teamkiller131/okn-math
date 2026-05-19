#pragma once

#include <cmath>
#include <okn/math/common/types.hpp>
#include <okn/math/color/color.hpp>

namespace okn::math {

inline auto srgb_to_linear(f32 c) -> f32 {
    if (c <= 0.04045f) {
        return c / 12.92f;
    }
    return std::pow((c + 0.055f) / 1.055f, 2.4f);
}

inline auto linear_to_srgb(f32 c) -> f32 {
    if (c <= 0.0031308f) {
        return c * 12.92f;
    }
    return 1.055f * std::pow(c, 1.0f / 2.4f) - 0.055f;
}

inline auto srgb_to_linear(const Color& c) -> Color {
    return {srgb_to_linear(c.r),
            srgb_to_linear(c.g),
            srgb_to_linear(c.b),
            c.a};
}

inline auto linear_to_srgb(const Color& c) -> Color {
    return {linear_to_srgb(c.r),
            linear_to_srgb(c.g),
            linear_to_srgb(c.b),
            c.a};
}

} // namespace okn::math
