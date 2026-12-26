#ifndef TRG_PIXEL_BUFFER_H
#define TRG_PIXEL_BUFFER_H

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstring>

#if defined(__AVX2__)
#include <immintrin.h>
#elif defined(__SSE2__) || defined(_M_X64) || (defined(_M_IX86_FP) && _M_IX86_FP >= 2)
#include <emmintrin.h>
#elif defined(__ARM_NEON) || defined(__ARM_NEON__) || defined(_M_ARM64)
#include <arm_neon.h>
#endif

// Low-level, bounds-independent pixel kernels. The interpreter validates all
// script coordinates before calling these routines. Buffers use packed ARGB32.
namespace trg::pixel_buffer {

inline void fill(std::uint32_t* destination, std::size_t count,
                 std::uint32_t argb) noexcept {
    if (destination == nullptr || count == 0) return;
    std::size_t index = 0;

#if defined(__AVX2__)
    const __m256i packed = _mm256_set1_epi32(static_cast<int>(argb));
    for (; index + 8 <= count; index += 8)
        _mm256_storeu_si256(reinterpret_cast<__m256i*>(destination + index), packed);
#elif defined(__SSE2__) || defined(_M_X64) || (defined(_M_IX86_FP) && _M_IX86_FP >= 2)
    const __m128i packed = _mm_set1_epi32(static_cast<int>(argb));
    for (; index + 4 <= count; index += 4)
        _mm_storeu_si128(reinterpret_cast<__m128i*>(destination + index), packed);
#elif defined(__ARM_NEON) || defined(__ARM_NEON__) || defined(_M_ARM64)
    const uint32x4_t packed = vdupq_n_u32(argb);
    for (; index + 4 <= count; index += 4)
        vst1q_u32(destination + index, packed);
#endif

    // Handles tails and CPUs without a supported vector instruction set.
    for (; index < count; ++index) destination[index] = argb;
}

inline bool valid_rect(int bufferWidth, int bufferHeight,
                       int x, int y, int width, int height) noexcept {
    return bufferWidth > 0 && bufferHeight > 0 &&
           x >= 0 && y >= 0 && width > 0 && height > 0 &&
           x <= bufferWidth - width && y <= bufferHeight - height;
}

inline bool fill_rect(std::uint32_t* pixels, int bufferWidth, int bufferHeight,
                      int x, int y, int width, int height,
                      std::uint32_t argb) noexcept {
    if (pixels == nullptr ||
        !valid_rect(bufferWidth, bufferHeight, x, y, width, height)) return false;

    for (int row = 0; row < height; ++row) {
        std::uint32_t* destination = pixels +
            static_cast<std::size_t>(y + row) * static_cast<std::size_t>(bufferWidth) +
            static_cast<std::size_t>(x);
        fill(destination, static_cast<std::size_t>(width), argb);
    }
    return true;
}

inline bool copy_rect(std::uint32_t* destination, int destinationWidth,
                      int destinationHeight, const std::uint32_t* source,
                      int sourceWidth, int sourceHeight, int sourceX, int sourceY,
                      int width, int height, int destinationX, int destinationY) noexcept {
    if (destination == nullptr || source == nullptr ||
        !valid_rect(sourceWidth, sourceHeight, sourceX, sourceY, width, height) ||
        !valid_rect(destinationWidth, destinationHeight,
                    destinationX, destinationY, width, height)) return false;

    const bool sameBuffer = destination == source && destinationWidth == sourceWidth;
    const bool copyBottomUp = sameBuffer && destinationY > sourceY &&
                              destinationY < sourceY + height;

    for (int step = 0; step < height; ++step) {
        const int row = copyBottomUp ? height - 1 - step : step;
        std::uint32_t* out = destination +
            static_cast<std::size_t>(destinationY + row) *
                static_cast<std::size_t>(destinationWidth) +
            static_cast<std::size_t>(destinationX);
        const std::uint32_t* in = source +
            static_cast<std::size_t>(sourceY + row) *
                static_cast<std::size_t>(sourceWidth) +
            static_cast<std::size_t>(sourceX);
        std::memmove(out, in, static_cast<std::size_t>(width) * sizeof(std::uint32_t));
    }
    return true;
}

} // namespace trg::pixel_buffer

#endif // TRG_PIXEL_BUFFER_H
