#include <doctest/doctest.h>
#include <okn/math/algebra/vec3.hpp>
#include <okn/math/geometry/sphere.hpp>
#include <okn/math/geometry/aabb.hpp>
#include <cmath>

using okn::math::Vec3;
using okn::math::Sphere;
using okn::math::Aabb;

TEST_CASE("Sphere - default construction") {
    Sphere s;
    CHECK_EQ(s.center, Vec3::zero());
    CHECK_EQ(s.radius, 0.0f);
}

TEST_CASE("Sphere - construction") {
    Sphere s(Vec3(1.0f, 2.0f, 3.0f), 5.0f);
    CHECK_EQ(s.center, Vec3(1.0f, 2.0f, 3.0f));
    CHECK_EQ(s.radius, 5.0f);
}

TEST_CASE("Sphere - contains point") {
    Sphere s(Vec3(0.0f, 0.0f, 0.0f), 5.0f);
    CHECK(s.contains(Vec3(0.0f, 0.0f, 0.0f)));
    CHECK(s.contains(Vec3(3.0f, 4.0f, 0.0f)));
    CHECK_FALSE(s.contains(Vec3(6.0f, 0.0f, 0.0f)));
}

TEST_CASE("Sphere - intersects sphere") {
    Sphere a(Vec3(0.0f, 0.0f, 0.0f), 5.0f);
    Sphere b(Vec3(8.0f, 0.0f, 0.0f), 5.0f);
    CHECK(a.intersects(b));

    Sphere c(Vec3(11.0f, 0.0f, 0.0f), 1.0f);
    CHECK_FALSE(a.intersects(c));
}

TEST_CASE("Sphere - contains sphere") {
    Sphere big(Vec3(0.0f, 0.0f, 0.0f), 10.0f);
    Sphere small(Vec3(2.0f, 0.0f, 0.0f), 3.0f);
    CHECK(big.intersects(small));
}

TEST_CASE("Sphere - intersects aabb") {
    Sphere s(Vec3(5.0f, 5.0f, 5.0f), 2.0f);
    Aabb a(Vec3(0.0f, 0.0f, 0.0f), Vec3(10.0f, 10.0f, 10.0f));
    CHECK(s.intersects(a));

    Sphere s2(Vec3(15.0f, 15.0f, 15.0f), 1.0f);
    CHECK_FALSE(s2.intersects(a));
}

TEST_CASE("Sphere - merge") {
    Sphere a(Vec3(0.0f, 0.0f, 0.0f), 2.0f);
    Sphere b(Vec3(4.0f, 0.0f, 0.0f), 2.0f);
    a.merge(b);
    CHECK_EQ(a.center.x, doctest::Approx(2.0f));
    CHECK_EQ(a.radius, doctest::Approx(4.0f));
}

TEST_CASE("Sphere - merge contained") {
    Sphere big(Vec3(0.0f, 0.0f, 0.0f), 10.0f);
    Sphere small(Vec3(2.0f, 0.0f, 0.0f), 3.0f);
    big.merge(small);
    CHECK_EQ(big.radius, 10.0f);
    small.merge(big);
    CHECK_EQ(small.radius, 10.0f);
}

TEST_CASE("Sphere - merged (non-mutating)") {
    Sphere a(Vec3(0.0f, 0.0f, 0.0f), 2.0f);
    Sphere b(Vec3(4.0f, 0.0f, 0.0f), 2.0f);
    auto c = a.merged(b);
    CHECK_EQ(a.radius, 2.0f);
    CHECK_EQ(c.radius, doctest::Approx(4.0f));
}
