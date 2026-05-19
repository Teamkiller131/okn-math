#pragma once

#include <okn/math/common/types.hpp>
#include <cmath>

namespace okn::math {

class Complex {
public:
    f64 real = 0.0;
    f64 imag = 0.0;

    constexpr Complex() noexcept = default;
    constexpr Complex(f64 r, f64 i) noexcept : real(r), imag(i) {}

    [[nodiscard]] auto operator+(const Complex& rhs) const noexcept -> Complex { return {real + rhs.real, imag + rhs.imag}; }
    [[nodiscard]] auto operator-(const Complex& rhs) const noexcept -> Complex { return {real - rhs.real, imag - rhs.imag}; }
    [[nodiscard]] auto operator*(const Complex& rhs) const noexcept -> Complex {
        return {real * rhs.real - imag * rhs.imag, real * rhs.imag + imag * rhs.real};
    }
    [[nodiscard]] auto operator/(const Complex& rhs) const -> Complex;
    [[nodiscard]] auto operator*(f64 scalar) const noexcept -> Complex { return {real * scalar, imag * scalar}; }
    [[nodiscard]] auto operator-() const noexcept -> Complex { return {-real, -imag}; }

    auto operator+=(const Complex& rhs) noexcept -> Complex& { real += rhs.real; imag += rhs.imag; return *this; }
    auto operator-=(const Complex& rhs) noexcept -> Complex& { real -= rhs.real; imag -= rhs.imag; return *this; }
    auto operator*=(const Complex& rhs) noexcept -> Complex& { *this = *this * rhs; return *this; }
    auto operator*=(f64 scalar) noexcept -> Complex& { real *= scalar; imag *= scalar; return *this; }

    [[nodiscard]] auto conjugate() const noexcept -> Complex { return {real, -imag}; }
    [[nodiscard]] auto modulus() const noexcept -> f64 { return std::sqrt(real * real + imag * imag); }
    [[nodiscard]] auto modulus_squared() const noexcept -> f64 { return real * real + imag * imag; }
    [[nodiscard]] auto argument() const noexcept -> f64 { return std::atan2(imag, real); }

    [[nodiscard]] auto operator==(const Complex& rhs) const noexcept -> bool { return real == rhs.real && imag == rhs.imag; }
    [[nodiscard]] auto operator!=(const Complex& rhs) const noexcept -> bool { return !(*this == rhs); }

    static auto from_polar(f64 modulus, f64 argument) noexcept -> Complex;
    static auto i() noexcept -> Complex { return {0.0, 1.0}; }
    static auto zero() noexcept -> Complex { return {0.0, 0.0}; }
    static auto one() noexcept -> Complex { return {1.0, 0.0}; }
};

[[nodiscard]] inline auto operator*(f64 scalar, const Complex& z) noexcept -> Complex { return z * scalar; }

// 复指数: e^(iθ) = cos(θ) + i·sin(θ)
[[nodiscard]] inline auto cis(f64 theta) noexcept -> Complex {
    return {std::cos(theta), std::sin(theta)};
}

// 复自然指数: e^z
[[nodiscard]] auto exp(const Complex& z) noexcept -> Complex;

// 复正弦/余弦
[[nodiscard]] auto sin(const Complex& z) noexcept -> Complex;
[[nodiscard]] auto cos(const Complex& z) noexcept -> Complex;

// 幅角归一化
[[nodiscard]] inline auto conjugate(const Complex& z) noexcept -> Complex { return z.conjugate(); }
[[nodiscard]] inline auto modulus(const Complex& z) noexcept -> f64 { return z.modulus(); }
[[nodiscard]] inline auto argument(const Complex& z) noexcept -> f64 { return z.argument(); }

} // namespace okn::math
