#include <doctest/doctest.h>
#include <okn/math/algebra/vec3.hpp>
#include <okn/math/geometry/triangle.hpp>
#include <cmath>

using okn::math::Vec3;
using okn::math::Triangle;

TEST_CASE("Triangle - construction") {
    Triangle t;
    CHECK_EQ(t.a, Vec3(0.0f, 0.0f, 0.0f));
    CHECK_EQ(t.b, Vec3(1.0f, 0.0f, 0.0f));
    CHECK_EQ(t.c, Vec3(0.0f, 1.0f, 0.0f));
}

TEST_CASE("Triangle - normal") {
    Triangle t(Vec3(0.0f, 0.0f, 0.0f), Vec3(1.0f, 0.0f, 0.0f), Vec3(0.0f, 1.0f, 0.0f));
    auto n = t.normal();
    CHECK_EQ(n.length(), doctest::Approx(1.0f));
    CHECK_EQ(n.z, doctest::Approx(1.0f));
}

TEST_CASE("Triangle - area") {
    Triangle t(Vec3(0.0f, 0.0f, 0.0f), Vec3(1.0f, 0.0f, 0.0f), Vec3(0.0f, 1.0f, 0.0f));
    CHECK_EQ(t.area(), doctest::Approx(0.5f));
}

TEST_CASE("Triangle - barycentric at vertex") {
    Triangle t(Vec3(0.0f, 0.0f, 0.0f), Vec3(1.0f, 0.0f, 0.0f), Vec3(0.0f, 1.0f, 0.0f));
    auto bc = t.barycentric(Vec3(0.0f, 0.0f, 0.0f));
    CHECK_EQ(bc.x, doctest::Approx(1.0f));
    CHECK_EQ(bc.y, doctest::Approx(0.0f));
    CHECK_EQ(bc.z, doctest::Approx(0.0f));
}

TEST_CASE("Triangle - barycentric at centroid") {
    Triangle t(Vec3(0.0f, 0.0f, 0.0f), Vec3(1.0f, 0.0f, 0.0f), Vec3(0.0f, 1.0f, 0.0f));
    auto bc = t.barycentric(Vec3(1.0f / 3.0f, 1.0f / 3.0f, 0.0f));
    CHECK_EQ(bc.x, doctest::Approx(1.0f / 3.0f));
    CHECK_EQ(bc.y, doctest::Approx(1.0f / 3.0f));
    CHECK_EQ(bc.z, doctest::Approx(1.0f / 3.0f));
}

TEST_CASE("Triangle - closest point at vertex") {
    Triangle t(Vec3(0.0f, 0.0f, 0.0f), Vec3(1.0f, 0.0f, 1.0f), Vec3(0.0f, 1.0f, 1.0f));
    auto cp = t.closest_point(Vec3(-1.0f, -1.0f, 0.0f));
    CHECK_EQ(cp, Vec3(0.0f, 0.0f, 0.0f));
}

TEST_CASE("Triangle - closest point centroid") {
    Triangle t(Vec3(0.0f, 0.0f, 0.0f), Vec3(1.0f, 0.0f, 0.0f), Vec3(0.0f, 1.0f, 0.0f));
    auto cp = t.closest_point(Vec3(0.5f, 0.5f, 0.0f));
    CHECK_EQ(cp.x, doctest::Approx(0.5f));
    CHECK_EQ(cp.y, doctest::Approx(0.5f));
}
