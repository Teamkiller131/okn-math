#pragma once

#include <okn/math/common/types.hpp>
#include <okn/math/algebra/vec3.hpp>
#include <algorithm>
#include <limits>

namespace okn::math {

class Aabb {
public:
    Vec3 min;
    Vec3 max;

    Aabb() noexcept;
    Aabb(const Vec3& mn, const Vec3& mx) noexcept;

    static auto empty() noexcept -> Aabb;

    [[nodiscard]] auto center() const noexcept -> Vec3;
    [[nodiscard]] auto extents() const noexcept -> Vec3;
    [[nodiscard]] auto size() const noexcept -> Vec3;
    [[nodiscard]] auto is_valid() const noexcept -> bool;

    [[nodiscard]] auto contains(const Vec3& point) const noexcept -> bool;
    [[nodiscard]] auto contains(const Aabb& other) const noexcept -> bool;
    [[nodiscard]] auto intersects(const Aabb& other) const noexcept -> bool;

    auto merge(const Vec3& point) noexcept -> void;
    auto merge(const Aabb& other) noexcept -> void;
    auto expand(f32 delta) noexcept -> void;

    [[nodiscard]] auto merged(const Vec3& point) const noexcept -> Aabb;
    [[nodiscard]] auto merged(const Aabb& other) const noexcept -> Aabb;
};

} // namespace okn::math
