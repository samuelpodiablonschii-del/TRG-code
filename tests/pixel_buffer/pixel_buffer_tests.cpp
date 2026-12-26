#include "TRG-PixelBuffer.h"

#include <cassert>
#include <cstdint>
#include <vector>

int main() {
    using trg::pixel_buffer::copy_rect;
    using trg::pixel_buffer::fill;
    using trg::pixel_buffer::fill_rect;
    using trg::pixel_buffer::fill_circle;
    using trg::pixel_buffer::draw_text;

    std::vector<std::uint32_t> pixels(37, 0);
    fill(pixels.data(), pixels.size(), 0xFF123456u);
    for (std::uint32_t value : pixels) assert(value == 0xFF123456u);

    std::vector<std::uint32_t> canvas(8 * 6, 0);
    assert(fill_rect(canvas.data(), 8, 6, 2, 1, 3, 2, 0xFFAABBCCu));
    for (int y = 0; y < 6; ++y) {
        for (int x = 0; x < 8; ++x) {
            const bool inside = x >= 2 && x < 5 && y >= 1 && y < 3;
            assert(canvas[static_cast<std::size_t>(y * 8 + x)] ==
                   (inside ? 0xFFAABBCCu : 0u));
        }
    }

    std::vector<std::uint32_t> source(5 * 4);
    for (std::size_t i = 0; i < source.size(); ++i)
        source[i] = static_cast<std::uint32_t>(i + 1);
    std::vector<std::uint32_t> destination(7 * 5, 0);
    assert(copy_rect(destination.data(), 7, 5, source.data(), 5, 4,
                     1, 1, 3, 2, 2, 2));
    assert(destination[2 * 7 + 2] == source[1 * 5 + 1]);
    assert(destination[2 * 7 + 4] == source[1 * 5 + 3]);
    assert(destination[3 * 7 + 2] == source[2 * 5 + 1]);
    assert(destination[3 * 7 + 4] == source[2 * 5 + 3]);

    // Same-buffer vertical overlap must behave like memmove.
    std::vector<std::uint32_t> overlap = {1,2,3,4,5,6,7,8,9,10,11,12};
    assert(copy_rect(overlap.data(), 4, 3, overlap.data(), 4, 3,
                     0, 0, 4, 2, 0, 1));
    const std::vector<std::uint32_t> expected = {1,2,3,4,1,2,3,4,5,6,7,8};
    assert(overlap == expected);

    // Same-row horizontal overlap must also behave like memmove.
    std::vector<std::uint32_t> horizontal = {1,2,3,4,5,6};
    assert(copy_rect(horizontal.data(), 6, 1, horizontal.data(), 6, 1,
                     0, 0, 5, 1, 1, 0));
    const std::vector<std::uint32_t> horizontalExpected = {1,1,2,3,4,5};
    assert(horizontal == horizontalExpected);

    assert(!fill_rect(canvas.data(), 8, 6, 7, 5, 2, 2, 0xFFFFFFFFu));
    assert(!copy_rect(destination.data(), 7, 5, source.data(), 5, 4,
                      4, 3, 2, 2, 0, 0));
    return 0;
}
