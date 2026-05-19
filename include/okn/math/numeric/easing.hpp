#pragma once

#include <okn/math/common/types.hpp>

namespace okn::math {

enum class EasingType {
    Linear,
    InQuad,
    OutQuad,
    InOutQuad,
    InCubic,
    OutCubic,
    InOutCubic,
    InElastic,
    OutElastic,
    InOutElastic,
    InBack,
    OutBack,
    InOutBack,
    InBounce,
    OutBounce,
    InOutBounce
};

auto ease(EasingType type, f32 t) -> f32;

} // namespace okn::math
