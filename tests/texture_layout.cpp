// Host check: c++ -O2 -std=c++20 tests/texture_layout.cpp -o /tmp/texture_layout
#include "../renderer/src/renderer/rt64_3ds_texture_layout.h"
#include <algorithm>
#include <cstdio>
#include <vector>

template<class T>
bool check_tiles(int w, int h) {
    std::vector<T> src(w * h), expected(w * h), actual(w * h);
    uint32_t seed = 0xC0FFEE;
    for (auto& pixel : src) {
        seed = seed * 1664525u + 1013904223u;
        pixel = T(seed >> 8 ^ seed);
    }
    for (int y = 0; y < h; ++y) {
        for (int x = 0; x < w; ++x) {
            int index = ((y / 8) * (w / 8) + x / 8) * 64;
            for (int bit = 0; bit < 3; ++bit) {
                index |= ((x >> bit) & 1) << (2 * bit);
                index |= ((y >> bit) & 1) << (2 * bit + 1);
            }
            expected[index] = src[(h - 1 - y) * w + x];
        }
    }
    rt64_3ds::swizzle_texture(actual.data(), src.data(), w, h);
    return actual == expected;
}

int main() {
    for (uint32_t count = 1; count <= 65535; ++count) {
        const uint32_t samples = std::min(count, 8u);
        for (uint32_t i = 0; i < samples; ++i) {
            const auto reference = samples > 1 ? i * (count - 1) / (samples - 1) : 0;
            if (rt64_3ds::texture_sample(i, count) != reference) {
                std::fprintf(stderr, "Sample mismatch at %u of %u\n", i, count);
                return 1;
            }
        }
    }
    for (int w = 8; w <= 1024; w *= 2) {
        for (int h = 8; h <= 1024; h *= 2) {
            if (!check_tiles<uint16_t>(w,h) || !check_tiles<uint32_t>(w,h)) {
                std::fprintf(stderr, "Texture mismatch at %dx%d\n", w, h);
                return 1;
            }
        }
    }
    std::puts("PASS: all 16-bit spans and 128 texture layouts");
}
