#include <doctest/doctest.h>
#include <okn/math/algebra/complex.hpp>
#include <okn/math/common/constants.hpp>
#include <cmath>

using namespace okn::math;

TEST_CASE("okn::math::Complex - construction") {
    Complex z;
    CHECK(z.real == 0.0);
    CHECK(z.imag == 0.0);

    Complex w(3.0, 4.0);
    CHECK(w.real == 3.0);
    CHECK(w.imag == 4.0);
}

TEST_CASE("okn::math::Complex - arithmetic") {
    Complex a(1, 2), b(3, 4);
    CHECK((a + b) == Complex(4, 6));
    CHECK((a - b) == Complex(-2, -2));
    CHECK((a * b) == Complex(-5, 10));
    CHECK((-a) == Complex(-1, -2));
    CHECK((a * 2.0) == Complex(2, 4));
    CHECK((2.0 * a) == Complex(2, 4));
}

TEST_CASE("okn::math::Complex - division") {
    Complex a(1, 2), b(3, 4);
    auto q = a / b;
    CHECK(q.real == doctest::Approx(0.44));
    CHECK(q.imag == doctest::Approx(0.08));
}

TEST_CASE("okn::math::Complex - conjugate/modulus/argument") {
    Complex z(3, 4);
    CHECK(z.conjugate() == Complex(3, -4));
    CHECK(z.modulus() == doctest::Approx(5.0));
    CHECK(z.modulus_squared() == 25.0);
    CHECK(z.argument() == doctest::Approx(std::atan2(4.0, 3.0)));
}

TEST_CASE("okn::math::Complex - from_polar") {
    auto z = Complex::from_polar(2.0, pi / 3.0);
    CHECK(z.real == doctest::Approx(1.0));
    CHECK(z.imag == doctest::Approx(std::sqrt(3.0)));
}

TEST_CASE("okn::math::Complex - exp") {
    auto z = exp(Complex(0, pi));
    CHECK(z.real == doctest::Approx(-1.0));
    CHECK(z.imag == doctest::Approx(0.0).epsilon(1e-10));
}

TEST_CASE("okn::math::Complex - cis") {
    auto z = cis(pi / 2.0);
    CHECK(z.real == doctest::Approx(0.0).epsilon(1e-10));
    CHECK(z.imag == doctest::Approx(1.0));
}

TEST_CASE("okn::math::Complex - sin/cos") {
    auto s = sin(Complex(0, 1));
    auto c = cos(Complex(0, 1));
    CHECK(s.real == doctest::Approx(0.0).epsilon(1e-10));
    CHECK(s.imag > 0);
    CHECK(c.real > 0);
    CHECK(c.imag == doctest::Approx(0.0).epsilon(1e-10));
}
