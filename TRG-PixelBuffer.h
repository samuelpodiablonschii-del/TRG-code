#ifndef TRG_PIXEL_BUFFER_H
#define TRG_PIXEL_BUFFER_H

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <cmath>
#include <cctype>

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

inline bool fill_circle(std::uint32_t* pixels, int width, int height,
                        int centerX, int centerY, int radius,
                        std::uint32_t argb) noexcept {
    if (!pixels || width <= 0 || height <= 0 || radius < 0 ||
        radius > 2048 || centerX < 0 || centerY < 0 ||
        centerX >= width || centerY >= height) return false;
    const long long rr = static_cast<long long>(radius) * radius;
    const int top = std::max(0, centerY - radius);
    const int bottom = std::min(height - 1, centerY + radius);
    for (int y = top; y <= bottom; ++y) {
        const long long dy = static_cast<long long>(y) - centerY;
        const int span = static_cast<int>(std::sqrt(static_cast<double>(rr - dy * dy)));
        const int left = std::max(0, centerX - span);
        const int right = std::min(width - 1, centerX + span);
        fill(pixels + static_cast<std::size_t>(y) * width + left,
             static_cast<std::size_t>(right - left + 1), argb);
    }
    return true;
}

// Compact 5x7 ASCII font for digits and uppercase Latin letters.
// Each row stores five pixels in the low bits, left to right.
inline bool draw_text(std::uint32_t* pixels, int width, int height,
                      int x, int y, int scale, std::uint32_t argb,
                      const char* text) noexcept {
    if (!pixels || !text || width <= 0 || height <= 0 || scale < 1 || scale > 32) return false;
    static constexpr std::uint8_t glyphs[36][7] = {
      {14,17,19,21,25,17,14},{4,12,4,4,4,4,14},{14,17,1,2,4,8,31},
      {30,1,1,14,1,1,30},{2,6,10,18,31,2,2},{31,16,16,30,1,1,30},
      {14,16,16,30,17,17,14},{31,1,2,4,8,8,8},{14,17,17,14,17,17,14},
      {14,17,17,15,1,1,14},
      {14,17,17,31,17,17,17},{30,17,17,30,17,17,30},
      {14,17,16,16,16,17,14},{30,17,17,17,17,17,30},
      {31,16,16,30,16,16,31},{31,16,16,30,16,16,16},
      {14,17,16,23,17,17,15},{17,17,17,31,17,17,17},
      {14,4,4,4,4,4,14},{7,2,2,2,18,18,12},
      {17,18,20,24,20,18,17},{16,16,16,16,16,16,31},
      {17,27,21,21,17,17,17},{17,25,21,19,17,17,17},
      {14,17,17,17,17,17,14},{30,17,17,30,16,16,16},
      {14,17,17,17,21,18,13},{30,17,17,30,20,18,17},
      {15,16,16,14,1,1,30},{31,4,4,4,4,4,4},
      {17,17,17,17,17,17,14},{17,17,17,17,17,10,4},
      {17,17,17,21,21,21,10},{17,17,10,4,10,17,17},
      {17,17,10,4,4,4,4},{31,1,2,4,8,16,31}
    };
    for (const unsigned char* p = reinterpret_cast<const unsigned char*>(text); *p; ++p) {
        const unsigned char ch = static_cast<unsigned char>(std::toupper(*p));
        if (ch == ' ') { x += 4 * scale; continue; }
        if (ch >= '0' && ch <= '9' || ch >= 'A' && ch <= 'Z') {
            const int index = ch <= '9' ? ch - '0' : 10 + ch - 'A';
            for (int row = 0; row < 7; ++row) for (int col = 0; col < 5; ++col) {
                if ((glyphs[index][row] & (1u << (4 - col))) == 0) continue;
                const int px = x + col * scale, py = y + row * scale;
                const int left = std::max(0, px), top = std::max(0, py);
                const int right = std::min(width, px + scale), bottom = std::min(height, py + scale);
                if (left < right && top < bottom)
                    for (int yy = top; yy < bottom; ++yy)
                        fill(pixels + static_cast<std::size_t>(yy) * width + left,
                             static_cast<std::size_t>(right - left), argb);
            }
        } else if (ch == '.') {
            const int py = y + 6 * scale, px = x + 2 * scale;
            if (px >= 0 && px < width && py >= 0 && py < height)
                fill(pixels + static_cast<std::size_t>(py) * width + px, 1, argb);
        }
        x += 6 * scale;
        if (x >= width) break;
    }
    return true;
}

} // namespace trg::pixel_buffer

#endif // TRG_PIXEL_BUFFER_H
