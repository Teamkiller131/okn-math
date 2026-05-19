#pragma once

#include <okn/math/common/types.hpp>
#include <okn/math/algebra/vec3.hpp>
#include <okn/math/algebra/mat3.hpp>
#include <okn/math/geometry/aabb.hpp>
#include <cmath>
#include <algorithm>

namespace okn::math {

struct Obb {
    Vec3 center;
    Vec3 extent;
    Mat3 orientation;

    constexpr Obb() noexcept : center{}, extent(1.0f, 1.0f, 1.0f), orientation{} {}

    constexpr Obb(const Vec3& c, const Vec3& e, const Mat3& o) noexcept
        : center(c), extent(e), orientation(o) {}

    static auto from_aabb(const Aabb& aabb) noexcept -> Obb {
        Vec3 c = aabb.center();
        Vec3 e = aabb.extents();
        return {c, e, Mat3::identity()};
    }

    [[nodiscard]] auto closest_point(const Vec3& point) const noexcept -> Vec3 {
        Vec3 d = point - center;
        Vec3 result = center;

        for (int i = 0; i < 3; ++i) {
            f32 axis_x = orientation.get(i, 0);
            f32 axis_y = orientation.get(i, 1);
            f32 axis_z = orientation.get(i, 2);
            f32 dist = axis_x * d.x + axis_y * d.y + axis_z * d.z;

            f32 half_ext = (i == 0) ? extent.x : (i == 1) ? extent.y : extent.z;
            f32 clamped = std::clamp(dist, -half_ext, half_ext);

            result.x += clamped * axis_x;
            result.y += clamped * axis_y;
            result.z += clamped * axis_z;
        }
        return result;
    }
};

} // namespace okn::math
