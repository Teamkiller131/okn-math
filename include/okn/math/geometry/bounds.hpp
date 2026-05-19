#pragma once

#include <okn/math/common/types.hpp>
#include <okn/math/algebra/vec3.hpp>
#include <okn/math/geometry/aabb.hpp>
#include <okn/math/geometry/sphere.hpp>
#include <variant>
#include <cmath>
#include <algorithm>

namespace okn::math {

enum class BoundsType : u8 {
    Aabb   = 0,
    Sphere = 1
};

class Bounds {
public:
    Bounds() noexcept : data_(Aabb()) {}
    explicit Bounds(const Aabb& aabb) noexcept : data_(aabb) {}
    explicit Bounds(const Sphere& sphere) noexcept : data_(sphere) {}

    [[nodiscard]] auto type() const noexcept -> BoundsType {
        return std::holds_alternative<Aabb>(data_) ? BoundsType::Aabb : BoundsType::Sphere;
    }

    [[nodiscard]] auto as_aabb() const noexcept -> const Aabb& {
        return std::get<Aabb>(data_);
    }
    [[nodiscard]] auto as_sphere() const noexcept -> const Sphere& {
        return std::get<Sphere>(data_);
    }

    [[nodiscard]] auto contains(const Vec3& point) const noexcept -> bool {
        if (std::holds_alternative<Aabb>(data_)) {
            return std::get<Aabb>(data_).contains(point);
        } else {
            return std::get<Sphere>(data_).contains(point);
        }
    }

    auto merge(const Bounds& other) noexcept -> void {
        if (type() == BoundsType::Aabb && other.type() == BoundsType::Aabb) {
            auto& a = std::get<Aabb>(data_);
            a.merge(std::get<Aabb>(other.data_));
        } else {
            Bounds s1 = to_bounds_sphere();
            Bounds s2 = other.to_bounds_sphere();
            Sphere merged_sphere = s1.as_sphere().merged(s2.as_sphere());
            *this = Bounds(merged_sphere);
        }
    }

private:
    [[nodiscard]] auto to_bounds_sphere() const noexcept -> Bounds {
        if (std::holds_alternative<Sphere>(data_)) { return *this; }
        const auto& aabb = std::get<Aabb>(data_);
        Vec3 c = aabb.center();
        Vec3 e = aabb.extents();
        f32 r = std::max({e.x, e.y, e.z});
        return Bounds(Sphere(c, r));
    }

    std::variant<Aabb, Sphere> data_;
};

} // namespace okn::math
