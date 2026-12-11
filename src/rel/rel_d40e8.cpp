// REL unit .text 0xD40E8..0xD4438 (weapons: item release and stream write,
// carved from auto/tu_0d3abc; fn_1_D3ABC and the big fn_1_D3B60 stay auto).
//
// fn_1_D40E8 releases when +0x84 is clear and the vtable 0x30 test passes:
// self's 0x34 slot with 0 then the other object's 0x34 slot.
// fn_1_D416C does the same, then for the other object's +0x88 flags: bail if
// it is still held, if bit 2 or bit 0x13 is set; clear bit 0 or 6 through
// fn_1_C1604 when set; otherwise set bit 0xB through fn_1_C1010; finally
// other's vtable 0x2C with (self+0x0, 6, self+0xD0).
// fn_1_D42C8 writes the +0xD0/+0xD1 bytes as single stream bits after
// fn_1_D0128 and, when +0xD1 is set, the +0xE0 block through fn_1_28194 and
// the +0xF4 u16 through fn_1_AA38.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0d3abc.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long u32;
typedef signed long s32;
typedef float f32;

struct Vtbl {
    u8 pad0[0x2C];
    void (*fn2C)(void* self, ...);  // 0x2C
    u8 (*fn30)(void* self);         // 0x30
    void (*fn34)(void* self, ...);  // 0x34
};

struct BitStream {
    u8 pad0[4];
    u8* data;      // 0x04
    u32 cap;       // 0x08
    u8 padC[4];
    u32 bit;       // 0x10
};

struct Sub4 {
    u8 pad0[0xA];
    u16 uA;        // 0x0A
};

struct Self {
    void* f0;      // 0x00
    Vtbl* vt;      // 0x04
    u8 pad8[0x84 - 0x08];
    s32 f84;       // 0x84
    u8 pad88[0xD0 - 0x88];
    u8 bD0;        // 0xD0
    u8 bD1;        // 0xD1
    u8 padD2[0xE0 - 0xD2];
    f32 e0;        // 0xE0
    f32 e4;        // 0xE4
    f32 e8;        // 0xE8
    u8 padEC[0xF4 - 0xEC];
    Sub4* f4;      // 0xF4
};

struct Other {
    u8 pad0[4];
    Vtbl* vt;      // 0x04
    u8 pad8[0x88 - 0x08];
    void* f88;     // 0x88
};

extern "C" {
extern f32 lbl_1_rodata_15678;
extern f32 lbl_1_rodata_156A0;

u8 fn_1_57954(void* o);
u8 fn_1_C15BC(void* self, s32 bit);
void fn_1_C1604(void* self, s32 a, s32 b);
void fn_1_C1010(void* self, s32 a, u8 b, s32 c);
void fn_1_D0128(void* self, void* stream);
void fn_1_28194(void* stream, f32* out, u32 len, f32 a, f32 b);
void fn_1_AA38(void* stream, u16 v, u32 len);

void fn_1_D40E8(Self* self, Other* other) {
    if (self->f84 == 0) {
        if (self->vt->fn30(self)) {
            self->vt->fn34(self, 0);
            other->vt->fn34(other);
        }
    }
}

void fn_1_D416C(Self* self, Other* other) {
    if (self->f84 == 0) {
        if (self->vt->fn30(self)) {
            self->vt->fn34(self, 0);
            if (fn_1_57954(other) && self->f0 != 0 &&
                fn_1_57954(self->f0))
                return;
            if (fn_1_C15BC(other->f88, 2))
                return;
            if (fn_1_C15BC(other->f88, 0x13))
                return;
            if (fn_1_C15BC(other->f88, 0)) {
                fn_1_C1604(other->f88, 0, 0);
                return;
            }
            if (fn_1_C15BC(other->f88, 6)) {
                fn_1_C1604(other->f88, 6, 0);
                return;
            }
            if (!fn_1_C15BC(other->f88, 0xB))
                fn_1_C1010(other->f88, 0xB, self->bD0, 0);
            other->vt->fn2C(other, self->f0, 6, self->bD0);
        }
    }
}

static inline void writeBit(BitStream* s, u8 v) {
    u32 pos = s->bit;
    if (pos + 1 <= s->cap) {
        s->bit = pos + 1;
        if (v != 0)
            s->data[pos >> 3] |= 1 << (pos & 7);
        else
            s->data[pos >> 3] &= ~(1 << (pos & 7));
    }
}

void fn_1_D42C8(Self* self, BitStream* s) {
    fn_1_D0128(self, s);
    writeBit(s, self->bD0);
    writeBit(s, self->bD1);
    if (self->bD1 != 0) {
        f32 block[4];
        block[0] = self->e0;
        block[1] = self->e4;
        block[2] = self->e8;
        fn_1_28194(s, block, 0x10, lbl_1_rodata_156A0, lbl_1_rodata_15678);
        fn_1_AA38(s, self->f4->uA, 0x10);
    }
}
}
