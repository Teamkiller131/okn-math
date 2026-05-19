#include <doctest/doctest.h>
#include <okn/math/algebra/vec3.hpp>
#include <okn/math/geometry/aabb.hpp>
#include <okn/math/geometry/sphere.hpp>
#include <okn/math/geometry/ray.hpp>
#include <okn/math/geometry/triangle.hpp>
#include <okn/math/geometry/plane.hpp>
#include <okn/math/geometry/intersection.hpp>

using okn::math::Vec3;
using okn::math::Aabb;
using okn::math::Sphere;
using okn::math::Ray;
using okn::math::Triangle;
using okn::math::Plane;

TEST_CASE("intersection - aabb_aabb") {
    Aabb a(Vec3(0.0f, 0.0f, 0.0f), Vec3(10.0f, 10.0f, 10.0f));
    Aabb b(Vec3(5.0f, 5.0f, 5.0f), Vec3(15.0f, 15.0f, 15.0f));
    CHECK(okn::math::aabb_aabb(a, b));

    Aabb c(Vec3(20.0f, 20.0f, 20.0f), Vec3(30.0f, 30.0f, 30.0f));
    CHECK_FALSE(okn::math::aabb_aabb(a, c));
}

TEST_CASE("intersection - sphere_sphere") {
    Sphere a(Vec3(0.0f, 0.0f, 0.0f), 5.0f);
    Sphere b(Vec3(8.0f, 0.0f, 0.0f), 5.0f);
    CHECK(okn::math::sphere_sphere(a, b));

    Sphere c(Vec3(20.0f, 0.0f, 0.0f), 1.0f);
    CHECK_FALSE(okn::math::sphere_sphere(a, c));
}

TEST_CASE("intersection - sphere_aabb") {
    Sphere s(Vec3(5.0f, 5.0f, 5.0f), 2.0f);
    Aabb a(Vec3(0.0f, 0.0f, 0.0f), Vec3(10.0f, 10.0f, 10.0f));
    CHECK(okn::math::sphere_aabb(s, a));
}

TEST_CASE("intersection - ray_aabb") {
    Ray r(Vec3(-1.0f, 0.0f, 0.0f), Vec3(1.0f, 0.0f, 0.0f));
    Aabb a(Vec3(0.0f, -1.0f, -1.0f), Vec3(2.0f, 1.0f, 1.0f));
    auto t = okn::math::ray_aabb(r, a);
    CHECK(t.has_value());
}

TEST_CASE("intersection - ray_sphere") {
    Ray r(Vec3(0.0f, 0.0f, -10.0f), Vec3(0.0f, 0.0f, 1.0f));
    Sphere s(Vec3(0.0f, 0.0f, 0.0f), 2.0f);
    auto t = okn::math::ray_sphere(r, s);
    CHECK(t.has_value());
}

TEST_CASE("intersection - ray_triangle") {
    Ray r(Vec3(0.0f, 0.0f, -1.0f), Vec3(0.0f, 0.0f, 1.0f));
    Triangle tri(Vec3(-1.0f, -1.0f, 0.0f), Vec3(1.0f, -1.0f, 0.0f), Vec3(0.0f, 1.0f, 0.0f));
    auto t = okn::math::ray_triangle(r, tri);
    CHECK(t.has_value());
}

TEST_CASE("intersection - ray_plane") {
    Ray r(Vec3(0.0f, 0.0f, 0.0f), Vec3(0.0f, 0.0f, 1.0f));
    Plane p(Vec3(0.0f, 0.0f, -1.0f), 10.0f);
    auto t = okn::math::ray_plane(r, p);
    CHECK(t.has_value());
}
