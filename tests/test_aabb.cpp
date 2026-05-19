#include <doctest/doctest.h>
#include <okn/math/algebra/vec3.hpp>
#include <okn/math/geometry/aabb.hpp>
#include <limits>

using okn::math::Vec3;
using okn::math::Aabb;

TEST_CASE("Aabb - default construction") {
    Aabb aabb;
    CHECK_FALSE(aabb.is_valid());
}

TEST_CASE("Aabb - from min/max") {
    Aabb aabb(Vec3(-1.0f, -2.0f, -3.0f), Vec3(1.0f, 2.0f, 3.0f));
    CHECK(aabb.is_valid());
    CHECK_EQ(aabb.min, Vec3(-1.0f, -2.0f, -3.0f));
    CHECK_EQ(aabb.max, Vec3(1.0f, 2.0f, 3.0f));
}

TEST_CASE("Aabb - empty()") {
    Aabb aabb = Aabb::empty();
    CHECK_FALSE(aabb.is_valid());
}

TEST_CASE("Aabb - center") {
    Aabb aabb(Vec3(-1.0f, -1.0f, -1.0f), Vec3(1.0f, 1.0f, 1.0f));
    CHECK_EQ(aabb.center(), Vec3(0.0f, 0.0f, 0.0f));
}

TEST_CASE("Aabb - extents") {
    Aabb aabb(Vec3(-1.0f, -2.0f, -3.0f), Vec3(1.0f, 2.0f, 3.0f));
    CHECK_EQ(aabb.extents(), Vec3(1.0f, 2.0f, 3.0f));
}

TEST_CASE("Aabb - size") {
    Aabb aabb(Vec3(0.0f, 0.0f, 0.0f), Vec3(2.0f, 4.0f, 6.0f));
    CHECK_EQ(aabb.size(), Vec3(2.0f, 4.0f, 6.0f));
}

TEST_CASE("Aabb - contains point") {
    Aabb aabb(Vec3(0.0f, 0.0f, 0.0f), Vec3(10.0f, 10.0f, 10.0f));
    CHECK(aabb.contains(Vec3(5.0f, 5.0f, 5.0f)));
    CHECK(aabb.contains(Vec3(0.0f, 0.0f, 0.0f)));
    CHECK(aabb.contains(Vec3(10.0f, 10.0f, 10.0f)));
    CHECK_FALSE(aabb.contains(Vec3(-1.0f, 0.0f, 0.0f)));
    CHECK_FALSE(aabb.contains(Vec3(11.0f, 0.0f, 0.0f)));
}

TEST_CASE("Aabb - contains aabb") {
    Aabb outer(Vec3(0.0f, 0.0f, 0.0f), Vec3(10.0f, 10.0f, 10.0f));
    Aabb inner(Vec3(2.0f, 2.0f, 2.0f), Vec3(8.0f, 8.0f, 8.0f));
    CHECK(outer.contains(inner));
    CHECK_FALSE(inner.contains(outer));
}

TEST_CASE("Aabb - intersects") {
    Aabb a(Vec3(0.0f, 0.0f, 0.0f), Vec3(10.0f, 10.0f, 10.0f));
    Aabb b(Vec3(5.0f, 5.0f, 5.0f), Vec3(15.0f, 15.0f, 15.0f));
    Aabb c(Vec3(11.0f, 11.0f, 11.0f), Vec3(20.0f, 20.0f, 20.0f));
    CHECK(a.intersects(b));
    CHECK_FALSE(a.intersects(c));
}

TEST_CASE("Aabb - merge point") {
    Aabb aabb(Vec3(0.0f, 0.0f, 0.0f), Vec3(1.0f, 1.0f, 1.0f));
    aabb.merge(Vec3(2.0f, 0.5f, 0.5f));
    CHECK_EQ(aabb.max, Vec3(2.0f, 1.0f, 1.0f));
    aabb.merge(Vec3(-1.0f, 0.5f, 0.5f));
    CHECK_EQ(aabb.min, Vec3(-1.0f, 0.0f, 0.0f));
}

TEST_CASE("Aabb - merge aabb") {
    Aabb a(Vec3(0.0f, 0.0f, 0.0f), Vec3(1.0f, 1.0f, 1.0f));
    Aabb b(Vec3(2.0f, 2.0f, 2.0f), Vec3(3.0f, 3.0f, 3.0f));
    a.merge(b);
    CHECK_EQ(a.min, Vec3(0.0f, 0.0f, 0.0f));
    CHECK_EQ(a.max, Vec3(3.0f, 3.0f, 3.0f));
}

TEST_CASE("Aabb - expand") {
    Aabb aabb(Vec3(0.0f, 0.0f, 0.0f), Vec3(10.0f, 10.0f, 10.0f));
    aabb.expand(1.0f);
    CHECK_EQ(aabb.min, Vec3(-1.0f, -1.0f, -1.0f));
    CHECK_EQ(aabb.max, Vec3(11.0f, 11.0f, 11.0f));
}

TEST_CASE("Aabb - merged (non-mutating)") {
    Aabb a(Vec3(0.0f, 0.0f, 0.0f), Vec3(1.0f, 1.0f, 1.0f));
    Aabb b(Vec3(5.0f, 5.0f, 5.0f), Vec3(6.0f, 6.0f, 6.0f));
    auto c = a.merged(b);
    CHECK_EQ(c.min, Vec3(0.0f, 0.0f, 0.0f));
    CHECK_EQ(c.max, Vec3(6.0f, 6.0f, 6.0f));
    CHECK_EQ(a.max, Vec3(1.0f, 1.0f, 1.0f)); // a unchanged
}

TEST_CASE("Aabb - degenerate cases") {
    Aabb point(Vec3(5.0f, 5.0f, 5.0f), Vec3(5.0f, 5.0f, 5.0f));
    CHECK(point.is_valid());
    CHECK(point.contains(Vec3(5.0f, 5.0f, 5.0f)));

    Aabb invalid(Vec3(5.0f, 5.0f, 5.0f), Vec3(0.0f, 0.0f, 0.0f));
    CHECK_FALSE(invalid.is_valid());
}
