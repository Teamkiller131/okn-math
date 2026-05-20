#include <okn/math/numeric/noise.hpp>
#include <cmath>
#include <cstdint>

namespace okn::math {

namespace {
// Ken Perlin's permutation table
constexpr u8 k_perm[256] = {
    151,160,137, 91, 90, 15,131, 13,201, 95, 96, 53,194,233,  7,225,
    140, 36,103, 30, 69,142,  8, 99, 37,240, 21, 10, 23,190,  6,148,
    247,120,234, 75,  0, 26,197, 62, 94,252,219,203,117, 35, 11, 32,
     57,177, 33, 88,237,149, 56, 87,174, 20,125,136,171,168, 68,175,
     74,165, 71,134,139, 48, 27,166, 77,146,158,231, 83,111,229,122,
     60,211,133,230,220,105, 92, 41, 55, 46,245, 40,244,102,143, 54,
     65, 25, 63,161,  1,216, 80, 73,209, 76,132,187,208, 89, 18,169,
    200,196,135,130,116,188,159, 86,164,100,109,198,173,186,  3, 64,
     52,217,226,250,124,123,  5,202, 38,147,118,126,255, 82, 85,212,
    207,206, 59,227, 47, 16, 58, 17,182,189, 28, 42,223,183,170,213,
    119,248,152,  2, 44,154,163, 70,221,153,101,155,167, 43,172,  9,
    129, 22, 39,253, 19, 98,108,110, 79,113,224,232,178,185,112,104,
    218,246, 97,228,251, 34,242,193,238,210,144, 12,191,179,162,241,
     81, 51,145,235,249, 14,239,107, 49,192,214, 31,181,199,106,157,
    184, 84,204,176,115,121, 50, 45,127,  4,150,254,138,236,205, 93,
    222,114, 67, 29, 24, 72,243,141,128,195, 78, 66,215, 61,156,180,
};

auto fade(f32 t) -> f32 { return t * t * t * (t * (t * 6.0f - 15.0f) + 10.0f); }

auto lerp2d(f32 a, f32 b, f32 t) -> f32 { return a + t * (b - a); }

auto grad(i32 hash, f32 x, f32 y) -> f32 {
    switch (hash & 7) {
    case 0: return  x + y;
    case 1: return -x + y;
    case 2: return  x - y;
    case 3: return -x - y;
    case 4: return  x;
    case 5: return -x;
    case 6: return  y;
    default: return -y;
    }
}

auto grad(i32 hash, f32 x, f32 y, f32 z) -> f32 {
    switch (hash & 0xF) {
    case 0x0: return  x + y;
    case 0x1: return -x + y;
    case 0x2: return  x - y;
    case 0x3: return -x - y;
    case 0x4: return  x + z;
    case 0x5: return -x + z;
    case 0x6: return  x - z;
    case 0x7: return -x - z;
    case 0x8: return  y + z;
    case 0x9: return -y + z;
    case 0xA: return  y - z;
    case 0xB: return -y - z;
    case 0xC: return  y + x;
    case 0xD: return -y + z;
    case 0xE: return  y - x;
    default: return -y - z;
    }
}

} // namespace

auto perlin_noise(f32 x, f32 y) -> f32 {
    i32 xi = static_cast<i32>(std::floor(x)) & 255;
    i32 yi = static_cast<i32>(std::floor(y)) & 255;
    f32 xf = x - std::floor(x);
    f32 yf = y - std::floor(y);
    f32 u = fade(xf);
    f32 v = fade(yf);

    auto p = [](i32 a) -> i32 { return k_perm[a & 255]; };
    i32 aa = p(p(xi) + yi);
    i32 ab = p(p(xi) + yi + 1);
    i32 ba = p(p(xi + 1) + yi);
    i32 bb = p(p(xi + 1) + yi + 1);

    f32 x1 = lerp2d(grad(aa, xf, yf), grad(ba, xf - 1.0f, yf), u);
    f32 x2 = lerp2d(grad(ab, xf, yf - 1.0f), grad(bb, xf - 1.0f, yf - 1.0f), u);
    return lerp2d(x1, x2, v);
}

auto perlin_noise(f32 x, f32 y, f32 z) -> f32 {
    i32 xi = static_cast<i32>(std::floor(x)) & 255;
    i32 yi = static_cast<i32>(std::floor(y)) & 255;
    i32 zi = static_cast<i32>(std::floor(z)) & 255;
    f32 xf = x - std::floor(x);
    f32 yf = y - std::floor(y);
    f32 zf = z - std::floor(z);
    f32 u = fade(xf);
    f32 v = fade(yf);
    f32 w = fade(zf);

    auto p = [](i32 a) -> i32 { return k_perm[a & 255]; };
    i32 aaa = p(p(p(xi) + yi) + zi);
    i32 aab = p(p(p(xi) + yi) + zi + 1);
    i32 aba = p(p(p(xi) + yi + 1) + zi);
    i32 abb = p(p(p(xi) + yi + 1) + zi + 1);
    i32 baa = p(p(p(xi + 1) + yi) + zi);
    i32 bab = p(p(p(xi + 1) + yi) + zi + 1);
    i32 bba = p(p(p(xi + 1) + yi + 1) + zi);
    i32 bbb = p(p(p(xi + 1) + yi + 1) + zi + 1);

    f32 y1 = lerp2d(lerp2d(grad(aaa, xf, yf, zf), grad(baa, xf - 1.0f, yf, zf), u),
                    lerp2d(grad(aba, xf, yf - 1.0f, zf), grad(bba, xf - 1.0f, yf - 1.0f, zf), u), v);
    f32 y2 = lerp2d(lerp2d(grad(aab, xf, yf, zf - 1.0f), grad(bab, xf - 1.0f, yf, zf - 1.0f), u),
                    lerp2d(grad(abb, xf, yf - 1.0f, zf - 1.0f), grad(bbb, xf - 1.0f, yf - 1.0f, zf - 1.0f), u), v);
    return lerp2d(y1, y2, w);
}

auto value_noise(i32 x, i32 y) -> f32 {
    i32 n = x + y * 57;
    n = (n << 13) ^ n;
    return (1.0f - static_cast<f32>((n * (n * n * 15731 + 789221) + 1376312589) & 0x7fffffff) / 1073741824.0f);
}

} // namespace okn::math
