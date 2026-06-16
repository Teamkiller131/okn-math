#include <doctest/doctest.h>
#include <okn/math/algebra/quat.hpp>
#include <okn/math/common/constants.hpp>

using namespace okn::math;

namespace {
constexpr f32 kEps = 0.0005f;
auto approx(f32 v) { return doctest::Approx(v).epsilon(kEps); }
}

TEST_CASE("Quat - identity is no rotation") {
    const Quat q = Quat::identity();
    CHECK(q.w == approx(1));
    const Vec3 v = q.rotate({1, 2, 3});
    CHECK(v.x == approx(1));
    CHECK(v.y == approx(2));
    CHECK(v.z == approx(3));
}

TEST_CASE("Quat - axis-angle about Z rotates +X to +Y") {
    const Quat q = Quat::from_axis_angle({0, 0, 1}, half_pi_f);
    const Vec3 v = q.rotate({1, 0, 0});
    CHECK(v.x == approx(0));
    CHECK(v.y == approx(1));
    CHECK(v.z == approx(0));
}

TEST_CASE("Quat - normalize gives unit length; inverse undoes rotation") {
    const Quat q = Quat{1, 2, 3, 4}.normalize();
    CHECK(q.length() == approx(1));
    const Quat r = q * q.inverse();
    // q * q^-1 == identity
    CHECK(r.x == approx(0));
    CHECK(r.y == approx(0));
    CHECK(r.z == approx(0));
    CHECK(std::abs(r.w) == approx(1));
}

TEST_CASE("Quat - multiply composes rotations") {
    const Quat a = Quat::from_axis_angle({0, 0, 1}, half_pi_f);
    const Quat ab = a * a;  // 90 + 90 = 180 about Z
    const Vec3 v = ab.rotate({1, 0, 0});
    CHECK(v.x == approx(-1));
    CHECK(v.y == approx(0));
}

TEST_CASE("Quat - to_mat4 matches Mat4::rotation_z") {
    const f32 angle = 0.8f;
    const Quat q = Quat::from_axis_angle({0, 0, 1}, angle);
    CHECK(approx_equal(q.to_mat4(), Mat4::rotation_z(angle), 1e-3f));
}

TEST_CASE("Quat - to_mat3 rotates consistently with rotate()") {
    const Quat q = Quat::from_axis_angle({0, 1, 0}, 0.5f);
    const Vec3 a = q.rotate({1, 0, 0});
    const Vec3 b = q.to_mat3() * Vec3{1, 0, 0};
    CHECK(a.x == approx(b.x));
    CHECK(a.y == approx(b.y));
    CHECK(a.z == approx(b.z));
}

TEST_CASE("Quat - from_euler single Z axis equals axis-angle Z") {
    const f32 angle = 0.6f;
    const Quat e = Quat::from_euler(0, 0, angle);
    const Quat a = Quat::from_axis_angle({0, 0, 1}, angle);
    CHECK(e.x == approx(a.x));
    CHECK(e.y == approx(a.y));
    CHECK(e.z == approx(a.z));
    CHECK(e.w == approx(a.w));
}

TEST_CASE("Quat - slerp hits the endpoints and the midpoint") {
    const Quat a = Quat::identity();
    const Quat b = Quat::from_axis_angle({0, 0, 1}, half_pi_f);
    const Quat s0 = Quat::slerp(a, b, 0.0f);
    const Quat s1 = Quat::slerp(a, b, 1.0f);
    CHECK(s0.w == approx(a.w));
    CHECK(s1.z == approx(b.z));

    const Quat mid = Quat::slerp(a, b, 0.5f);          // 45 degrees about Z
    const Quat ref = Quat::from_axis_angle({0, 0, 1}, half_pi_f * 0.5f);
    CHECK(mid.z == approx(ref.z));
    CHECK(mid.w == approx(ref.w));
}

TEST_CASE("Quat - angle_z extracts the 2D facing angle") {
    const f32 angle = 0.73f;
    const Quat q = Quat::from_axis_angle({0, 0, 1}, angle);
    CHECK(q.angle_z() == approx(angle));
}
