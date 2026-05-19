#include <doctest/doctest.h>
#include <okn/math/simd/simd_vec4.hpp>

using namespace okn::math;

TEST_CASE("okn::math::SimdVec4 - construction") {
    SimdVec4 v(1.0f, 2.0f, 3.0f, 4.0f);
    auto v4 = v.to_vec4();
    CHECK(v4.x == 1.0f);
    CHECK(v4.y == 2.0f);
    CHECK(v4.z == 3.0f);
    CHECK(v4.w == 4.0f);
}

TEST_CASE("okn::math::SimdVec4 - arithmetic") {
    SimdVec4 a(1, 2, 3, 4), b(5, 6, 7, 8);
    auto c = a + b;
    auto v = c.to_vec4();
    CHECK(v.x == 6.0f);
    CHECK(v.y == 8.0f);
    CHECK(v.z == 10.0f);
    CHECK(v.w == 12.0f);
}

TEST_CASE("okn::math::SimdVec4 - dot product") {
    SimdVec4 a(1, 0, 0, 0), b(0, 1, 0, 0);
    CHECK(a.dot(b) == 0.0f);
    CHECK(a.dot(a) == 1.0f);
}

TEST_CASE("okn::math::SimdVec4 - length / normalize") {
    SimdVec4 a(1, 2, 3, 4);
    CHECK(a.length() == doctest::Approx(std::sqrt(30.0f)));
    auto n = a.normalize();
    CHECK(n.length() == doctest::Approx(1.0f));
}

TEST_CASE("okn::math::SimdVec4 - scalar operators") {
    SimdVec4 a(1, 2, 3, 4);
    auto b = a * 2.0f;
    auto v = b.to_vec4();
    CHECK(v.x == 2.0f);
    CHECK(v.y == 4.0f);

    auto c = 3.0f * a;
    auto w = c.to_vec4();
    CHECK(w.x == 3.0f);
}
