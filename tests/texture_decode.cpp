// Build with a C++20 host compiler. Optionally compare to the unmodified
// decoder using -DREFERENCE_HEADER='"/path/to/original/rt64_3ds_texdecode.h"'.
#include <algorithm>
#include <cstdio>
#include <vector>
#include "../renderer/src/renderer/rt64_3ds_texdecode.h"
#ifdef REFERENCE_HEADER
#undef RT64_3DS_TEXDECODE_H
#define tex_rb original_rb
#define tex_rh original_rh
#define tex_rw original_rw
#define decode_texels original_decode
#define texel_span original_span
#define rgba5551_to_rgba8 original_rgba
#define decode_rgba8 original_decode_rgba
#include REFERENCE_HEADER
#undef decode_texels
#else
#define original_decode decode_texels
#endif

int main() {
    using namespace rt64_3ds;
    uint32_t seed = 12345;
    auto random = [&]() { return seed = 1664525u * seed + 1013904223u; };
    std::vector<uint8_t> ram(kRdramBytes);
    for (auto& b : ram) b = random() >> 24;
    uint16_t palette[256];
    for (auto& c : palette) c = random() >> 16;
    unsigned hits = 0;
    for (unsigned i = 0; i < 10000; ++i) {
        TexDesc d{};
        d.fmt = i % 5;
        d.siz = (i / 5) % 4;
        d.width = 1 + (random() >> 16) % 66;
        d.height = 1 + (random() >> 16) % 37;
        d.pitch = 8 * (1 + (random() >> 16) % 33);
        d.addr = i % 7 ? random() & ~3u : kRdramBytes - 8;
        d.block = (i / 20) & 1;
        d.dxt = random() >> 20;
        d.load_word = random() >> 16;
        d.wrap_rows = i % 3 ? 0 : 1 + (random() >> 16) % d.height;
        d.nibble = (i / 40) & 1;
        d.palette = random() >> 24;
        d.tlut_mode = 2 + ((i / 80) & 1);
        const uint16_t* pal = i % 11 ? palette : nullptr;
        const bool la8 = d.fmt == 3 || d.fmt == 4 || (d.fmt == 2 && d.tlut_mode == 3);
        const unsigned stride = d.width + 3;
        std::vector<uint16_t> ref(stride * d.height, 0xBEEF), out = ref;
        std::vector<uint32_t> rgba(stride * d.height);
        original_decode(ram.data(), d, pal, [&](auto x, auto y, bool have, uint16_t p, auto r, auto g, auto b, auto a) {
            ref[y * stride + x] = have ? p : (r << 8) | a;
            rgba[y * stride + x] = have ? rgba5551_to_rgba8(p) : (r << 24) | (g << 16) | (b << 8) | a;
        });
        std::vector<uint32_t> full(rgba.size());
        decode_texels(ram.data(), d, pal, [&](auto x, auto y, bool have, uint16_t p, auto r, auto g, auto b, auto a) {
            full[y * stride + x] = have ? rgba5551_to_rgba8(p) : (r << 24) | (g << 16) | (b << 8) | a;
        });
        const bool direct = decode_stage16(ram.data(), d, pal, out.data(), stride, la8);
        hits += direct;
        const bool expected_direct = (d.fmt == 0 && d.siz == 2) ||
            (d.fmt == 2 && pal && d.siz <= 1) ||
            (d.fmt == 3 && (d.siz == 1 || d.siz == 2)) ||
            (d.fmt == 4 && d.siz == 1);
        if (direct != expected_direct || full != rgba || (direct && out != ref)) {
            std::fprintf(stderr, "Mismatch at descriptor %u\n", i);
            return 1;
        }
    }
    std::printf("PASS: 10000 descriptors, %u direct decodes\n", hits);
    return 0;
}
