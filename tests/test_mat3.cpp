#include <doctest/doctest.h>
#include <okn/math/algebra/mat3.hpp>
#include <okn/math/common/constants.hpp>

using namespace okn::math;

namespace {
constexpr f32 kEps = 0.0005f;
auto approx(f32 v) { return doctest::Approx(v).epsilon(kEps); }
}

TEST_CASE("Mat3 - multiply identity") {
    Mat3 m{1, 2, 3, 4, 5, 6, 7, 8, 10};
    CHECK(approx_equal(Mat3::identity() * m, m));
    CHECK(approx_equal(m * Mat3::identity(), m));
}

TEST_CASE("Mat3 - transform vec3") {
    Mat3 s = Mat3::scaling2d({2, 3});       // upper-left 2x2 scale
    const Vec3 r = s * Vec3{4, 5, 1};
    CHECK(r.x == approx(8));
    CHECK(r.y == approx(15));
    CHECK(r.z == approx(1));
}

TEST_CASE("Mat3 - transpose round-trips") {
    Mat3 m{1, 2, 3, 4, 5, 6, 7, 8, 10};
    CHECK(approx_equal(m.transposed().transposed(), m));
    CHECK(m.transposed().get(0, 2) == approx(m.get(2, 0)));
}

TEST_CASE("Mat3 - determinant and inverse") {
    Mat3 m{2, 0, 0, 0, 3, 0, 0, 0, 4};
    CHECK(m.determinant() == approx(24));
    CHECK(approx_equal(m * m.inverse(), Mat3::identity()));

    Mat3 r = Mat3::rotation2d(0.6f) * Mat3::scaling2d({2, 0.5f});
    CHECK(approx_equal(r * r.inverse(), Mat3::identity(), 1e-3f));
}

TEST_CASE("Mat3 - singular inverse falls back to identity") {
    Mat3 zero{0, 0, 0, 0, 0, 0, 0, 0, 0};
    CHECK(approx_equal(zero.inverse(), Mat3::identity()));
}

TEST_CASE("Mat3 - 2D affine translate then point/vector distinction") {
    const Mat3 t = Mat3::translation2d({10, -4});
    // A point picks up translation; a direction does not.
    const Vec2 p = t.transform_point({1, 2});
    const Vec2 d = t.transform_vector({1, 2});
    CHECK(p.x == approx(11));
    CHECK(p.y == approx(-2));
    CHECK(d.x == approx(1));
    CHECK(d.y == approx(2));
}

TEST_CASE("Mat3 - rotation2d rotates +X to +Y") {
    const Vec2 r = Mat3::rotation2d(half_pi_f).transform_vector({1, 0});
    CHECK(r.x == approx(0));
    CHECK(r.y == approx(1));
}
