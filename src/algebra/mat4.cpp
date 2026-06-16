#include <okn/math/algebra/mat4.hpp>

#include <cmath>

namespace okn::math {

// data is column-major: data[col*4 + row]. C(i,j) = sum_k A(i,k) * B(k,j).
auto Mat4::operator*(const Mat4& rhs) const noexcept -> Mat4 {
    Mat4 out;
    for (int col = 0; col < 4; ++col) {
        for (int row = 0; row < 4; ++row) {
            f32 sum = 0.0f;
            for (int k = 0; k < 4; ++k) {
                sum += data[k * 4 + row] * rhs.data[col * 4 + k];
            }
            out.data[col * 4 + row] = sum;
        }
    }
    return out;
}

auto Mat4::operator*(const Vec4& v) const noexcept -> Vec4 {
    return {
        data[0] * v.x + data[4] * v.y + data[8]  * v.z + data[12] * v.w,
        data[1] * v.x + data[5] * v.y + data[9]  * v.z + data[13] * v.w,
        data[2] * v.x + data[6] * v.y + data[10] * v.z + data[14] * v.w,
        data[3] * v.x + data[7] * v.y + data[11] * v.z + data[15] * v.w,
    };
}

auto Mat4::transform_point(const Vec3& p) const noexcept -> Vec3 {
    const Vec4 r = (*this) * Vec4{p.x, p.y, p.z, 1.0f};
    if (r.w != 0.0f && r.w != 1.0f) {
        const f32 inv = 1.0f / r.w;
        return {r.x * inv, r.y * inv, r.z * inv};
    }
    return {r.x, r.y, r.z};
}

auto Mat4::transform_vector(const Vec3& v) const noexcept -> Vec3 {
    const Vec4 r = (*this) * Vec4{v.x, v.y, v.z, 0.0f};
    return {r.x, r.y, r.z};
}

auto Mat4::transposed() const noexcept -> Mat4 {
    Mat4 out;
    for (int row = 0; row < 4; ++row) {
        for (int col = 0; col < 4; ++col) {
            out.data[col * 4 + row] = data[row * 4 + col];
        }
    }
    return out;
}

auto Mat4::determinant() const noexcept -> f32 {
    const f32* m = data;
    const f32 a0 = m[0] * m[5] - m[1] * m[4];
    const f32 a1 = m[0] * m[6] - m[2] * m[4];
    const f32 a2 = m[0] * m[7] - m[3] * m[4];
    const f32 a3 = m[1] * m[6] - m[2] * m[5];
    const f32 a4 = m[1] * m[7] - m[3] * m[5];
    const f32 a5 = m[2] * m[7] - m[3] * m[6];
    const f32 b0 = m[8]  * m[13] - m[9]  * m[12];
    const f32 b1 = m[8]  * m[14] - m[10] * m[12];
    const f32 b2 = m[8]  * m[15] - m[11] * m[12];
    const f32 b3 = m[9]  * m[14] - m[10] * m[13];
    const f32 b4 = m[9]  * m[15] - m[11] * m[13];
    const f32 b5 = m[10] * m[15] - m[11] * m[14];
    return a0 * b5 - a1 * b4 + a2 * b3 + a3 * b2 - a4 * b1 + a5 * b0;
}

// Cofactor-based 4x4 inverse (column-major in == column-major out). Returns
// identity for a singular matrix rather than producing NaNs.
auto Mat4::inverse() const noexcept -> Mat4 {
    const f32* m = data;
    f32 inv[16];

    inv[0]  =  m[5]*m[10]*m[15] - m[5]*m[11]*m[14] - m[9]*m[6]*m[15]
             + m[9]*m[7]*m[14] + m[13]*m[6]*m[11] - m[13]*m[7]*m[10];
    inv[4]  = -m[4]*m[10]*m[15] + m[4]*m[11]*m[14] + m[8]*m[6]*m[15]
             - m[8]*m[7]*m[14] - m[12]*m[6]*m[11] + m[12]*m[7]*m[10];
    inv[8]  =  m[4]*m[9]*m[15] - m[4]*m[11]*m[13] - m[8]*m[5]*m[15]
             + m[8]*m[7]*m[13] + m[12]*m[5]*m[11] - m[12]*m[7]*m[9];
    inv[12] = -m[4]*m[9]*m[14] + m[4]*m[10]*m[13] + m[8]*m[5]*m[14]
             - m[8]*m[6]*m[13] - m[12]*m[5]*m[10] + m[12]*m[6]*m[9];
    inv[1]  = -m[1]*m[10]*m[15] + m[1]*m[11]*m[14] + m[9]*m[2]*m[15]
             - m[9]*m[3]*m[14] - m[13]*m[2]*m[11] + m[13]*m[3]*m[10];
    inv[5]  =  m[0]*m[10]*m[15] - m[0]*m[11]*m[14] - m[8]*m[2]*m[15]
             + m[8]*m[3]*m[14] + m[12]*m[2]*m[11] - m[12]*m[3]*m[10];
    inv[9]  = -m[0]*m[9]*m[15] + m[0]*m[11]*m[13] + m[8]*m[1]*m[15]
             - m[8]*m[3]*m[13] - m[12]*m[1]*m[11] + m[12]*m[3]*m[9];
    inv[13] =  m[0]*m[9]*m[14] - m[0]*m[10]*m[13] - m[8]*m[1]*m[14]
             + m[8]*m[2]*m[13] + m[12]*m[1]*m[10] - m[12]*m[2]*m[9];
    inv[2]  =  m[1]*m[6]*m[15] - m[1]*m[7]*m[14] - m[5]*m[2]*m[15]
             + m[5]*m[3]*m[14] + m[13]*m[2]*m[7] - m[13]*m[3]*m[6];
    inv[6]  = -m[0]*m[6]*m[15] + m[0]*m[7]*m[14] + m[4]*m[2]*m[15]
             - m[4]*m[3]*m[14] - m[12]*m[2]*m[7] + m[12]*m[3]*m[6];
    inv[10] =  m[0]*m[5]*m[15] - m[0]*m[7]*m[13] - m[4]*m[1]*m[15]
             + m[4]*m[3]*m[13] + m[12]*m[1]*m[7] - m[12]*m[3]*m[5];
    inv[14] = -m[0]*m[5]*m[14] + m[0]*m[6]*m[13] + m[4]*m[1]*m[14]
             - m[4]*m[2]*m[13] - m[12]*m[1]*m[6] + m[12]*m[2]*m[5];
    inv[3]  = -m[1]*m[6]*m[11] + m[1]*m[7]*m[10] + m[5]*m[2]*m[11]
             - m[5]*m[3]*m[10] - m[9]*m[2]*m[7] + m[9]*m[3]*m[6];
    inv[7]  =  m[0]*m[6]*m[11] - m[0]*m[7]*m[10] - m[4]*m[2]*m[11]
             + m[4]*m[3]*m[10] + m[8]*m[2]*m[7] - m[8]*m[3]*m[6];
    inv[11] = -m[0]*m[5]*m[11] + m[0]*m[7]*m[9] + m[4]*m[1]*m[11]
             - m[4]*m[3]*m[9] - m[8]*m[1]*m[7] + m[8]*m[3]*m[5];
    inv[15] =  m[0]*m[5]*m[10] - m[0]*m[6]*m[9] - m[4]*m[1]*m[10]
             + m[4]*m[2]*m[9] + m[8]*m[1]*m[6] - m[8]*m[2]*m[5];

    f32 det = m[0]*inv[0] + m[1]*inv[4] + m[2]*inv[8] + m[3]*inv[12];
    if (det == 0.0f) { return Mat4::identity(); }
    const f32 inv_det = 1.0f / det;

    Mat4 out;
    for (int i = 0; i < 16; ++i) { out.data[i] = inv[i] * inv_det; }
    return out;
}

auto Mat4::upper_left3() const noexcept -> Mat3 {
    return {
        get(0, 0), get(0, 1), get(0, 2),
        get(1, 0), get(1, 1), get(1, 2),
        get(2, 0), get(2, 1), get(2, 2),
    };
}

auto Mat4::operator==(const Mat4& rhs) const noexcept -> bool {
    for (int i = 0; i < 16; ++i) {
        if (data[i] != rhs.data[i]) { return false; }
    }
    return true;
}
auto Mat4::operator!=(const Mat4& rhs) const noexcept -> bool { return !(*this == rhs); }

auto Mat4::translation(const Vec3& t) noexcept -> Mat4 {
    Mat4 m;
    m.set(0, 3, t.x);
    m.set(1, 3, t.y);
    m.set(2, 3, t.z);
    return m;
}

auto Mat4::scaling(const Vec3& s) noexcept -> Mat4 {
    Mat4 m;
    m.set(0, 0, s.x);
    m.set(1, 1, s.y);
    m.set(2, 2, s.z);
    return m;
}

auto Mat4::rotation_x(f32 a) noexcept -> Mat4 {
    const f32 c = std::cos(a), s = std::sin(a);
    return {
        1, 0,  0, 0,
        0, c, -s, 0,
        0, s,  c, 0,
        0, 0,  0, 1,
    };
}
auto Mat4::rotation_y(f32 a) noexcept -> Mat4 {
    const f32 c = std::cos(a), s = std::sin(a);
    return {
         c, 0, s, 0,
         0, 1, 0, 0,
        -s, 0, c, 0,
         0, 0, 0, 1,
    };
}
auto Mat4::rotation_z(f32 a) noexcept -> Mat4 {
    const f32 c = std::cos(a), s = std::sin(a);
    return {
        c, -s, 0, 0,
        s,  c, 0, 0,
        0,  0, 1, 0,
        0,  0, 0, 1,
    };
}

auto Mat4::ortho(f32 l, f32 r, f32 b, f32 t, f32 n, f32 f) noexcept -> Mat4 {
    const f32 rl = r - l, tb = t - b, fn = f - n;
    return {
        2.0f / rl, 0.0f,      0.0f,       -(r + l) / rl,
        0.0f,      2.0f / tb, 0.0f,       -(t + b) / tb,
        0.0f,      0.0f,      -2.0f / fn, -(f + n) / fn,
        0.0f,      0.0f,      0.0f,       1.0f,
    };
}

auto Mat4::perspective(f32 fovy, f32 aspect, f32 n, f32 f) noexcept -> Mat4 {
    const f32 tan_half = std::tan(fovy * 0.5f);
    const f32 yy = 1.0f / tan_half;
    const f32 xx = yy / aspect;
    const f32 zz = (f + n) / (n - f);
    const f32 zw = (2.0f * f * n) / (n - f);
    return {
        xx,   0.0f, 0.0f,  0.0f,
        0.0f, yy,   0.0f,  0.0f,
        0.0f, 0.0f, zz,    zw,
        0.0f, 0.0f, -1.0f, 0.0f,
    };
}

auto Mat4::look_at(const Vec3& eye, const Vec3& center, const Vec3& up) noexcept -> Mat4 {
    const Vec3 fwd = (center - eye).normalized();           // -z points forward
    const Vec3 side = Vec3::cross(fwd, up).normalized();
    const Vec3 u = Vec3::cross(side, fwd);
    return {
         side.x,  side.y,  side.z, -Vec3::dot(side, eye),
         u.x,     u.y,     u.z,    -Vec3::dot(u, eye),
        -fwd.x,  -fwd.y,  -fwd.z,   Vec3::dot(fwd, eye),
         0.0f,    0.0f,    0.0f,    1.0f,
    };
}

} // namespace okn::math
