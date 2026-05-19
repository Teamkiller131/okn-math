#pragma once

#include <okn/math/common/types.hpp>
#include <okn/math/algebra/vec3.hpp>
#include <okn/math/algebra/quat.hpp>
#include <okn/math/algebra/mat4.hpp>

namespace okn::math {

class Transform {
public:
    Vec3 position{0.0f, 0.0f, 0.0f};
    Quat rotation{};
    Vec3 scale{1.0f, 1.0f, 1.0f};

    constexpr Transform() noexcept = default;
    Transform(const Vec3& pos, const Quat& rot, const Vec3& scl) noexcept
        : position(pos), rotation(rot), scale(scl) {}

    [[nodiscard]] auto to_mat4() const noexcept -> Mat4;
    [[nodiscard]] static auto from_mat4(const Mat4& m) -> Transform;

    [[nodiscard]] auto operator==(const Transform& rhs) const noexcept -> bool;
    [[nodiscard]] auto operator!=(const Transform& rhs) const noexcept -> bool;
};

} // namespace okn::math
