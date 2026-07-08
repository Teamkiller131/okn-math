#include <okn/math/util/hash.hpp>

#include <bit>

namespace okn::math {

// 64-bit mix in the boost::hash_combine style (golden-ratio constant + shifts).
// Deterministic across runs — pairs with the byte-image state hashes the engine's
// determinism harness uses (okn-core hash_bytes / okn-ecs state_hash).
auto hash_combine(u64 seed, u64 value) -> u64 {
    return seed ^ (value + 0x9e3779b97f4a7c15ull + (seed << 12) + (seed >> 4));
}

// Vector hashes fold each component's exact BIT PATTERN (bit_cast, not a float
// compare), so -0.0f and 0.0f hash differently — the point is bit-exactness.
auto hash_vec2(const Vec2& v) -> u64 {
    u64 h = hash_combine(0, std::bit_cast<u32>(v.x));
    return hash_combine(h, std::bit_cast<u32>(v.y));
}

auto hash_vec3(const Vec3& v) -> u64 {
    u64 h = hash_combine(0, std::bit_cast<u32>(v.x));
    h = hash_combine(h, std::bit_cast<u32>(v.y));
    return hash_combine(h, std::bit_cast<u32>(v.z));
}

auto hash_vec4(const Vec4& v) -> u64 {
    u64 h = hash_combine(0, std::bit_cast<u32>(v.x));
    h = hash_combine(h, std::bit_cast<u32>(v.y));
    h = hash_combine(h, std::bit_cast<u32>(v.z));
    return hash_combine(h, std::bit_cast<u32>(v.w));
}

} // namespace okn::math
