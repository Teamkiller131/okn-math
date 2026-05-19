#include <okn/math/geometry/aabb.hpp>
#include <limits>

namespace okn::math {

Aabb::Aabb() noexcept
    : min(std::numeric_limits<f32>::max(),
          std::numeric_limits<f32>::max(),
          std::numeric_limits<f32>::max())
    , max(-std::numeric_limits<f32>::max(),
          -std::numeric_limits<f32>::max(),
          -std::numeric_limits<f32>::max()) {}

Aabb::Aabb(const Vec3& mn, const Vec3& mx) noexcept
    : min(mn), max(mx) {}

auto Aabb::empty() noexcept -> Aabb {
    return {};
}

auto Aabb::center() const noexcept -> Vec3 {
    return (min + max) * 0.5f;
}

auto Aabb::extents() const noexcept -> Vec3 {
    return (max - min) * 0.5f;
}

auto Aabb::size() const noexcept -> Vec3 {
    return max - min;
}

auto Aabb::is_valid() const noexcept -> bool {
    return min.x <= max.x && min.y <= max.y && min.z <= max.z;
}

auto Aabb::contains(const Vec3& point) const noexcept -> bool {
    return point.x >= min.x && point.x <= max.x &&
           point.y >= min.y && point.y <= max.y &&
           point.z >= min.z && point.z <= max.z;
}

auto Aabb::contains(const Aabb& other) const noexcept -> bool {
    return contains(other.min) && contains(other.max);
}

auto Aabb::intersects(const Aabb& other) const noexcept -> bool {
    return min.x <= other.max.x && max.x >= other.min.x &&
           min.y <= other.max.y && max.y >= other.min.y &&
           min.z <= other.max.z && max.z >= other.min.z;
}

auto Aabb::merge(const Vec3& point) noexcept -> void {
    min.x = point.x < min.x ? point.x : min.x;
    min.y = point.y < min.y ? point.y : min.y;
    min.z = point.z < min.z ? point.z : min.z;
    max.x = point.x > max.x ? point.x : max.x;
    max.y = point.y > max.y ? point.y : max.y;
    max.z = point.z > max.z ? point.z : max.z;
}

auto Aabb::merge(const Aabb& other) noexcept -> void {
    merge(other.min);
    merge(other.max);
}

auto Aabb::expand(f32 delta) noexcept -> void {
    Vec3 d(delta, delta, delta);
    min = min - d;
    max = max + d;
}

auto Aabb::merged(const Vec3& point) const noexcept -> Aabb {
    Aabb result = *this;
    result.merge(point);
    return result;
}

auto Aabb::merged(const Aabb& other) const noexcept -> Aabb {
    Aabb result = *this;
    result.merge(other);
    return result;
}

} // namespace okn::math
