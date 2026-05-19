#include <okn/math/algebra/complex.hpp>
#include <cmath>

namespace okn::math {

auto Complex::operator/(const Complex& rhs) const -> Complex {
    f64 denom = rhs.real * rhs.real + rhs.imag * rhs.imag;
    return {(real * rhs.real + imag * rhs.imag) / denom,
            (imag * rhs.real - real * rhs.imag) / denom};
}

auto Complex::from_polar(f64 mod, f64 arg) noexcept -> Complex {
    return {mod * std::cos(arg), mod * std::sin(arg)};
}

auto exp(const Complex& z) noexcept -> Complex {
    f64 e = std::exp(z.real);
    return {e * std::cos(z.imag), e * std::sin(z.imag)};
}

auto sin(const Complex& z) noexcept -> Complex {
    return {std::sin(z.real) * std::cosh(z.imag),
            std::cos(z.real) * std::sinh(z.imag)};
}

auto cos(const Complex& z) noexcept -> Complex {
    return {std::cos(z.real) * std::cosh(z.imag),
           -std::sin(z.real) * std::sinh(z.imag)};
}

} // namespace okn::math
