#include <doctest/doctest.h>
#include <okn/math/color/color.hpp>
#include <okn/math/color/color_space.hpp>
#include <cstdlib>

using namespace okn::math;

TEST_CASE("okn::math::Color - default construction") {
    Color c;
    CHECK(c.r == 0.0f);
    CHECK(c.g == 0.0f);
    CHECK(c.b == 0.0f);
    CHECK(c.a == 1.0f);
}

TEST_CASE("okn::math::Color - from_u8 endpoints") {
    auto black = Color::from_u8(0, 0, 0, 0);
    CHECK(black.r == 0.0f);
    CHECK(black.g == 0.0f);
    CHECK(black.b == 0.0f);
    CHECK(black.a == 0.0f);

    auto white = Color::from_u8(255, 255, 255, 255);
    CHECK(white.r == 1.0f);
    CHECK(white.g == 1.0f);
    CHECK(white.b == 1.0f);
    CHECK(white.a == 1.0f);
}

TEST_CASE("okn::math::Color - from_u8 default alpha is opaque") {
    auto c = Color::from_u8(10, 20, 30);
    CHECK(c.a == 1.0f);
}

TEST_CASE("okn::math::Color - from_u8 mid-channel values") {
    auto c = Color::from_u8(128, 64, 32, 200);
    CHECK(c.r == doctest::Approx(128.0f / 255.0f));
    CHECK(c.g == doctest::Approx(64.0f / 255.0f));
    CHECK(c.b == doctest::Approx(32.0f / 255.0f));
    CHECK(c.a == doctest::Approx(200.0f / 255.0f));
}

TEST_CASE("okn::math::Color - to_u8 endpoints round-trip exactly") {
    auto c = Color::from_u8(0, 128, 255, 255);
    CHECK(c.to_u8_r() == 0);
    CHECK(c.to_u8_b() == 255);
    CHECK(c.to_u8_a() == 255);
}

TEST_CASE("okn::math::Color - from_u8/to_u8 round-trip within one unit") {
    // to_u8_* truncates, so a perfect round-trip is only guaranteed at the
    // endpoints; everywhere else the error is bounded by a single unit.
    for (int v = 0; v <= 255; v += 17) {
        auto u = static_cast<u8>(v);
        auto c = Color::from_u8(u, u, u, u);
        CHECK(std::abs(static_cast<int>(c.to_u8_r()) - v) <= 1);
        CHECK(std::abs(static_cast<int>(c.to_u8_g()) - v) <= 1);
        CHECK(std::abs(static_cast<int>(c.to_u8_b()) - v) <= 1);
        CHECK(std::abs(static_cast<int>(c.to_u8_a()) - v) <= 1);
    }
}

TEST_CASE("okn::math::Color - named constants") {
    CHECK(Color::White == Color(1.0f, 1.0f, 1.0f, 1.0f));
    CHECK(Color::Black == Color(0.0f, 0.0f, 0.0f, 1.0f));
    CHECK(Color::Red == Color(1.0f, 0.0f, 0.0f, 1.0f));
    CHECK(Color::Green == Color(0.0f, 1.0f, 0.0f, 1.0f));
    CHECK(Color::Blue == Color(0.0f, 0.0f, 1.0f, 1.0f));
    CHECK(Color::Yellow == Color(1.0f, 1.0f, 0.0f, 1.0f));
    CHECK(Color::Cyan == Color(0.0f, 1.0f, 1.0f, 1.0f));
    CHECK(Color::Magenta == Color(1.0f, 0.0f, 1.0f, 1.0f));
    CHECK(Color::Transparent == Color(0.0f, 0.0f, 0.0f, 0.0f));
}

TEST_CASE("okn::math::Color - constants are fully opaque except Transparent") {
    CHECK(Color::White.a == 1.0f);
    CHECK(Color::Red.a == 1.0f);
    CHECK(Color::Transparent.a == 0.0f);
}

TEST_CASE("okn::math::Color - scalar multiply") {
    auto c = Color(0.4f, 0.6f, 0.8f, 1.0f) * 0.5f;
    CHECK(c.r == doctest::Approx(0.2f));
    CHECK(c.g == doctest::Approx(0.3f));
    CHECK(c.b == doctest::Approx(0.4f));
    CHECK(c.a == doctest::Approx(0.5f));
}

TEST_CASE("okn::math::Color - srgb/linear round-trip") {
    auto srgb = Color::from_u8(188, 64, 200, 255);
    auto round = linear_to_srgb(srgb_to_linear(srgb));
    CHECK(round.r == doctest::Approx(srgb.r));
    CHECK(round.g == doctest::Approx(srgb.g));
    CHECK(round.b == doctest::Approx(srgb.b));
    CHECK(round.a == doctest::Approx(srgb.a));
}
