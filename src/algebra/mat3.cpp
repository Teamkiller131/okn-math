#include <okn/math/algebra/mat3.hpp>

#include <cmath>

namespace okn::math {

// data is column-major: data[col*3 + row]. C(i,j) = sum_k A(i,k) * B(k,j).
auto Mat3::operator*(const Mat3& rhs) const noexcept -> Mat3 {
    Mat3 out;
    for (int col = 0; col < 3; ++col) {
        for (int row = 0; row < 3; ++row) {
            f32 sum = 0.0f;
            for (int k = 0; k < 3; ++k) {
                sum += data[k * 3 + row] * rhs.data[col * 3 + k];
            }
            out.data[col * 3 + row] = sum;
        }
    }
    return out;
}

auto Mat3::operator*(const Vec3& v) const noexcept -> Vec3 {
    return {
        data[0] * v.x + data[3] * v.y + data[6] * v.z,
        data[1] * v.x + data[4] * v.y + data[7] * v.z,
        data[2] * v.x + data[5] * v.y + data[8] * v.z,
    };
}

auto Mat3::transposed() const noexcept -> Mat3 {
    Mat3 out;
    for (int row = 0; row < 3; ++row) {
        for (int col = 0; col < 3; ++col) {
            out.data[col * 3 + row] = data[row * 3 + col];
        }
    }
    return out;
}

auto Mat3::determinant() const noexcept -> f32 {
    // Using get(row,col) for clarity (column-major under the hood).
    return get(0, 0) * (get(1, 1) * get(2, 2) - get(1, 2) * get(2, 1))
         - get(0, 1) * (get(1, 0) * get(2, 2) - get(1, 2) * get(2, 0))
         + get(0, 2) * (get(1, 0) * get(2, 1) - get(1, 1) * get(2, 0));
}

auto Mat3::inverse() const noexcept -> Mat3 {
    const f32 det = determinant();
    if (det == 0.0f) { return Mat3::identity(); }
    const f32 inv_det = 1.0f / det;

    Mat3 out;
    // out = adjugate(this)^T * inv_det, written via cofactors directly.
    out.set(0, 0, (get(1, 1) * get(2, 2) - get(1, 2) * get(2, 1)) * inv_det);
    out.set(0, 1, (get(0, 2) * get(2, 1) - get(0, 1) * get(2, 2)) * inv_det);
    out.set(0, 2, (get(0, 1) * get(1, 2) - get(0, 2) * get(1, 1)) * inv_det);
    out.set(1, 0, (get(1, 2) * get(2, 0) - get(1, 0) * get(2, 2)) * inv_det);
    out.set(1, 1, (get(0, 0) * get(2, 2) - get(0, 2) * get(2, 0)) * inv_det);
    out.set(1, 2, (get(0, 2) * get(1, 0) - get(0, 0) * get(1, 2)) * inv_det);
    out.set(2, 0, (get(1, 0) * get(2, 1) - get(1, 1) * get(2, 0)) * inv_det);
    out.set(2, 1, (get(0, 1) * get(2, 0) - get(0, 0) * get(2, 1)) * inv_det);
    out.set(2, 2, (get(0, 0) * get(1, 1) - get(0, 1) * get(1, 0)) * inv_det);
    return out;
}

auto Mat3::operator==(const Mat3& rhs) const noexcept -> bool {
    for (int i = 0; i < 9; ++i) {
        if (data[i] != rhs.data[i]) { return false; }
    }
    return true;
}
auto Mat3::operator!=(const Mat3& rhs) const noexcept -> bool { return !(*this == rhs); }

auto Mat3::transform_point(const Vec2& p) const noexcept -> Vec2 {
    const Vec3 r = (*this) * Vec3{p.x, p.y, 1.0f};
    return {r.x, r.y};
}
auto Mat3::transform_vector(const Vec2& v) const noexcept -> Vec2 {
    const Vec3 r = (*this) * Vec3{v.x, v.y, 0.0f};
    return {r.x, r.y};
}

auto Mat3::translation2d(const Vec2& t) noexcept -> Mat3 {
    Mat3 m;
    m.set(0, 2, t.x);
    m.set(1, 2, t.y);
    return m;
}
auto Mat3::scaling2d(const Vec2& s) noexcept -> Mat3 {
    Mat3 m;
    m.set(0, 0, s.x);
    m.set(1, 1, s.y);
    return m;
}
auto Mat3::rotation2d(f32 a) noexcept -> Mat3 {
    const f32 c = std::cos(a), s = std::sin(a);
    return {
        c, -s, 0,
        s,  c, 0,
        0,  0, 1,
    };
}

} // namespace okn::math
