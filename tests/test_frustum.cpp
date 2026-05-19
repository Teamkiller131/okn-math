#include <doctest/doctest.h>
#include <okn/math/algebra/vec3.hpp>
#include <okn/math/algebra/mat4.hpp>
#include <okn/math/geometry/frustum.hpp>
#include <okn/math/geometry/sphere.hpp>
#include <okn/math/geometry/aabb.hpp>
#include <cmath>

using okn::math::Vec3;
using okn::math::Mat4;
using okn::math::Frustum;
using okn::math::Sphere;
using okn::math::Aabb;

TEST_CASE("Frustum - default construction") {
    Frustum f;
    CHECK(f.contains(Vec3(0.0f, 0.0f, -500.0f)));
    CHECK_FALSE(f.contains(Vec3(0.0f, 0.0f, 1.0f)));
    CHECK_FALSE(f.contains(Vec3(2.0f, 0.0f, -500.0f)));
}

TEST_CASE("Frustum - from identity matrix") {
    Frustum f(Mat4::identity());
    CHECK(f.contains(Vec3(0.0f, 0.0f, 0.0f)));
}

TEST_CASE("Frustum - contains point") {
    Frustum f;
    CHECK(f.contains(Vec3(0.0f, 0.0f, -500.0f)));
    CHECK_FALSE(f.contains(Vec3(0.0f, 0.0f, 100.0f)));
    CHECK_FALSE(f.contains(Vec3(3.0f, 0.0f, -500.0f)));
}

TEST_CASE("Frustum - intersects sphere") {
    Frustum f;
    Sphere inside(Vec3(0.0f, 0.0f, -500.0f), 1.0f);
    CHECK(f.intersects(inside));
    Sphere outside(Vec3(100.0f, 0.0f, -500.0f), 1.0f);
    CHECK_FALSE(f.intersects(outside));
}

TEST_CASE("Frustum - intersects aabb") {
    Frustum f;
    Aabb inside(Vec3(-0.5f, -0.5f, -600.0f), Vec3(0.5f, 0.5f, -400.0f));
    CHECK(f.intersects(inside));
    Aabb outside(Vec3(100.0f, 100.0f, -600.0f), Vec3(101.0f, 101.0f, -400.0f));
    CHECK_FALSE(f.intersects(outside));
}

TEST_CASE("Frustum - from simple projection") {
    Vec3 cols[4] = {
        {1.0f, 0.0f, 0.0f},
        {0.0f, 1.0f, 0.0f},
        {0.0f, 0.0f, 1.0f},
        {0.0f, 0.0f, 0.0f}
    };
    Mat4 m(
        cols[0].x, cols[1].x, cols[2].x, cols[3].x,
        cols[0].y, cols[1].y, cols[2].y, cols[3].y,
        cols[0].z, cols[1].z, cols[2].z, cols[3].z,
        0.0f, 0.0f, 0.0f, 1.0f
    );
    Frustum f(m);
    CHECK(f.contains(Vec3(0.0f, 0.0f, 0.0f)));
}
