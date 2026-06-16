#include <doctest/doctest.h>
#include <okn/math/algebra/transform.hpp>
#include <okn/math/common/constants.hpp>

using namespace okn::math;

namespace {
constexpr f32 kEps = 0.0005f;
auto approx(f32 v) { return doctest::Approx(v).epsilon(kEps); }
}

TEST_CASE("Transform - default is identity") {
    const Transform t;
    CHECK(approx_equal(t.to_mat4(), Mat4::identity()));
}

TEST_CASE("Transform - to_mat4 applies scale, then rotate, then translate") {
    Transform t;
    t.position = {10, 20, 0};
    t.scale = {2, 2, 2};
    const Vec3 p = t.to_mat4().transform_point({1, 0, 0});  // scaled to (2,0,0), then +pos
    CHECK(p.x == approx(12));
    CHECK(p.y == approx(20));
    CHECK(p.z == approx(0));
}

TEST_CASE("Transform - rotation about Z is applied before translation") {
    Transform t;
    t.position = {5, 0, 0};
    t.rotation = Quat::from_axis_angle({0, 0, 1}, half_pi_f);
    const Vec3 p = t.to_mat4().transform_point({1, 0, 0});  // rotate +X->+Y, then +x5
    CHECK(p.x == approx(5));
    CHECK(p.y == approx(1));
}

TEST_CASE("Transform - from_mat4 inverts to_mat4 (decompose . compose)") {
    Transform t;
    t.position = {3, -4, 7};
    t.rotation = Quat::from_axis_angle({0.2f, 0.5f, 0.84f}, 1.1f).normalize();
    t.scale = {2, 3, 4};

    const Transform back = Transform::from_mat4(t.to_mat4());
    CHECK(back.position.x == approx(t.position.x));
    CHECK(back.position.y == approx(t.position.y));
    CHECK(back.position.z == approx(t.position.z));
    CHECK(back.scale.x == approx(t.scale.x));
    CHECK(back.scale.y == approx(t.scale.y));
    CHECK(back.scale.z == approx(t.scale.z));

    // Quaternions q and -q are the same rotation; compare by their effect.
    const Vec3 probe{1, 2, 3};
    const Vec3 a = t.rotation.rotate(probe);
    const Vec3 b = back.rotation.rotate(probe);
    CHECK(a.x == approx(b.x));
    CHECK(a.y == approx(b.y));
    CHECK(a.z == approx(b.z));
}

TEST_CASE("Transform - equality") {
    Transform a;
    a.position = {1, 2, 3};
    Transform b = a;
    CHECK(a == b);
    b.scale = {2, 2, 2};
    CHECK(a != b);
}
