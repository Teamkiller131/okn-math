#pragma once

#include <okn/math/common/types.hpp>
#include <okn/math/algebra/vec3.hpp>
#include <cmath>

namespace okn::math {

class Aabb;

class Sphere {
public:
    Vec3 center;
    f32 radius;

    Sphere() noexcept;
    Sphere(const Vec3& c, f32 r) noexcept;

    [[nodiscard]] auto contains(const Vec3& point) const noexcept -> bool;
    [[nodiscard]] auto intersects(const Sphere& other) const noexcept -> bool;
    [[nodiscard]] auto intersects(const Aabb& aabb) const noexcept -> bool;

    auto merge(const Sphere& other) noexcept -> void;
    [[nodiscard]] auto merged(const Sphere& other) const noexcept -> Sphere;
};

} // namespace okn::math
