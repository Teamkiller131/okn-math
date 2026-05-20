#include <doctest/doctest.h>
#include <okn/math/algebra/calculus.hpp>
#include <okn/math/algebra/vec3.hpp>
#include <cmath>

using namespace okn::math;

// 测试用标量场: f(x,y,z) = x² + 2y² + 3z²
// ∇f = (2x, 4y, 6z)
// ∇²f = 2 + 4 + 6 = 12
static auto scalar_field(f32 x, f32 y, f32 z) -> f32 {
    return x * x + 2.0f * y * y + 3.0f * z * z;
}

// 测试用矢量场: F(x,y,z) = (y·z, x·z, x·y)
// ∇·F = 0 + 0 + 0 = 0 (无散场)
// ∇×F = (x - x, y - y, z - z) = (0, 0, 0) (无旋场)
static auto vector_field(f32 x, f32 y, f32 z) -> Vec3 {
    return {y * z, x * z, x * y};
}

TEST_CASE("okn::math::calculus - gradient") {
    auto g = gradient(scalar_field, 1.0f, 2.0f, 3.0f);
    // f32 precision: f(x)=36 dominates h*perturbation. epsilon 0.01 accounts for f32 mantissa limits.
    CHECK(g.x == doctest::Approx(2.0f * 1.0f).epsilon(0.01f));
    CHECK(g.y == doctest::Approx(4.0f * 2.0f).epsilon(0.01f));
    CHECK(g.z == doctest::Approx(6.0f * 3.0f).epsilon(0.01f));
}

TEST_CASE("okn::math::calculus - gradient (vec3 input)") {
    auto g = gradient(scalar_field, Vec3{1.0f, 2.0f, 3.0f});
    CHECK(g.x == doctest::Approx(2.0f).epsilon(0.01f));
}

TEST_CASE("okn::math::calculus - divergence") {
    auto d = divergence(vector_field, 1.0f, 2.0f, 3.0f);
    CHECK(d == doctest::Approx(0.0f).epsilon(0.02f));
}

TEST_CASE("okn::math::calculus - curl") {
    auto c = curl(vector_field, 1.0f, 2.0f, 3.0f);
    CHECK(c.x == doctest::Approx(0.0f).epsilon(0.02f));
    CHECK(c.y == doctest::Approx(0.0f).epsilon(0.02f));
    CHECK(c.z == doctest::Approx(0.0f).epsilon(0.02f));
}

TEST_CASE("okn::math::calculus - curl of gradient is zero") {
    auto g = [](f32 x, f32 y, f32 z) -> Vec3 {
        return gradient(scalar_field, x, y, z);
    };
    auto c = curl(g, 1.0f, 2.0f, 3.0f, 1e-4f);
    CHECK(c.x == doctest::Approx(0.0f).epsilon(0.05f));
    CHECK(c.y == doctest::Approx(0.0f).epsilon(0.05f));
    CHECK(c.z == doctest::Approx(0.0f).epsilon(0.05f));
}

TEST_CASE("okn::math::calculus - laplacian") {
    auto l = laplacian(scalar_field, 0.0f, 0.0f, 0.0f);
    CHECK(l == doctest::Approx(12.0f).epsilon(0.1f));
}
