// REL unit .text 0xD1530..0xD1DA4 (weapons/items): fn_1_D1530 reads one item
// record from a bit stream (the vector triples at +0xC, +0x20, +0x30, the
// +0x50..+0x7C block, the +0x80 signed value and the +0x84 timer, +0x40/+0x41/
// +0x88 flags) and fn_1_D1C78 copies a record of the same shape from another
// object into self.
//
// Bit reads are LSB first and bounded by the stream's read position (+0xC)
// against its limit (+0x10); a field that does not fit reads as 0 and does
// not advance the position, as in retail. Offsets and call targets are
// verified from build/GCNE7D/main_rel/asm/auto/tu_0d1530.s.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#include "rel/bitstream.h"

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

struct Out {
    u8 pad0[0xC];
    f32 f0C;         // 0x0C
    f32 f10;         // 0x10
    f32 f14;         // 0x14
    u8 pad18[8];
    f32 f20;         // 0x20
    u8 pad24[0xC];
    f32 f30;         // 0x30
    f32 f34;
    f32 f38;
    f32 f3C;
    u8 b40;          // 0x40
    u8 b41;          // 0x41
    u8 pad42[0xE];
    f32 f50[12];     // 0x50..0x7C
    s32 f80;         // 0x80
    s32 f84;         // 0x84
    u8 b88;          // 0x88
};

struct Src {
    u8 pad0[4];
    void* f4;        // 0x04 vptr of the base sub-object
    u8 pad8[8];
    f32 f10;         // 0x10
    f32 f14;
    f32 f18;
    u8 pad1C[0x44];
    f32 f60;         // 0x60
    u8 pad64[0xC];
    f32 f70;         // 0x70
    f32 f74;
    f32 f78;
    f32 f7C;
    u8 pad80[8];
    s32 f88;         // 0x88
    u8 b8C;          // 0x8C
    u8 pad8D[3];
    f32 f90[12];     // 0x90..0xBC
    u32 fC0;         // 0xC0
    u8 bC4;          // 0xC4
};

struct Game {
    u8 pad0[0x17C];
    void* f17C;      // 0x17C
};

extern void* lbl_1_bss_28B0;
extern f32 lbl_1_rodata_15620;
extern f32 lbl_1_rodata_15624;
extern f32 lbl_1_rodata_15628;
extern f32 lbl_1_rodata_1562C;

extern "C" void fn_1_AE61C(f32* out, void* arg);
extern "C" void fn_1_28A70(void* stream, f32* out, s32 bits, f32 lo, f32 hi);
extern "C" void fn_1_62AC0(void* stream, f32* out, u32 len, f32 a, f32 b);

// Reads n bits LSB first; 0 and no advance when they do not fit before +0x10.
static u32 read_bits(BitStream* s, u32 n) {
    u32 value = 0;
    if (s->readPos + n > s->writePos) {
        return 0;
    }
    for (u32 i = 0; i < n; i++) {
        u32 p = s->readPos++;
        value |= (u32)((s->data[p >> 3] >> (p & 7)) & 1) << i;
    }
    return value;
}

static u8 read_bit(BitStream* s) {
    return read_bits(s, 1) != 0;
}

extern "C" void fn_1_D1530(Out* self, BitStream* s) {
    f32 v[3];
    fn_1_AE61C(v, ((Game*)lbl_1_bss_28B0)->f17C);

    fn_1_28A70(s, &self->f0C, 0x10, lbl_1_rodata_15620, lbl_1_rodata_15624);
    self->f0C += v[0];
    self->f10 += v[1];
    self->f14 += v[2];

    f32 w[4];
    fn_1_62AC0(s, w, 8, lbl_1_rodata_15628, lbl_1_rodata_1562C);
    self->f20 = -w[3];
    self->f30 = w[0];
    self->f34 = w[1];
    self->f38 = w[2];
    self->f3C = lbl_1_rodata_1562C;

    self->b40 = read_bit(s);
    self->b41 = read_bit(s);
    if (self->b41 != 0) {
        s32 value = (s32)read_bits(s, 16);
        if (read_bit(s)) {
            value = -value;
        }
        self->f80 = value;

        for (s32 k = 0; k < 3; k++) {
            f32 t[3];
            fn_1_28A70(s, t, 0x10, lbl_1_rodata_15620, lbl_1_rodata_15624);
            t[0] += v[0];
            t[1] += v[1];
            t[2] += v[2];
            self->f50[4 * k + 0] = t[0];
            self->f50[4 * k + 1] = t[1];
            self->f50[4 * k + 2] = t[2];
            self->f50[4 * k + 3] = lbl_1_rodata_1562C;
        }
    }

    if (read_bit(s)) {
        self->f84 = (s32)read_bits(s, 12);
    } else {
        self->f84 = -1;
    }
    self->b88 = read_bit(s);
}

extern "C" void fn_1_D1C78(Out* self, Src* other) {
    self->f0C = other->f10;
    self->f10 = other->f14;
    self->f14 = other->f18;
    self->f20 = other->f60;
    self->f30 = other->f70;
    self->f34 = other->f74;
    self->f38 = other->f78;
    self->f3C = other->f7C;
    self->b40 = ((u8(*)(void*))((void**)other->f4)[0x30 / 4])(other);
    self->b41 = other->b8C;
    if (self->b41 != 0) {
        for (s32 i = 0; i < 12; i++) {
            self->f50[i] = other->f90[i];
        }
        self->f80 = (s32)other->fC0;
    }
    self->f84 = other->f88 < 0x3E8 ? other->f88 : -1;
    self->b88 = other->bC4;
}
