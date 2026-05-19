#pragma once

#include <okn/math/common/types.hpp>
#include <okn/math/algebra/vec3.hpp>
#include <okn/math/geometry/aabb.hpp>
#include <okn/math/geometry/sphere.hpp>
#include <okn/math/geometry/plane.hpp>
#include <okn/math/geometry/triangle.hpp>
#include <optional>
#include <cmath>
#include <algorithm>

namespace okn::math {

struct Ray {
    Vec3 origin;
    Vec3 direction;

    constexpr Ray() noexcept : origin{}, direction(0.0f, 0.0f, 1.0f) {}
    constexpr Ray(const Vec3& o, const Vec3& d) noexcept : origin(o), direction(d) {}

    [[nodiscard]] auto point_at(f32 t) const noexcept -> Vec3 {
        return origin + direction * t;
    }

    [[nodiscard]] auto intersects(const Aabb& aabb) const noexcept -> std::optional<f32>;

    [[nodiscard]] auto intersects(const Sphere& sphere) const noexcept -> std::optional<f32>;

    [[nodiscard]] auto intersects(const Plane& plane) const noexcept -> std::optional<f32>;

    [[nodiscard]] auto intersects(const struct Triangle& triangle) const noexcept -> std::optional<f32>;
};

inline auto Ray::intersects(const Aabb& aabb) const noexcept -> std::optional<f32> {
    f32 tmin = -std::numeric_limits<f32>::infinity();
    f32 tmax = std::numeric_limits<f32>::infinity();

    for (int i = 0; i < 3; ++i) {
        f32 origin_comp = (i == 0) ? origin.x : (i == 1) ? origin.y : origin.z;
        f32 dir_comp = (i == 0) ? direction.x : (i == 1) ? direction.y : direction.z;
        f32 min_comp = (i == 0) ? aabb.min.x : (i == 1) ? aabb.min.y : aabb.min.z;
        f32 max_comp = (i == 0) ? aabb.max.x : (i == 1) ? aabb.max.y : aabb.max.z;

        if (std::abs(dir_comp) < 1e-8f) {
            if (origin_comp < min_comp || origin_comp > max_comp) {
                return std::nullopt;
            }
        } else {
            f32 inv = 1.0f / dir_comp;
            f32 t1 = (min_comp - origin_comp) * inv;
            f32 t2 = (max_comp - origin_comp) * inv;
            if (t1 > t2) { std::swap(t1, t2); }
            tmin = std::max(tmin, t1);
            tmax = std::min(tmax, t2);
            if (tmin > tmax) { return std::nullopt; }
        }
    }
    return tmin >= 0.0f ? std::optional<f32>(tmin) : (tmax >= 0.0f ? std::optional<f32>(tmax) : std::nullopt);
}

inline auto Ray::intersects(const Sphere& sphere) const noexcept -> std::optional<f32> {
    Vec3 oc = origin - sphere.center;
    f32 a = direction.length_sq();
    f32 b = 2.0f * Vec3::dot(oc, direction);
    f32 c = oc.length_sq() - sphere.radius * sphere.radius;
    f32 disc = b * b - 4.0f * a * c;
    if (disc < 0.0f) { return std::nullopt; }
    f32 sqrt_disc = std::sqrt(disc);
    f32 t0 = (-b - sqrt_disc) / (2.0f * a);
    f32 t1 = (-b + sqrt_disc) / (2.0f * a);
    if (t0 >= 0.0f) { return t0; }
    if (t1 >= 0.0f) { return t1; }
    return std::nullopt;
}

inline auto Ray::intersects(const Plane& plane) const noexcept -> std::optional<f32> {
    f32 denom = Vec3::dot(plane.normal, direction);
    if (std::abs(denom) < 1e-8f) { return std::nullopt; }
    f32 t = -(Vec3::dot(plane.normal, origin) + plane.distance) / denom;
    if (t < 0.0f) { return std::nullopt; }
    return t;
}

inline auto Ray::intersects(const struct Triangle& triangle) const noexcept -> std::optional<f32> {
    Vec3 edge1 = triangle.b - triangle.a;
    Vec3 edge2 = triangle.c - triangle.a;
    Vec3 h = Vec3::cross(direction, edge2);
    f32 a_det = Vec3::dot(edge1, h);

    if (std::abs(a_det) < 1e-8f) { return std::nullopt; }

    f32 inv_det = 1.0f / a_det;
    Vec3 s = origin - triangle.a;
    f32 u = inv_det * Vec3::dot(s, h);
    if (u < 0.0f || u > 1.0f) { return std::nullopt; }

    Vec3 q = Vec3::cross(s, edge1);
    f32 v = inv_det * Vec3::dot(direction, q);
    if (v < 0.0f || u + v > 1.0f) { return std::nullopt; }

    f32 t = inv_det * Vec3::dot(edge2, q);
    if (t < 0.0f) { return std::nullopt; }
    return t;
}

} // namespace okn::math
