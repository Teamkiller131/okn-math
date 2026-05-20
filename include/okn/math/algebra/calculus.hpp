#pragma once

#include <okn/math/algebra/vec3.hpp>

namespace okn::math {

// ── 中心差分步长（f32 最优步长 ≈ sqrt(epsilon) ≈ 3e-4，取 1e-4 ──

inline constexpr f64 kDefaultH = 1e-4;

// ── 梯度: ∇f = (∂f/∂x, ∂f/∂y, ∂f/∂z) ──

template <class F>
    requires requires(F f, f32 x, f32 y, f32 z) { { f(x, y, z) } -> std::convertible_to<f32>; }
[[nodiscard]] auto gradient(const F& f, f32 x, f32 y, f32 z, f64 h = kDefaultH) -> Vec3 {
    f64 h2 = 2.0 * h;
    return {
        static_cast<f32>((static_cast<f64>(f(static_cast<f32>(x + h), y, z)) - static_cast<f64>(f(static_cast<f32>(x - h), y, z))) / h2),
        static_cast<f32>((static_cast<f64>(f(x, static_cast<f32>(y + h), z)) - static_cast<f64>(f(x, static_cast<f32>(y - h), z))) / h2),
        static_cast<f32>((static_cast<f64>(f(x, y, static_cast<f32>(z + h))) - static_cast<f64>(f(x, y, static_cast<f32>(z - h)))) / h2),
    };
}

template <class F>
    requires requires(F f, f32 x, f32 y, f32 z) { { f(x, y, z) } -> std::convertible_to<f32>; }
[[nodiscard]] auto gradient(const F& f, const Vec3& p, f64 h = kDefaultH) -> Vec3 {
    return gradient(f, p.x, p.y, p.z, h);
}

// ── 散度: ∇·F = ∂Fx/∂x + ∂Fy/∂y + ∂Fz/∂z ──

template <class F>
    requires requires(F f, f32 x, f32 y, f32 z) { { f(x, y, z) } -> std::convertible_to<Vec3>; }
[[nodiscard]] auto divergence(const F& f, f32 x, f32 y, f32 z, f64 h = kDefaultH) -> f32 {
    f64 h2 = 2.0 * h;
    auto fx = (static_cast<f64>(f(static_cast<f32>(x + h), y, z).x) - static_cast<f64>(f(static_cast<f32>(x - h), y, z).x)) / h2;
    auto fy = (static_cast<f64>(f(x, static_cast<f32>(y + h), z).y) - static_cast<f64>(f(x, static_cast<f32>(y - h), z).y)) / h2;
    auto fz = (static_cast<f64>(f(x, y, static_cast<f32>(z + h)).z) - static_cast<f64>(f(x, y, static_cast<f32>(z - h)).z)) / h2;
    return static_cast<f32>(fx + fy + fz);
}

template <class F>
    requires requires(F f, f32 x, f32 y, f32 z) { { f(x, y, z) } -> std::convertible_to<Vec3>; }
[[nodiscard]] auto divergence(const F& f, const Vec3& p, f64 h = kDefaultH) -> f32 {
    return divergence(f, p.x, p.y, p.z, h);
}

// ── 旋度: ∇×F ──

template <class F>
    requires requires(F f, f32 x, f32 y, f32 z) { { f(x, y, z) } -> std::convertible_to<Vec3>; }
[[nodiscard]] auto curl(const F& f, f32 x, f32 y, f32 z, f64 h = kDefaultH) -> Vec3 {
    f64 h2 = 2.0 * h;
    auto dFz_dy = (static_cast<f64>(f(x, static_cast<f32>(y + h), z).z) - static_cast<f64>(f(x, static_cast<f32>(y - h), z).z)) / h2;
    auto dFy_dz = (static_cast<f64>(f(x, y, static_cast<f32>(z + h)).y) - static_cast<f64>(f(x, y, static_cast<f32>(z - h)).y)) / h2;
    auto dFx_dz = (static_cast<f64>(f(x, y, static_cast<f32>(z + h)).x) - static_cast<f64>(f(x, y, static_cast<f32>(z - h)).x)) / h2;
    auto dFz_dx = (static_cast<f64>(f(static_cast<f32>(x + h), y, z).z) - static_cast<f64>(f(static_cast<f32>(x - h), y, z).z)) / h2;
    auto dFy_dx = (static_cast<f64>(f(static_cast<f32>(x + h), y, z).y) - static_cast<f64>(f(static_cast<f32>(x - h), y, z).y)) / h2;
    auto dFx_dy = (static_cast<f64>(f(x, static_cast<f32>(y + h), z).x) - static_cast<f64>(f(x, static_cast<f32>(y - h), z).x)) / h2;

    return {
        static_cast<f32>(dFz_dy - dFy_dz),
        static_cast<f32>(dFx_dz - dFz_dx),
        static_cast<f32>(dFy_dx - dFx_dy),
    };
}

template <class F>
    requires requires(F f, f32 x, f32 y, f32 z) { { f(x, y, z) } -> std::convertible_to<Vec3>; }
[[nodiscard]] auto curl(const F& f, const Vec3& p, f64 h = kDefaultH) -> Vec3 {
    return curl(f, p.x, p.y, p.z, h);
}

// ── 拉普拉斯: ∇²f ──

template <class F>
    requires requires(F f, f32 x, f32 y, f32 z) { { f(x, y, z) } -> std::convertible_to<f32>; }
[[nodiscard]] auto laplacian(const F& f, f32 x, f32 y, f32 z, f64 h = kDefaultH) -> f32 {
    f64 h2 = h * h;
    auto d2x = (static_cast<f64>(f(static_cast<f32>(x + h), y, z)) - 2.0 * static_cast<f64>(f(x, y, z)) + static_cast<f64>(f(static_cast<f32>(x - h), y, z))) / h2;
    auto d2y = (static_cast<f64>(f(x, static_cast<f32>(y + h), z)) - 2.0 * static_cast<f64>(f(x, y, z)) + static_cast<f64>(f(x, static_cast<f32>(y - h), z))) / h2;
    auto d2z = (static_cast<f64>(f(x, y, static_cast<f32>(z + h))) - 2.0 * static_cast<f64>(f(x, y, z)) + static_cast<f64>(f(x, y, static_cast<f32>(z - h)))) / h2;
    return static_cast<f32>(d2x + d2y + d2z);
}

template <class F>
    requires requires(F f, f32 x, f32 y, f32 z) { { f(x, y, z) } -> std::convertible_to<f32>; }
[[nodiscard]] auto laplacian(const F& f, const Vec3& p, f64 h = kDefaultH) -> f32 {
    return laplacian(f, p.x, p.y, p.z, h);
}

} // namespace okn::math
