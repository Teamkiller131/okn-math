#pragma once

#include <cstdint>
#include <numbers>
#include <limits>

namespace okn::math {

inline constexpr float pi_f = std::numbers::pi_v<float>;
inline constexpr double pi = std::numbers::pi;

inline constexpr float half_pi_f = pi_f * 0.5f;
inline constexpr double half_pi = pi * 0.5;

inline constexpr float two_pi_f = pi_f * 2.0f;
inline constexpr double two_pi = pi * 2.0;

inline constexpr float epsilon_f = std::numeric_limits<float>::epsilon();
inline constexpr double epsilon = std::numeric_limits<double>::epsilon();

inline constexpr float deg_to_rad_f = pi_f / 180.0f;
inline constexpr double deg_to_rad = pi / 180.0;

inline constexpr float rad_to_deg_f = 180.0f / pi_f;
inline constexpr double rad_to_deg = 180.0 / pi;

inline constexpr int x_axis = 0;
inline constexpr int y_axis = 1;
inline constexpr int z_axis = 2;
inline constexpr int w_axis = 3;

} // namespace okn::math
