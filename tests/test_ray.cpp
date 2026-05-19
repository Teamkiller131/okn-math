#include <doctest/doctest.h>
#include <okn/math/algebra/vec3.hpp>
#include <okn/math/geometry/ray.hpp>
#include <okn/math/geometry/aabb.hpp>
#include <okn/math/geometry/sphere.hpp>
#include <okn/math/geometry/plane.hpp>
#include <okn/math/geometry/triangle.hpp>
#include <cmath>

using okn::math::Vec3;
using okn::math::Ray;
using okn::math::Aabb;
using okn::math::Sphere;
using okn::math::Plane;
using okn::math::Triangle;

TEST_CASE("Ray - construction") {
    Ray r;
    CHECK_EQ(r.origin, Vec3::zero());
    CHECK_EQ(r.direction, Vec3(0.0f, 0.0f, 1.0f));
}

TEST_CASE("Ray - point at") {
    Ray r(Vec3(0.0f, 0.0f, 0.0f), Vec3(1.0f, 0.0f, 0.0f));
    CHECK_EQ(r.point_at(5.0f), Vec3(5.0f, 0.0f, 0.0f));
    CHECK_EQ(r.point_at(0.0f), Vec3(0.0f, 0.0f, 0.0f));
}

TEST_CASE("Ray - intersects aabb") {
    Ray r(Vec3(-1.0f, 0.0f, 0.0f), Vec3(1.0f, 0.0f, 0.0f));
    Aabb aabb(Vec3(0.0f, -1.0f, -1.0f), Vec3(2.0f, 1.0f, 1.0f));
    auto t = r.intersects(aabb);
    CHECK(t.has_value());
    CHECK_EQ(*t, doctest::Approx(1.0f));
}

TEST_CASE("Ray - intersects aabb miss") {
    Ray r(Vec3(-1.0f, 10.0f, 0.0f), Vec3(1.0f, 0.0f, 0.0f));
    Aabb aabb(Vec3(0.0f, -1.0f, -1.0f), Vec3(2.0f, 1.0f, 1.0f));
    auto t = r.intersects(aabb);
    CHECK_FALSE(t.has_value());
}

TEST_CASE("Ray - intersects sphere") {
    Ray r(Vec3(0.0f, 0.0f, -10.0f), Vec3(0.0f, 0.0f, 1.0f));
    Sphere s(Vec3(0.0f, 0.0f, 0.0f), 2.0f);
    auto t = r.intersects(s);
    CHECK(t.has_value());
    CHECK_EQ(*t, doctest::Approx(8.0f));
}

TEST_CASE("Ray - intersects sphere miss") {
    Ray r(Vec3(5.0f, 0.0f, -10.0f), Vec3(0.0f, 0.0f, 1.0f));
    Sphere s(Vec3(0.0f, 0.0f, 0.0f), 2.0f);
    auto t = r.intersects(s);
    CHECK_FALSE(t.has_value());
}

TEST_CASE("Ray - intersects plane") {
    Ray r(Vec3(0.0f, 0.0f, 0.0f), Vec3(0.0f, 0.0f, 1.0f));
    Plane p(Vec3(0.0f, 0.0f, -1.0f), 10.0f);
    auto t = r.intersects(p);
    CHECK(t.has_value());
    CHECK_EQ(*t, doctest::Approx(10.0f));
}

TEST_CASE("Ray - intersects triangle") {
    Ray r(Vec3(0.0f, 0.0f, -1.0f), Vec3(0.0f, 0.0f, 1.0f));
    Triangle tri(Vec3(-1.0f, -1.0f, 0.0f), Vec3(1.0f, -1.0f, 0.0f), Vec3(0.0f, 1.0f, 0.0f));
    auto t = r.intersects(tri);
    CHECK(t.has_value());
    CHECK_EQ(*t, doctest::Approx(1.0f));
}

TEST_CASE("Ray - intersects triangle miss") {
    Ray r(Vec3(0.0f, 0.0f, -1.0f), Vec3(1.0f, 0.0f, 0.0f));
    Triangle tri(Vec3(-1.0f, -1.0f, 0.0f), Vec3(1.0f, -1.0f, 0.0f), Vec3(0.0f, 1.0f, 0.0f));
    auto t = r.intersects(tri);
    CHECK_FALSE(t.has_value());
}
