#include <okn/math/simd/simd_vec4.hpp>
#include <cmath>

namespace okn::math {

#if defined(OKN_MATH_SIMD_SSE)

SimdVec4::SimdVec4() noexcept : data(_mm_setzero_ps()) {}

SimdVec4::SimdVec4(f32 x, f32 y, f32 z, f32 w) noexcept : data(_mm_set_ps(w, z, y, x)) {}

SimdVec4::SimdVec4(const Vec4& v) noexcept : SimdVec4(v.x, v.y, v.z, v.w) {}

auto SimdVec4::operator+(const SimdVec4& rhs) const noexcept -> SimdVec4 {
    SimdVec4 r;
    r.data = _mm_add_ps(data, rhs.data);
    return r;
}

auto SimdVec4::operator-(const SimdVec4& rhs) const noexcept -> SimdVec4 {
    SimdVec4 r;
    r.data = _mm_sub_ps(data, rhs.data);
    return r;
}

auto SimdVec4::operator*(const SimdVec4& rhs) const noexcept -> SimdVec4 {
    SimdVec4 r;
    r.data = _mm_mul_ps(data, rhs.data);
    return r;
}

auto SimdVec4::operator*(f32 scalar) const noexcept -> SimdVec4 {
    SimdVec4 r;
    r.data = _mm_mul_ps(data, _mm_set1_ps(scalar));
    return r;
}

auto SimdVec4::operator/(f32 scalar) const noexcept -> SimdVec4 {
    SimdVec4 r;
    r.data = _mm_div_ps(data, _mm_set1_ps(scalar));
    return r;
}

auto SimdVec4::operator+=(const SimdVec4& rhs) noexcept -> SimdVec4& {
    data = _mm_add_ps(data, rhs.data);
    return *this;
}

auto SimdVec4::operator*=(f32 scalar) noexcept -> SimdVec4& {
    data = _mm_mul_ps(data, _mm_set1_ps(scalar));
    return *this;
}

auto SimdVec4::dot(const SimdVec4& rhs) const noexcept -> f32 {
    __m128 mul = _mm_mul_ps(data, rhs.data);
    __m128 shuf = _mm_shuffle_ps(mul, mul, _MM_SHUFFLE(2, 3, 0, 1));
    __m128 sums = _mm_add_ps(mul, shuf);
    shuf = _mm_movehl_ps(shuf, sums);
    sums = _mm_add_ss(sums, shuf);
    return _mm_cvtss_f32(sums);
}

auto SimdVec4::length_squared() const noexcept -> f32 {
    return dot(*this);
}

auto SimdVec4::length() const noexcept -> f32 {
    return std::sqrt(length_squared());
}

auto SimdVec4::normalize() const noexcept -> SimdVec4 {
    f32 len = length();
    return (len > 0.0f) ? (*this / len) : zero();
}

auto SimdVec4::to_vec4() const noexcept -> Vec4 {
    alignas(16) f32 buf[4];
    _mm_store_ps(buf, data);
    return Vec4{buf[0], buf[1], buf[2], buf[3]};
}

auto SimdVec4::zero() noexcept -> SimdVec4 {
    SimdVec4 v;
    v.data = _mm_setzero_ps();
    return v;
}

#else  // Scalar fallback

SimdVec4::SimdVec4() noexcept : x(0), y(0), z(0), w(0) {}
SimdVec4::SimdVec4(f32 x, f32 y, f32 z, f32 w) noexcept : x(x), y(y), z(z), w(w) {}
SimdVec4::SimdVec4(const Vec4& v) noexcept : x(v.x), y(v.y), z(v.z), w(v.w) {}

auto SimdVec4::operator+(const SimdVec4& rhs) const noexcept -> SimdVec4 {
    return SimdVec4{x + rhs.x, y + rhs.y, z + rhs.z, w + rhs.w};
}
auto SimdVec4::operator-(const SimdVec4& rhs) const noexcept -> SimdVec4 {
    return SimdVec4{x - rhs.x, y - rhs.y, z - rhs.z, w - rhs.w};
}
auto SimdVec4::operator*(const SimdVec4& rhs) const noexcept -> SimdVec4 {
    return SimdVec4{x * rhs.x, y * rhs.y, z * rhs.z, w * rhs.w};
}
auto SimdVec4::operator*(f32 scalar) const noexcept -> SimdVec4 {
    return SimdVec4{x * scalar, y * scalar, z * scalar, w * scalar};
}
auto SimdVec4::operator/(f32 scalar) const noexcept -> SimdVec4 {
    return SimdVec4{x / scalar, y / scalar, z / scalar, w / scalar};
}
auto SimdVec4::operator+=(const SimdVec4& rhs) noexcept -> SimdVec4& {
    x += rhs.x; y += rhs.y; z += rhs.z; w += rhs.w;
    return *this;
}
auto SimdVec4::operator*=(f32 scalar) noexcept -> SimdVec4& {
    x *= scalar; y *= scalar; z *= scalar; w *= scalar;
    return *this;
}
auto SimdVec4::dot(const SimdVec4& rhs) const noexcept -> f32 {
    return x * rhs.x + y * rhs.y + z * rhs.z + w * rhs.w;
}
auto SimdVec4::length_squared() const noexcept -> f32 { return dot(*this); }
auto SimdVec4::length() const noexcept -> f32 { return std::sqrt(length_squared()); }
auto SimdVec4::normalize() const noexcept -> SimdVec4 {
    f32 len = length();
    return (len > 0.0f) ? (*this / len) : zero();
}
auto SimdVec4::to_vec4() const noexcept -> Vec4 { return Vec4{x, y, z, w}; }
auto SimdVec4::zero() noexcept -> SimdVec4 { return SimdVec4{}; }

#endif

auto operator*(f32 scalar, const SimdVec4& v) noexcept -> SimdVec4 {
    return v * scalar;
}

} // namespace okn::math
