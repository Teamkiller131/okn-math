#pragma once

#include <string>
#include <sstream>
#include <iomanip>
#include <okn/math/common/types.hpp>
#include <okn/math/algebra/vec2.hpp>
#include <okn/math/algebra/vec3.hpp>
#include <okn/math/algebra/vec4.hpp>

namespace okn::math {

inline auto format_float(f32 value, int precision = 2) -> std::string {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(precision) << value;
    return oss.str();
}

inline auto format_vec2(const Vec2& v, int precision = 2) -> std::string {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(precision)
        << "(" << v.x << ", " << v.y << ")";
    return oss.str();
}

inline auto format_vec3(const Vec3& v, int precision = 2) -> std::string {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(precision)
        << "(" << v.x << ", " << v.y << ", " << v.z << ")";
    return oss.str();
}

inline auto format_vec4(const Vec4& v, int precision = 2) -> std::string {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(precision)
        << "(" << v.x << ", " << v.y << ", " << v.z << ", " << v.w << ")";
    return oss.str();
}

} // namespace okn::math
