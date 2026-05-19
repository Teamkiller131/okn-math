#pragma once

#include <type_traits>

namespace okn::math {

template <class T>
struct number_traits {
    static constexpr bool is_floating_point = false;
    static constexpr bool is_integral = false;
};

template <>
struct number_traits<float> {
    static constexpr bool is_floating_point = true;
    static constexpr bool is_integral = false;
};

template <>
struct number_traits<double> {
    static constexpr bool is_floating_point = true;
    static constexpr bool is_integral = false;
};

template <>
struct number_traits<int> {
    static constexpr bool is_floating_point = false;
    static constexpr bool is_integral = true;
};

template <class T>
concept arithmetic_type = std::is_arithmetic_v<T>;

template <class T>
concept floating_point_type = std::is_floating_point_v<T>;

} // namespace okn::math
