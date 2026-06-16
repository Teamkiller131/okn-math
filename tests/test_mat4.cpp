#include <doctest/doctest.h>
#include <okn/math/algebra/mat4.hpp>
#include <okn/math/common/constants.hpp>

using namespace okn::math;

namespace {
constexpr f32 kEps = 0.0005f;
auto approx(f32 v) { return doctest::Approx(v).epsilon(kEps); }
}

TEST_CASE("Mat4 - identity and multiply identity") {
    Mat4 m{
        1, 2, 3, 4,
        5, 6, 7, 8,
        9, 10, 11, 12,
        13, 14, 15, 16};
    CHECK(approx_equal(Mat4::identity() * m, m));
    CHECK(approx_equal(m * Mat4::identity(), m));
}

TEST_CASE("Mat4 - multiply is row-by-column") {
    // A scales by 2, B translates by (10,20,30). A*B scales the translated point.
    const Mat4 a = Mat4::scaling({2, 2, 2});
    const Mat4 b = Mat4::translation({10, 20, 30});
    const Mat4 ab = a * b;
    const Vec3 p = ab.transform_point({0, 0, 0});
    CHECK(p.x == approx(20));
    CHECK(p.y == approx(40));
    CHECK(p.z == approx(60));
}

TEST_CASE("Mat4 - translation and scaling transform points") {
    CHECK(Mat4::translation({1, 2, 3}).transform_point({0, 0, 0}).y == approx(2));
    const Vec3 s = Mat4::scaling({2, 3, 4}).transform_point({1, 1, 1});
    CHECK(s.x == approx(2));
    CHECK(s.y == approx(3));
    CHECK(s.z == approx(4));
}

TEST_CASE("Mat4 - rotation_z rotates +X to +Y") {
    const Vec3 r = Mat4::rotation_z(half_pi_f).transform_point({1, 0, 0});
    CHECK(r.x == approx(0));
    CHECK(r.y == approx(1));
    CHECK(r.z == approx(0));
}

TEST_CASE("Mat4 - transpose") {
    Mat4 m{
        1, 2, 3, 4,
        5, 6, 7, 8,
        9, 10, 11, 12,
        13, 14, 15, 16};
    const Mat4 t = m.transposed();
    CHECK(t.get(0, 1) == approx(m.get(1, 0)));
    CHECK(t.get(2, 3) == approx(m.get(3, 2)));
    CHECK(approx_equal(t.transposed(), m));
}

TEST_CASE("Mat4 - determinant of scaling") {
    CHECK(Mat4::scaling({2, 3, 4}).determinant() == approx(24));
    CHECK(Mat4::identity().determinant() == approx(1));
}

TEST_CASE("Mat4 - inverse times original is identity") {
    const Mat4 m = Mat4::translation({3, -2, 5})
                 * Mat4::rotation_z(0.7f)
                 * Mat4::scaling({2, 4, 0.5f});
    CHECK(approx_equal(m * m.inverse(), Mat4::identity(), 1e-3f));
    CHECK(approx_equal(m.inverse() * m, Mat4::identity(), 1e-3f));
}

TEST_CASE("Mat4 - singular inverse falls back to identity") {
    const Mat4 zero = Mat4::scaling({0, 0, 0});
    CHECK(approx_equal(zero.inverse(), Mat4::identity()));
}

TEST_CASE("Mat4 - ortho maps the view box corners to the NDC cube") {
    const Mat4 o = Mat4::ortho(0, 800, 0, 600, -1, 1);
    const Vec3 lo = o.transform_point({0, 0, 0});
    const Vec3 hi = o.transform_point({800, 600, 0});
    CHECK(lo.x == approx(-1));
    CHECK(lo.y == approx(-1));
    CHECK(hi.x == approx(1));
    CHECK(hi.y == approx(1));
}

TEST_CASE("Mat4 - look_at places the target in front along -Z") {
    const Mat4 v = Mat4::look_at({0, 0, 5}, {0, 0, 0}, {0, 1, 0});
    const Vec3 origin = v.transform_point({0, 0, 0});
    CHECK(origin.x == approx(0));
    CHECK(origin.y == approx(0));
    CHECK(origin.z == approx(-5));
}

TEST_CASE("Mat4 - perspective keeps a forward point inside the frustum") {
    const Mat4 p = Mat4::perspective(half_pi_f, 1.0f, 0.1f, 100.0f);
    const Vec4 clip = p * Vec4{0, 0, -1, 1};   // 1 unit in front
    CHECK(clip.w == approx(1));                // -z becomes +w
}
