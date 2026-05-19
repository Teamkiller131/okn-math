#pragma once

#include <okn/math/common/types.hpp>
#include <okn/math/algebra/vec3.hpp>
#include <okn/math/geometry/aabb.hpp>
#include <okn/math/geometry/sphere.hpp>
#include <okn/math/geometry/ray.hpp>
#include <okn/math/geometry/triangle.hpp>
#include <okn/math/geometry/plane.hpp>
#include <optional>
#include <algorithm>
#include <cmath>

namespace okn::math {

[[nodiscard]] inline auto aabb_aabb(const Aabb& a, const Aabb& b) noexcept -> bool {
    return a.intersects(b);
}

[[nodiscard]] inline auto sphere_sphere(const Sphere& a, const Sphere& b) noexcept -> bool {
    return a.intersects(b);
}

[[nodiscard]] inline auto sphere_aabb(const Sphere& s, const Aabb& a) noexcept -> bool {
    return s.intersects(a);
}

[[nodiscard]] inline auto ray_aabb(const Ray& r, const Aabb& a) noexcept -> std::optional<f32> {
    return r.intersects(a);
}

[[nodiscard]] inline auto ray_sphere(const Ray& r, const Sphere& s) noexcept -> std::optional<f32> {
    return r.intersects(s);
}

[[nodiscard]] inline auto ray_triangle(const Ray& r, const Triangle& t) noexcept -> std::optional<f32> {
    return r.intersects(t);
}

[[nodiscard]] inline auto ray_plane(const Ray& r, const Plane& p) noexcept -> std::optional<f32> {
    return r.intersects(p);
}

} // namespace okn::math
