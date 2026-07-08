#include <doctest/doctest.h>
#include <okn/math/util/hash.hpp>

namespace okn::math {

TEST_CASE("hash_combine is deterministic and order-sensitive") {
    CHECK_EQ(hash_combine(1, 2), hash_combine(1, 2));
    CHECK_NE(hash_combine(1, 2), hash_combine(2, 1));
    CHECK_NE(hash_combine(0, 0), hash_combine(hash_combine(0, 0), 0));  // chaining moves it
}

TEST_CASE("vector hashes are bit-exact") {
    const Vec3 a{1.0f, 2.0f, 3.0f};
    const Vec3 b{1.0f, 2.0f, 3.0f};
    CHECK_EQ(hash_vec3(a), hash_vec3(b));
    CHECK_NE(hash_vec3(a), hash_vec3(Vec3{1.0f, 2.0f, 3.0001f}));

    // Bit-pattern hashing: -0.0f == 0.0f as floats, but the hash distinguishes them
    // (the determinism harness cares about exact state bytes, not float equality).
    CHECK_NE(hash_vec2(Vec2{0.0f, 0.0f}), hash_vec2(Vec2{-0.0f, 0.0f}));

    // Component order matters: a permuted vector hashes differently.
    CHECK_NE(hash_vec4(Vec4{1, 2, 3, 4}), hash_vec4(Vec4{4, 3, 2, 1}));
}

} // namespace okn::math
