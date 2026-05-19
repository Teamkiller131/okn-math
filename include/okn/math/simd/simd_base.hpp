#pragma once

// ── SIMD 架构检测（独立于 okn-core） ──

#if defined(__AVX512F__)
    #define OKN_MATH_SIMD_AVX512 1
#endif
#if defined(__AVX2__)
    #define OKN_MATH_SIMD_AVX2 1
#endif
#if defined(__AVX__)
    #define OKN_MATH_SIMD_AVX 1
#endif
#if defined(__SSE2__)
    #define OKN_MATH_SIMD_SSE 1
#endif
#if defined(__ARM_NEON)
    #define OKN_MATH_SIMD_NEON 1
#endif

namespace okn::math {
// namespace for simd abstractions
} // namespace okn::math
