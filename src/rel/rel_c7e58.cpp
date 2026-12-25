// REL unit .text 0xC7E58..0xC8108 (weapons: item intensity read, no flag).
//
// fn_1_C7E58 runs the fn_1_C2F58 orientation submit and reads an 8-bit field
// from the stream bit-by-bit (stream bits LSB first), scaled by
// lbl_1_bss_3ECF0's +0x50 limit over 255 into +0x40. fn_1_C8038 copies the
// orientation through fn_1_C30B8 and takes +0x40 from the source's +0x74.
// fn_1_C8078 runs fn_1_C2F54 and decays +0x40 by milliseconds over 1000,
// clamped at 0.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0c7e58.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;
typedef float f32;

struct Obj {
    u8 pad0[0x40];
    f32 f40;       // 0x40
};

struct Stream {
    u8 pad0[4];
    u8* data;      // 0x04
    u8 pad8[4];
    u32 bit;       // 0x0C
    u32 cap;       // 0x10
};

struct Src {
    u8 pad0[0x74];
    f32 f74;       // 0x74
};

struct Limiter {
    u8 pad0[0x50];
    f32 f50;       // 0x50
};

extern "C" {
extern Limiter* lbl_1_bss_3ECF0;

void fn_1_C2F58(void* self, void* stream);
void fn_1_C2F54(void* self);
void fn_1_C30B8(void* out, void* in);

static u32 read_bits(Stream* s, s32 n) {
    u32 v = 0;
    if (s->bit + (u32)n <= s->cap) {
        for (s32 i = 0; i < n; i++) {
            u32 p = s->bit + i;
            v |= ((s->data[p >> 3] >> (p & 7)) & 1) << i;
        }
        s->bit += n;
    }
    return v;
}

void fn_1_C7E58(Obj* self, Stream* s, void* unused) {
    fn_1_C2F58(self, s);
    u32 raw = read_bits(s, 8);
    self->f40 = (f32)raw * (lbl_1_bss_3ECF0->f50 / 255.0f) + 0.0f;
}

void fn_1_C8038(Obj* self, Src* src) {
    fn_1_C30B8(self, src);
    self->f40 = src->f74;
}

void fn_1_C8078(Obj* self, u32 ms) {
    fn_1_C2F54(self);
    self->f40 = self->f40 - (f32)ms / 1000.0f;
    f32 v = self->f40;
    if (!(v > 0.0f))
        v = 0.0f;
    self->f40 = v;
}
}
