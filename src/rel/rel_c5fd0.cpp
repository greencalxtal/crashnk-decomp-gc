// REL unit .text 0xC5FD0..0xC62C0 (weapons: two-bit write, spin update, hit flag).
//
// fn_1_C5FD0 runs the fn_1_C2BC0 base write and then writes two bits of
// bswap(+0x70) into the bit stream (LSB first, index +2); fn_1_C6120 is the
// spinning orientation update (same shape as fn_1_CA638: counter scale,
// cos/sin half angle, axis through fn_1_5AF9C) ending in fn_1_C2BB8. The
// rotation passed to fn_1_5AF9C is one aggregate: the cos scalar at +0x0 and
// the sin-scaled axis at +0x10 (a dropped local there changes the result);
// fn_1_C6260 sets one of the +0x138..+0x13A flags from the +0x70 case when bit
// 1 of the other object's +0x38 is set and marks +0x60.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0c5fd0.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;
typedef float f32;
typedef double f64;

struct Stream {
    u8 pad0[4];
    u8* data;      // 0x04
    u32 cap;       // 0x08
    u8 padC[4];
    u32 bit;       // 0x10
};

struct Mgr {
    u8 pad0[0x94];
    f32 f94;       // 0x94
};

struct Counter {
    u8 pad0[4];
    void* sub;     // 0x04
};

struct Sub {
    u8 pad0[8];
    s32 value;     // 0x08
};

struct Spinner {
    u8 pad0[0x60];
    u8 b60;        // 0x60
    u8 pad61[0x70 - 0x61];
    s32 s70;       // 0x70
};

struct Target {
    u8 pad0[0x38];
    u32 u38;       // 0x38
    u8 pad3C[0x138 - 0x3C];
    u8 b138;       // 0x138
    u8 b139;       // 0x139
    u8 b13A;       // 0x13A
};

// The rotation aggregate fn_1_5AF9C takes: the cos scalar at +0x0 and the
// sin-scaled axis at +0x10 (fn_1_5B004 reads the scalar and lanes 0..2 of the
// vector, i.e. +0x10..+0x18 of this struct).
struct Rotation {
    f32 scalar;    // 0x00
    f32 pad4[3];
    f32 vector[4]; // 0x10, the fourth word is never written
};

extern "C" {
extern void* lbl_1_bss_84C0;
extern Mgr* lbl_1_bss_3ECF0;
extern f32 lbl_1_rodata_15408;
extern f32 lbl_1_rodata_1540C;
extern f32 lbl_1_rodata_15410;
extern f32 lbl_1_rodata_15414;
extern f64 lbl_1_rodata_15418;

void fn_1_C2BC0(void* self, void* stream);
void fn_1_C2BB8(void* self);
void fn_1_5AF9C(f32* out, f32* vector, Rotation* rotation);
f64 cos(f64 x);
f64 sin(f64 x);

static inline void writeBits2(Stream* s, u32 v) {
    u32 w = ((v & 0xFF) << 24) | ((v & 0xFF00) << 8) |
            ((v >> 8) & 0xFF00) | ((v >> 24) & 0xFF);
    u32 pos = s->bit;
    if (pos + 2 > s->cap)
        return;
    for (u32 i = 0; i < 2; i++) {
        u32 b = pos + i;
        if ((w >> i) & 1)
            s->data[b >> 3] |= 1 << (b & 7);
        else
            s->data[b >> 3] &= ~(1 << (b & 7));
    }
    s->bit = pos + 2;
}

void fn_1_C5FD0(Spinner* self, Stream* s) {
    fn_1_C2BC0(self, s);
    writeBits2(s, self->s70);
}

void fn_1_C6120(void* self) {
    f32 axis[4];
    f32 tmp[8];
    Rotation rotation;

    axis[0] = lbl_1_rodata_1540C;
    axis[1] = lbl_1_rodata_1540C;
    axis[2] = lbl_1_rodata_15410;
    axis[3] = 0.0f;

    s32 n = ((Sub*)((Counter*)lbl_1_bss_84C0)->sub)->value;
    f32 step = lbl_1_rodata_15408 * (f32)n;
    f32 angle = lbl_1_rodata_15414 * (lbl_1_bss_3ECF0->f94 * step);

    rotation.scalar = (f32)cos(angle);
    rotation.vector[0] = axis[0];
    rotation.vector[1] = axis[1];
    rotation.vector[2] = axis[2];
    rotation.vector[3] = axis[3];

    f32 s = (f32)sin(angle);
    rotation.vector[0] *= s;
    rotation.vector[1] *= s;
    rotation.vector[2] *= s;

    fn_1_5AF9C(tmp, (f32*)((u8*)self + 0x40), &rotation);
    fn_1_C2BB8(self);
}

void fn_1_C6260(Spinner* self, Target* other) {
    if ((other->u38 & 2) == 0)
        return;
    switch (self->s70) {
    case 0:
        other->b138 = 1;
        break;
    case 1:
        other->b139 = 1;
        break;
    case 2:
        other->b13A = 1;
        break;
    }
    self->b60 = 1;
}
}
