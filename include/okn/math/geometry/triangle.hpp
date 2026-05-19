#pragma once

#include <okn/math/common/types.hpp>
#include <okn/math/algebra/vec3.hpp>
#include <cmath>
#include <algorithm>

namespace okn::math {

struct Triangle {
    Vec3 a;
    Vec3 b;
    Vec3 c;

    constexpr Triangle() noexcept : a{}, b(1.0f, 0.0f, 0.0f), c(0.0f, 1.0f, 0.0f) {}
    constexpr Triangle(const Vec3& va, const Vec3& vb, const Vec3& vc) noexcept : a(va), b(vb), c(vc) {}

    [[nodiscard]] auto normal() const noexcept -> Vec3 {
        return Vec3::cross(b - a, c - a).normalized();
    }

    [[nodiscard]] auto area() const noexcept -> f32 {
        return 0.5f * Vec3::cross(b - a, c - a).length();
    }

    [[nodiscard]] auto barycentric(const Vec3& point) const noexcept -> Vec3 {
        Vec3 v0 = b - a;
        Vec3 v1 = c - a;
        Vec3 v2 = point - a;
        f32 d00 = Vec3::dot(v0, v0);
        f32 d01 = Vec3::dot(v0, v1);
        f32 d11 = Vec3::dot(v1, v1);
        f32 d20 = Vec3::dot(v2, v0);
        f32 d21 = Vec3::dot(v2, v1);
        f32 denom = d00 * d11 - d01 * d01;
        if (std::abs(denom) < 1e-12f) { return {1.0f / 3.0f, 1.0f / 3.0f, 1.0f / 3.0f}; }
        f32 v = (d11 * d20 - d01 * d21) / denom;
        f32 w = (d00 * d21 - d01 * d20) / denom;
        f32 u = 1.0f - v - w;
        return {u, v, w};
    }

    [[nodiscard]] auto closest_point(const Vec3& point) const noexcept -> Vec3 {
        Vec3 ab = b - a;
        Vec3 ac = c - a;
        Vec3 ap = point - a;
        f32 d1 = Vec3::dot(ab, ap);
        f32 d2 = Vec3::dot(ac, ap);
        if (d1 <= 0.0f && d2 <= 0.0f) { return a; }

        Vec3 bp = point - b;
        f32 d3 = Vec3::dot(ab, bp);
        f32 d4 = Vec3::dot(ac, bp);
        if (d3 >= 0.0f && d4 <= d3) { return b; }

        f32 vc = d1 * d4 - d3 * d2;
        if (vc <= 0.0f && d1 >= 0.0f && d3 <= 0.0f) {
            f32 v = d1 / (d1 - d3);
            return a + ab * v;
        }

        Vec3 cp = point - c;
        f32 d5 = Vec3::dot(ab, cp);
        f32 d6 = Vec3::dot(ac, cp);
        if (d6 >= 0.0f && d5 <= d6) { return c; }

        f32 vb = d5 * d2 - d1 * d6;
        if (vb <= 0.0f && d2 >= 0.0f && d6 <= 0.0f) {
            f32 w = d2 / (d2 - d6);
            return a + ac * w;
        }

        f32 va = d3 * d6 - d5 * d4;
        if (va <= 0.0f && (d4 - d3) >= 0.0f && (d5 - d6) >= 0.0f) {
            f32 w = (d4 - d3) / ((d4 - d3) + (d5 - d6));
            return b + (c - b) * w;
        }

        f32 denom = 1.0f / (va + vb + vc);
        f32 v = vb * denom;
        f32 w = vc * denom;
        return a + ab * v + ac * w;
    }
};

} // namespace okn::math
