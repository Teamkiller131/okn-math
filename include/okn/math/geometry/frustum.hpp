#pragma once

#include <okn/math/common/types.hpp>
#include <okn/math/algebra/vec3.hpp>
#include <okn/math/algebra/mat4.hpp>
#include <okn/math/geometry/plane.hpp>
#include <okn/math/geometry/aabb.hpp>
#include <okn/math/geometry/sphere.hpp>
#include <array>

namespace okn::math {

class Frustum {
public:
    std::array<Plane, 6> planes;

    Frustum() noexcept;
    explicit Frustum(const Mat4& view_proj) noexcept;

    [[nodiscard]] auto contains(const Vec3& point) const noexcept -> bool;
    [[nodiscard]] auto intersects(const Aabb& aabb) const noexcept -> bool;
    [[nodiscard]] auto intersects(const Sphere& sphere) const noexcept -> bool;
};

} // namespace okn::math
