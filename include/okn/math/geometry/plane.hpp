#pragma once

#include <okn/math/common/types.hpp>
#include <okn/math/algebra/vec3.hpp>
#include <okn/math/common/constants.hpp>
#include <cmath>

namespace okn::math {

class Plane {
public:
    Vec3 normal;
    f32 distance;

    enum class Side {
        Front,
        Back,
        On
    };

    constexpr Plane() noexcept : normal(0.0f, 1.0f, 0.0f), distance(0.0f) {}
    constexpr Plane(const Vec3& n, f32 d) noexcept : normal(n), distance(d) {}

    auto normalize() noexcept -> void {
        f32 len_sq = normal.length_sq();
        if (len_sq <= 0.0f) { return; }
        f32 inv = 1.0f / std::sqrt(len_sq);
        normal.x *= inv;
        normal.y *= inv;
        normal.z *= inv;
        distance *= inv;
    }

    [[nodiscard]] auto normalized() const noexcept -> Plane {
        Plane result = *this;
        result.normalize();
        return result;
    }

    [[nodiscard]] auto distance_to(const Vec3& point) const noexcept -> f32 {
        return Vec3::dot(normal, point) + distance;
    }

    [[nodiscard]] auto which_side(const Vec3& point) const noexcept -> Side {
        f32 d = distance_to(point);
        if (d > epsilon_f) { return Side::Front; }
        if (d < -epsilon_f) { return Side::Back; }
        return Side::On;
    }
};

} // namespace okn::math
