//@ group: fn_1_274680
//@ reference: fn_1_274680
// 276 B, 2 copies. Erase one 8-byte element at a position: shifts the tail
// left by one element (the loop runs count-1 times, mwcc unrolls it 8x),
// decrements the count and returns the position. Signed count compare, the
// pointer walk is byte-wise. No symbol references.
#include "rel/twins.h"

struct Eq274680Self {
    u32 f0;     // 0x00
    u32 f4;     // 0x04 count
    u8* f8;     // 0x08 array
};

extern "C" u8* ${name}(Eq274680Self* self, u8* pos) {
    u8* end = self->f8 + self->f4 * 8;
    int cnt = (int)(end - pos) / 8;
    if (cnt != 1) {
        u8* src = pos + 8;
        if (src < end) {
            u8* dst = pos;
            u32 n = ((u32)((end + 7) - src)) >> 3;
            for (u32 i = 0; i < n; i++) {
                *(unsigned long long*)dst = *(unsigned long long*)src;
                dst += 8;
                src += 8;
            }
        }
    }
    self->f4--;
    return pos;
}
