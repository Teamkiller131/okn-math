#include <okn/math/geometry/sphere.hpp>
#include <okn/math/geometry/aabb.hpp>
#include <algorithm>
#include <cmath>

namespace okn::math {

Sphere::Sphere() noexcept
    : center{}, radius(0.0f) {}

Sphere::Sphere(const Vec3& c, f32 r) noexcept
    : center(c), radius(r) {}

auto Sphere::contains(const Vec3& point) const noexcept -> bool {
    return (point - center).length_sq() <= radius * radius;
}

auto Sphere::intersects(const Sphere& other) const noexcept -> bool {
    f32 dist_sq = (center - other.center).length_sq();
    f32 r_sum = radius + other.radius;
    return dist_sq <= r_sum * r_sum;
}

auto Sphere::intersects(const Aabb& aabb) const noexcept -> bool {
    f32 sq_dist = 0.0f;

    for (int i = 0; i < 3; ++i) {
        f32 center_comp = (i == 0) ? center.x : (i == 1) ? center.y : center.z;
        f32 min_comp = (i == 0) ? aabb.min.x : (i == 1) ? aabb.min.y : aabb.min.z;
        f32 max_comp = (i == 0) ? aabb.max.x : (i == 1) ? aabb.max.y : aabb.max.z;

        if (center_comp < min_comp) {
            f32 d = center_comp - min_comp;
            sq_dist += d * d;
        } else if (center_comp > max_comp) {
            f32 d = center_comp - max_comp;
            sq_dist += d * d;
        }
    }

    return sq_dist <= radius * radius;
}

auto Sphere::merge(const Sphere& other) noexcept -> void {
    Vec3 dir = other.center - center;
    f32 dist = dir.length();

    if (dist + other.radius <= radius) {
        return;
    }
    if (dist + radius <= other.radius) {
        center = other.center;
        radius = other.radius;
        return;
    }

    f32 new_radius = (dist + radius + other.radius) * 0.5f;
    if (dist > 1e-8f) {
        center = center + dir * ((new_radius - radius) / dist);
    }
    radius = new_radius;
}

auto Sphere::merged(const Sphere& other) const noexcept -> Sphere {
    Sphere result = *this;
    result.merge(other);
    return result;
}

} // namespace okn::math
