#include <doctest/doctest.h>
#include <okn/math/algebra/vec3.hpp>
#include <cmath>

using okn::math::Vec3;

TEST_CASE("Vec3 - construction") {
    Vec3 a;
    CHECK_EQ(a.x, 0.0f);
    CHECK_EQ(a.y, 0.0f);
    CHECK_EQ(a.z, 0.0f);

    Vec3 b(1.0f, 2.0f, 3.0f);
    CHECK_EQ(b.x, 1.0f);
    CHECK_EQ(b.y, 2.0f);
    CHECK_EQ(b.z, 3.0f);
}

TEST_CASE("Vec3 - arithmetic operators") {
    Vec3 a(1.0f, 2.0f, 3.0f);
    Vec3 b(4.0f, 5.0f, 6.0f);

    auto sum = a + b;
    CHECK_EQ(sum.x, 5.0f);
    CHECK_EQ(sum.y, 7.0f);
    CHECK_EQ(sum.z, 9.0f);

    auto diff = b - a;
    CHECK_EQ(diff.x, 3.0f);
    CHECK_EQ(diff.y, 3.0f);
    CHECK_EQ(diff.z, 3.0f);

    auto scaled = a * 2.0f;
    CHECK_EQ(scaled.x, 2.0f);
    CHECK_EQ(scaled.y, 4.0f);
    CHECK_EQ(scaled.z, 6.0f);

    auto left_scaled = 3.0f * a;
    CHECK_EQ(left_scaled.x, 3.0f);
    CHECK_EQ(left_scaled.y, 6.0f);
    CHECK_EQ(left_scaled.z, 9.0f);

    auto div = b / 2.0f;
    CHECK_EQ(div.x, 2.0f);
    CHECK_EQ(div.y, 2.5f);
    CHECK_EQ(div.z, 3.0f);

    auto neg = -a;
    CHECK_EQ(neg.x, -1.0f);
    CHECK_EQ(neg.y, -2.0f);
    CHECK_EQ(neg.z, -3.0f);
}

TEST_CASE("Vec3 - compound assignment") {
    Vec3 a(1.0f, 2.0f, 3.0f);
    a += Vec3(1.0f, 1.0f, 1.0f);
    CHECK_EQ(a.x, 2.0f);
    CHECK_EQ(a.y, 3.0f);
    CHECK_EQ(a.z, 4.0f);

    a -= Vec3(1.0f, 1.0f, 1.0f);
    CHECK_EQ(a.x, 1.0f);
    CHECK_EQ(a.y, 2.0f);
    CHECK_EQ(a.z, 3.0f);

    a *= 2.0f;
    CHECK_EQ(a.x, 2.0f);
    CHECK_EQ(a.y, 4.0f);
    CHECK_EQ(a.z, 6.0f);

    a /= 2.0f;
    CHECK_EQ(a.x, 1.0f);
    CHECK_EQ(a.y, 2.0f);
    CHECK_EQ(a.z, 3.0f);
}

TEST_CASE("Vec3 - comparison") {
    Vec3 a(1.0f, 2.0f, 3.0f);
    Vec3 b(1.0f, 2.0f, 3.0f);
    Vec3 c(4.0f, 5.0f, 6.0f);

    CHECK_EQ(a, b);
    CHECK_NE(a, c);
}

TEST_CASE("Vec3 - length") {
    Vec3 v(3.0f, 4.0f, 0.0f);
    CHECK_EQ(v.length_sq(), 25.0f);
    CHECK_EQ(v.length(), 5.0f);
}

TEST_CASE("Vec3 - dot product") {
    Vec3 a(1.0f, 2.0f, 3.0f);
    Vec3 b(4.0f, 5.0f, 6.0f);
    CHECK_EQ(Vec3::dot(a, b), 32.0f);
}

TEST_CASE("Vec3 - cross product") {
    Vec3 x(1.0f, 0.0f, 0.0f);
    Vec3 y(0.0f, 1.0f, 0.0f);
    auto z = Vec3::cross(x, y);
    CHECK_EQ(z.x, 0.0f);
    CHECK_EQ(z.y, 0.0f);
    CHECK_EQ(z.z, 1.0f);
}

TEST_CASE("Vec3 - normalize") {
    Vec3 v(3.0f, 0.0f, 0.0f);
    auto n = v.normalized();
    CHECK_EQ(n.length(), doctest::Approx(1.0f));
    CHECK_EQ(n.x, doctest::Approx(1.0f));

    Vec3 zero;
    auto nz = zero.normalized();
    CHECK_EQ(nz.x, 0.0f);
    CHECK_EQ(nz.y, 0.0f);
    CHECK_EQ(nz.z, 0.0f);
}

TEST_CASE("Vec3 - distance") {
    Vec3 a(0.0f, 0.0f, 0.0f);
    Vec3 b(3.0f, 4.0f, 0.0f);
    CHECK_EQ(Vec3::distance(a, b), 5.0f);
    CHECK_EQ(Vec3::distance_sq(a, b), 25.0f);
}

TEST_CASE("Vec3 - lerp") {
    Vec3 a(0.0f, 0.0f, 0.0f);
    Vec3 b(10.0f, 0.0f, 0.0f);
    auto mid = Vec3::lerp(a, b, 0.5f);
    CHECK_EQ(mid.x, 5.0f);

    auto start = Vec3::lerp(a, b, 0.0f);
    CHECK_EQ(start.x, 0.0f);

    auto end = Vec3::lerp(a, b, 1.0f);
    CHECK_EQ(end.x, 10.0f);
}

TEST_CASE("Vec3 - static vectors") {
    CHECK_EQ(Vec3::zero(), Vec3(0.0f, 0.0f, 0.0f));
    CHECK_EQ(Vec3::one(), Vec3(1.0f, 1.0f, 1.0f));
    CHECK_EQ(Vec3::up(), Vec3(0.0f, 1.0f, 0.0f));
    CHECK_EQ(Vec3::right(), Vec3(1.0f, 0.0f, 0.0f));
    CHECK_EQ(Vec3::forward(), Vec3(0.0f, 0.0f, 1.0f));
}
