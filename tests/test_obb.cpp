#include <doctest/doctest.h>
#include <okn/math/algebra/vec3.hpp>
#include <okn/math/algebra/mat3.hpp>
#include <okn/math/geometry/aabb.hpp>
#include <okn/math/geometry/obb.hpp>
#include <cmath>

using okn::math::Vec3;
using okn::math::Mat3;
using okn::math::Aabb;
using okn::math::Obb;

TEST_CASE("Obb - default construction") {
    Obb o;
    CHECK_EQ(o.center, Vec3::zero());
    CHECK_EQ(o.extent, Vec3(1.0f, 1.0f, 1.0f));
}

TEST_CASE("Obb - from aabb") {
    Aabb aabb(Vec3(-1.0f, -2.0f, -3.0f), Vec3(1.0f, 2.0f, 3.0f));
    Obb o = Obb::from_aabb(aabb);
    CHECK_EQ(o.center, Vec3(0.0f, 0.0f, 0.0f));
    CHECK_EQ(o.extent, Vec3(1.0f, 2.0f, 3.0f));
}

TEST_CASE("Obb - closest point inside") {
    Obb o(Vec3(0.0f, 0.0f, 0.0f), Vec3(2.0f, 2.0f, 2.0f), Mat3::identity());
    auto cp = o.closest_point(Vec3(1.0f, 1.0f, 1.0f));
    CHECK_EQ(cp.x, doctest::Approx(1.0f));
    CHECK_EQ(cp.y, doctest::Approx(1.0f));
    CHECK_EQ(cp.z, doctest::Approx(1.0f));
}

TEST_CASE("Obb - closest point outside") {
    Obb o(Vec3(0.0f, 0.0f, 0.0f), Vec3(2.0f, 2.0f, 2.0f), Mat3::identity());
    auto cp = o.closest_point(Vec3(10.0f, 0.0f, 0.0f));
    CHECK_EQ(cp.x, doctest::Approx(2.0f));
    CHECK_EQ(cp.y, doctest::Approx(0.0f));
    CHECK_EQ(cp.z, doctest::Approx(0.0f));
}
