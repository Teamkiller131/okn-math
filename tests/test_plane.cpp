#include <doctest/doctest.h>
#include <okn/math/algebra/vec3.hpp>
#include <okn/math/geometry/plane.hpp>
#include <okn/math/common/constants.hpp>
#include <cmath>

using okn::math::Vec3;
using okn::math::Plane;
using okn::math::f32;

TEST_CASE("Plane - construction") {
    Plane p(Vec3(0.0f, 1.0f, 0.0f), -1.0f);
    CHECK_EQ(p.normal, Vec3(0.0f, 1.0f, 0.0f));
    CHECK_EQ(p.distance, -1.0f);
}

TEST_CASE("Plane - distance to point") {
    Plane p(Vec3(0.0f, 1.0f, 0.0f), 0.0f);
    CHECK_EQ(p.distance_to(Vec3(0.0f, 5.0f, 0.0f)), doctest::Approx(5.0f));
    CHECK_EQ(p.distance_to(Vec3(0.0f, -3.0f, 0.0f)), doctest::Approx(-3.0f));
    CHECK_EQ(p.distance_to(Vec3(0.0f, 0.0f, 0.0f)), doctest::Approx(0.0f));
}

TEST_CASE("Plane - which side") {
    Plane p(Vec3(0.0f, 1.0f, 0.0f), 0.0f);
    CHECK_EQ(p.which_side(Vec3(0.0f, 1.0f, 0.0f)), Plane::Side::Front);
    CHECK_EQ(p.which_side(Vec3(0.0f, -1.0f, 0.0f)), Plane::Side::Back);

    f32 eps = okn::math::epsilon_f * 0.5f;
    CHECK_EQ(p.which_side(Vec3(0.0f, eps, 0.0f)), Plane::Side::On);
}

TEST_CASE("Plane - normalize") {
    Plane p(Vec3(0.0f, 2.0f, 0.0f), 10.0f);
    p.normalize();
    CHECK_EQ(p.normal.length(), doctest::Approx(1.0f));
    CHECK_EQ(p.normal.x, doctest::Approx(0.0f));
    CHECK_EQ(p.normal.y, doctest::Approx(1.0f));
    CHECK_EQ(p.distance, doctest::Approx(5.0f));
}
