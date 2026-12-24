// REL unit .text 0x30E98..0x31C74 (fn_1_30E98 only): reads a record list from a
// bit stream and applies each record to the list at lbl_1_bss_967C.
//
// Bit reader `br`: +4 byte data, +0xc bit position, +0x10 bit limit. Bits are
// taken LSB-first from each byte. A read that would pass the limit returns 0
// and does not advance. Retail builds 8-bit values through a word buffer and
// byte-swaps it; the result is the same plain value, so no byte order is used.
//
// Per record: 5 floats (u8 value v -> v*k + c, k/c from rodata 141B8..141C4),
// then 8 one-bit flags. Record count and first value are 8-bit reads taken
// before the loop.
//
// EQUIVALENT, not matching: same calls, field offsets, constants and call
// order as retail; the bit loop is written bit by bit.

#include "rel/drv_64170.h"

typedef int s32;

#define FLD(T, p, off) (*(T*)((char*)(p) + (off)))

extern void* lbl_1_bss_8904;
extern void* lbl_1_bss_967C;
extern "C" s32 fn_1_27548(char* self, s32 idx);
extern "C" s32 fn_1_274D8(char* self, s32 idx);
extern "C" s32 fn_1_2C5C4(void* list, s32 idx, s32 i);
extern "C" void fn_1_2CBAC(void* list, s32 slot);
extern "C" void fn_1_2D880(void* list, s32 slot, s32 val);
extern "C" void* fn_1_2D83C(void* list, s32 index);
extern "C" void fn_1_53C40(Drv* self, DrvPad* pad);

// Reads n bits (n is 1 or 8) LSB-first; returns 0 and leaves the position
// unchanged when the read would pass the limit.
static u32 readBits(char* br, u32 n) {
    u32 pos = FLD(u32, br, 0xc);
    if (pos + n > FLD(u32, br, 0x10)) {
        return 0;
    }
    const u8* data = FLD(const u8*, br, 0x4);
    u32 v = 0;
    for (u32 k = 0; k < n; k++) {
        u32 j = pos + k;
        v |= (u32)((data[j >> 3] >> (j & 7)) & 1) << k;
    }
    FLD(u32, br, 0xc) = pos + n;
    return v;
}

extern "C" void fn_1_30E98(char* self, char* br) {
    u32 v1 = readBits(br, 8);
    s32 count = (s32)readBits(br, 8);
    char* pool = (char*)lbl_1_bss_8904;
    void* list = lbl_1_bss_967C;

    for (s32 i = 0; i < count; i++) {
        DrvPad pad;
        u32 w;

        w = readBits(br, 8);
        pad.f[0] = (f32)w * 0.007843138f - 1.0f;
        w = readBits(br, 8);
        pad.f[1] = (f32)w * 0.007843138f - 1.0f;
        w = readBits(br, 8);
        pad.f[2] = (f32)w * 0.003921569f + 0.0f;
        w = readBits(br, 8);
        pad.f[3] = (f32)w * 0.003921569f + 0.0f;
        w = readBits(br, 8);
        pad.f[4] = (f32)w * 0.003921569f + 0.0f;

        // Flag order is the bitstream order: b[7] comes before b[5] and b[6].
        pad.b[0] = (u8)readBits(br, 1);
        pad.b[1] = (u8)readBits(br, 1);
        pad.b[2] = (u8)readBits(br, 1);
        pad.b[3] = (u8)readBits(br, 1);
        pad.b[4] = (u8)readBits(br, 1);
        pad.b[7] = (u8)readBits(br, 1);
        pad.b[5] = (u8)readBits(br, 1);
        pad.b[6] = (u8)readBits(br, 1);

        s32 slot = FLD(s32, self, 0x10);
        if (i < fn_1_27548(pool, slot)) {
            s32 s = fn_1_2C5C4(list, slot, i);
            if (s >= 0) {
                if ((u8)fn_1_274D8(pool, slot)) {
                    if (pad.b[2]) {
                        fn_1_2CBAC(list, s);
                    }
                } else {
                    fn_1_2D880(list, s, (s32)v1);
                    Drv* obj = (Drv*)fn_1_2D83C(list, s);
                    if (obj != 0 && (FLD(u32, obj, 0x38) & 0x2) && (FLD(u32, obj, 0x38) & 0x4)) {
                        fn_1_53C40(obj, &pad);
                    }
                }
            }
        }
    }
}
