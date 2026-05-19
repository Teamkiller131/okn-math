#include <okn/math/geometry/frustum.hpp>
#include <cmath>

namespace okn::math {

Frustum::Frustum() noexcept {
    planes[0] = Plane({0.0f, 0.0f, -1.0f}, 0.0f);
    planes[1] = Plane({0.0f, 0.0f, 1.0f}, 1000.0f);
    planes[2] = Plane({1.0f, 0.0f, 0.0f}, 1.0f);
    planes[3] = Plane({-1.0f, 0.0f, 0.0f}, 1.0f);
    planes[4] = Plane({0.0f, -1.0f, 0.0f}, 1.0f);
    planes[5] = Plane({0.0f, 1.0f, 0.0f}, 1.0f);
}

Frustum::Frustum(const Mat4& view_proj) noexcept {
    const f32* m = view_proj.data;

    planes[0].normal = Vec3(
        m[3]  + m[0],
        m[7]  + m[4],
        m[11] + m[8]
    );
    planes[0].distance = m[15] + m[12];

    planes[1].normal = Vec3(
        m[3]  - m[0],
        m[7]  - m[4],
        m[11] - m[8]
    );
    planes[1].distance = m[15] - m[12];

    planes[2].normal = Vec3(
        m[3]  + m[1],
        m[7]  + m[5],
        m[11] + m[9]
    );
    planes[2].distance = m[15] + m[13];

    planes[3].normal = Vec3(
        m[3]  - m[1],
        m[7]  - m[5],
        m[11] - m[9]
    );
    planes[3].distance = m[15] - m[13];

    planes[4].normal = Vec3(
        m[3]  + m[2],
        m[7]  + m[6],
        m[11] + m[10]
    );
    planes[4].distance = m[15] + m[14];

    planes[5].normal = Vec3(
        m[3]  - m[2],
        m[7]  - m[6],
        m[11] - m[10]
    );
    planes[5].distance = m[15] - m[14];

    for (auto& plane : planes) {
        plane.normalize();
    }
}

auto Frustum::contains(const Vec3& point) const noexcept -> bool {
    for (const auto& plane : planes) {
        if (plane.distance_to(point) < 0.0f) {
            return false;
        }
    }
    return true;
}

auto Frustum::intersects(const Aabb& aabb) const noexcept -> bool {
    for (const auto& plane : planes) {
        Vec3 p{
            plane.normal.x >= 0.0f ? aabb.max.x : aabb.min.x,
            plane.normal.y >= 0.0f ? aabb.max.y : aabb.min.y,
            plane.normal.z >= 0.0f ? aabb.max.z : aabb.min.z
        };

        if (plane.distance_to(p) < 0.0f) {
            return false;
        }
    }
    return true;
}

auto Frustum::intersects(const Sphere& sphere) const noexcept -> bool {
    for (const auto& plane : planes) {
        if (plane.distance_to(sphere.center) < -sphere.radius) {
            return false;
        }
    }
    return true;
}

} // namespace okn::math
