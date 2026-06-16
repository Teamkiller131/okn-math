#include <okn/math/color/color.hpp>

namespace okn::math {

auto Color::from_u8(u8 r, u8 g, u8 b, u8 a) -> Color {
    return Color{
        static_cast<f32>(r) / 255.0f,
        static_cast<f32>(g) / 255.0f,
        static_cast<f32>(b) / 255.0f,
        static_cast<f32>(a) / 255.0f,
    };
}

const Color Color::White{1.0f, 1.0f, 1.0f, 1.0f};
const Color Color::Black{0.0f, 0.0f, 0.0f, 1.0f};
const Color Color::Red{1.0f, 0.0f, 0.0f, 1.0f};
const Color Color::Green{0.0f, 1.0f, 0.0f, 1.0f};
const Color Color::Blue{0.0f, 0.0f, 1.0f, 1.0f};
const Color Color::Yellow{1.0f, 1.0f, 0.0f, 1.0f};
const Color Color::Cyan{0.0f, 1.0f, 1.0f, 1.0f};
const Color Color::Magenta{1.0f, 0.0f, 1.0f, 1.0f};
const Color Color::Transparent{0.0f, 0.0f, 0.0f, 0.0f};

} // namespace okn::math
