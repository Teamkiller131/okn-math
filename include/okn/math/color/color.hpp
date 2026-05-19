#pragma once

#include <okn/math/common/types.hpp>

namespace okn::math {

struct Color {
    f32 r = 0.0f;
    f32 g = 0.0f;
    f32 b = 0.0f;
    f32 a = 1.0f;

    Color() = default;
    Color(f32 r, f32 g, f32 b, f32 a = 1.0f) : r(r), g(g), b(b), a(a) {}

    static auto from_u8(u8 r, u8 g, u8 b, u8 a = 255) -> Color;
    auto to_u8_r() const -> u8 { return static_cast<u8>(r * 255.0f); }
    auto to_u8_g() const -> u8 { return static_cast<u8>(g * 255.0f); }
    auto to_u8_b() const -> u8 { return static_cast<u8>(b * 255.0f); }
    auto to_u8_a() const -> u8 { return static_cast<u8>(a * 255.0f); }

    auto operator==(const Color& o) const -> bool {
        return r == o.r && g == o.g && b == o.b && a == o.a;
    }
    auto operator*(f32 s) const -> Color {
        return {r * s, g * s, b * s, a * s};
    }

    static const Color White;
    static const Color Black;
    static const Color Red;
    static const Color Green;
    static const Color Blue;
    static const Color Yellow;
    static const Color Cyan;
    static const Color Magenta;
    static const Color Transparent;
};

} // namespace okn::math
