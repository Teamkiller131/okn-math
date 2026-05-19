#include <doctest/doctest.h>
#include <okn/math/algebra/vec3.hpp>
#include <okn/math/geometry/aabb.hpp>
#include <okn/math/geometry/sphere.hpp>
#include <okn/math/geometry/bounds.hpp>

using okn::math::Vec3;
using okn::math::Aabb;
using okn::math::Sphere;
using okn::math::Bounds;
using okn::math::BoundsType;

TEST_CASE("Bounds - default construction") {
    Bounds b;
    CHECK_EQ(b.type(), BoundsType::Aabb);
}

TEST_CASE("Bounds - from aabb") {
    Aabb a(Vec3(0.0f, 0.0f, 0.0f), Vec3(1.0f, 1.0f, 1.0f));
    Bounds b(a);
    CHECK_EQ(b.type(), BoundsType::Aabb);
    CHECK(b.contains(Vec3(0.5f, 0.5f, 0.5f)));
    CHECK_FALSE(b.contains(Vec3(2.0f, 2.0f, 2.0f)));
}

TEST_CASE("Bounds - from sphere") {
    Sphere s(Vec3(0.0f, 0.0f, 0.0f), 5.0f);
    Bounds b(s);
    CHECK_EQ(b.type(), BoundsType::Sphere);
    CHECK(b.contains(Vec3(2.0f, 0.0f, 0.0f)));
    CHECK_FALSE(b.contains(Vec3(6.0f, 0.0f, 0.0f)));
}

TEST_CASE("Bounds - merge aabb + aabb") {
    Aabb a(Vec3(0.0f, 0.0f, 0.0f), Vec3(1.0f, 1.0f, 1.0f));
    Aabb b_aabb(Vec3(2.0f, 2.0f, 2.0f), Vec3(3.0f, 3.0f, 3.0f));
    Bounds ba(a);
    Bounds bb(b_aabb);
    ba.merge(bb);
    CHECK_EQ(ba.type(), BoundsType::Aabb);
}

TEST_CASE("Bounds - merge different types") {
    Aabb a(Vec3(0.0f, 0.0f, 0.0f), Vec3(1.0f, 1.0f, 1.0f));
    Sphere s(Vec3(3.0f, 0.0f, 0.0f), 1.0f);
    Bounds ba(a);
    Bounds bs(s);
    ba.merge(bs);
    CHECK_EQ(ba.type(), BoundsType::Sphere);
}
