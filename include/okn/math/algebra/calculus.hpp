#pragma once

#include <okn/math/algebra/vec3.hpp>

namespace okn::math {

// ── 中心差分步长 ──

inline constexpr f32 default_h = 1e-5f;

// ── 梯度: ∇f = (∂f/∂x, ∂f/∂y, ∂f/∂z) ──

/// 数值梯度（中心差分），对标量场 f(x,y,z) 求梯度
template <class F>
    requires requires(F f, f32 x, f32 y, f32 z) { { f(x, y, z) } -> std::convertible_to<f32>; }
[[nodiscard]] auto gradient(const F& f, f32 x, f32 y, f32 z, f32 h = default_h) -> Vec3 {
    return {
        (f(x + h, y, z) - f(x - h, y, z)) / (2.0f * h),
        (f(x, y + h, z) - f(x, y - h, z)) / (2.0f * h),
        (f(x, y, z + h) - f(x, y, z - h)) / (2.0f * h),
    };
}

/// 梯度，输入点 vec3
template <class F>
    requires requires(F f, f32 x, f32 y, f32 z) { { f(x, y, z) } -> std::convertible_to<f32>; }
[[nodiscard]] auto gradient(const F& f, const Vec3& p, f32 h = default_h) -> Vec3 {
    return gradient(f, p.x, p.y, p.z, h);
}

// ── 散度: ∇·F = ∂Fx/∂x + ∂Fy/∂y + ∂Fz/∂z ──

/// 数值散度（中心差分），对矢量场 F(x,y,z)→Vec3 求散度
template <class F>
    requires requires(F f, f32 x, f32 y, f32 z) { { f(x, y, z) } -> std::convertible_to<Vec3>; }
[[nodiscard]] auto divergence(const F& f, f32 x, f32 y, f32 z, f32 h = default_h) -> f32 {
    auto fx = (f(x + h, y, z).x - f(x - h, y, z).x) / (2.0f * h);
    auto fy = (f(x, y + h, z).y - f(x, y - h, z).y) / (2.0f * h);
    auto fz = (f(x, y, z + h).z - f(x, y, z - h).z) / (2.0f * h);
    return fx + fy + fz;
}

/// 散度，输入点 vec3
template <class F>
    requires requires(F f, f32 x, f32 y, f32 z) { { f(x, y, z) } -> std::convertible_to<Vec3>; }
[[nodiscard]] auto divergence(const F& f, const Vec3& p, f32 h = default_h) -> f32 {
    return divergence(f, p.x, p.y, p.z, h);
}

// ── 旋度: ∇×F = (∂Fz/∂y - ∂Fy/∂z, ∂Fx/∂z - ∂Fz/∂x, ∂Fy/∂x - ∂Fx/∂y) ──

/// 数值旋度（中心差分），对矢量场 F(x,y,z)→Vec3 求旋度
template <class F>
    requires requires(F f, f32 x, f32 y, f32 z) { { f(x, y, z) } -> std::convertible_to<Vec3>; }
[[nodiscard]] auto curl(const F& f, f32 x, f32 y, f32 z, f32 h = default_h) -> Vec3 {
    auto dFz_dy = (f(x, y + h, z).z - f(x, y - h, z).z) / (2.0f * h);
    auto dFy_dz = (f(x, y, z + h).y - f(x, y, z - h).y) / (2.0f * h);
    auto dFx_dz = (f(x, y, z + h).x - f(x, y, z - h).x) / (2.0f * h);
    auto dFz_dx = (f(x + h, y, z).z - f(x - h, y, z).z) / (2.0f * h);
    auto dFy_dx = (f(x + h, y, z).y - f(x - h, y, z).y) / (2.0f * h);
    auto dFx_dy = (f(x, y + h, z).x - f(x, y - h, z).x) / (2.0f * h);

    return {
        dFz_dy - dFy_dz,
        dFx_dz - dFz_dx,
        dFy_dx - dFx_dy,
    };
}

/// 旋度，输入点 vec3
template <class F>
    requires requires(F f, f32 x, f32 y, f32 z) { { f(x, y, z) } -> std::convertible_to<Vec3>; }
[[nodiscard]] auto curl(const F& f, const Vec3& p, f32 h = default_h) -> Vec3 {
    return curl(f, p.x, p.y, p.z, h);
}

// ── 拉普拉斯: ∇²f = ∂²f/∂x² + ∂²f/∂y² + ∂²f/∂z² ──

/// 标量场的拉普拉斯算子（中心差分）
template <class F>
    requires requires(F f, f32 x, f32 y, f32 z) { { f(x, y, z) } -> std::convertible_to<f32>; }
[[nodiscard]] auto laplacian(const F& f, f32 x, f32 y, f32 z, f32 h = default_h) -> f32 {
    auto d2x = (f(x + h, y, z) - 2.0f * f(x, y, z) + f(x - h, y, z)) / (h * h);
    auto d2y = (f(x, y + h, z) - 2.0f * f(x, y, z) + f(x, y - h, z)) / (h * h);
    auto d2z = (f(x, y, z + h) - 2.0f * f(x, y, z) + f(x, y, z - h)) / (h * h);
    return d2x + d2y + d2z;
}

template <class F>
    requires requires(F f, f32 x, f32 y, f32 z) { { f(x, y, z) } -> std::convertible_to<f32>; }
[[nodiscard]] auto laplacian(const F& f, const Vec3& p, f32 h = default_h) -> f32 {
    return laplacian(f, p.x, p.y, p.z, h);
}

} // namespace okn::math
