#pragma once
#include <cstddef>
#include <cstdint>

namespace rt64_3ds {

// Sample min(count, 8) positions, including both endpoints. For a short
// span every position is sampled. Otherwise the divisor is always seven.
inline uint32_t texture_sample(uint32_t i, uint32_t count) {
    return count <= 8 ? i : i * (count - 1) / 7;
}

// PICA textures, including mip levels, are padded to whole 8x8 tiles.
// Flip the rows and interleave x/y bits (Morton order). Within a tile
// the horizontal offsets are fixed, independent of the destination row.
template<class T>
void swizzle_texture(T* __restrict dst, const T* __restrict src, int w, int h) {
    for (int y = 0; y < h; ++y) {
        const T* row = src + size_t(h - 1 - y) * w;
        const int my = ((y & 1) << 1) | ((y & 2) << 2) | ((y & 4) << 3);
        T* tile_row = dst + size_t(y & ~7) * w + my;
        for (int x = 0; x < w; x += 8) {
            T* out = tile_row + x * 8;
            out[0] = row[x];      out[1] = row[x + 1];
            out[4] = row[x + 2];  out[5] = row[x + 3];
            out[16] = row[x + 4]; out[17] = row[x + 5];
            out[20] = row[x + 6]; out[21] = row[x + 7];
        }
    }
}

} // namespace rt64_3ds
