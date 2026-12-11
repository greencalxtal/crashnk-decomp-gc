// REL unit .text 0xC644C..0xC6718 (weapons: orientation stream read/copy/spin).
//
// fn_1_C644C runs the fn_1_C2F58 base write and reads two bits (LSB first,
// byte-swapped like the 16-bit reader) into +0x40. fn_1_C65A4 runs the
// fn_1_C30B8 base copy and takes +0x70 of the other object into +0x40.
// fn_1_C65E4 spins the orientation at +0x20: the argument is scaled by
// 15420, the manager float at +0x94 and 1542C, and cos/sin of half the angle
// rotate the axis (15424, 15424, 15428) through fn_1_5AF9C.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0c644c.s).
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
    u32 pad0;
    u8* data;      // 0x04
    u8 pad8[4];
    u32 index;     // 0x0C
    u32 count;     // 0x10
};

struct Mgr {
    u8 pad0[0x94];
    f32 f94;       // 0x94
};

struct Obj {
    u8 pad0[0x20];
    f32 mat[8];    // 0x20
    u8 pad40[0x20];
    u32 u40;       // 0x40
};

struct Other {
    u8 pad0[0x70];
    u32 u70;       // 0x70
};

extern "C" {
extern Mgr* lbl_1_bss_3ECF0;
extern f32 lbl_1_rodata_15420;
extern f32 lbl_1_rodata_15424;
extern f32 lbl_1_rodata_15428;
extern f32 lbl_1_rodata_1542C;
extern f64 lbl_1_rodata_15430;

void fn_1_C2F58(void* self, void* stream);
void fn_1_C2F54(void* self);
void fn_1_C30B8(void* out, void* in);
void fn_1_5AF9C(f32* out, f32* vector, f32* other);
f64 cos(f64 x);
f64 sin(f64 x);

static inline u32 readBits(Stream* s, u32 n) {
    u32 pos = s->index;
    if (pos + n > s->count)
        return 0;
    u32 v = 0;
    for (u32 i = 0; i < n; i++)
        v |= (u32)((s->data[(pos + i) >> 3] >> ((pos + i) & 7)) & 1) << i;
    s->index = pos + n;
    return v;
}

static inline u32 bswap32(u32 v) {
    return (v >> 24) | ((v >> 8) & 0xFF00) | ((v << 8) & 0xFF0000) |
           (v << 24);
}

void fn_1_C644C(Obj* self, Stream* s) {
    fn_1_C2F58(self, s);
    self->u40 = bswap32(readBits(s, 2));
}

void fn_1_C65A4(Obj* self, Other* other) {
    fn_1_C30B8(self, other);
    self->u40 = other->u70;
}

void fn_1_C65E4(void* self, s32 arg) {
    f32 axis[4];
    f32 q[4];
    f32 tmp[8];
    f32 dead[4];

    fn_1_C2F54(self);

    axis[0] = lbl_1_rodata_15424;
    axis[1] = lbl_1_rodata_15424;
    axis[2] = lbl_1_rodata_15428;

    f32 angle = lbl_1_rodata_1542C *
                (lbl_1_bss_3ECF0->f94 * (lbl_1_rodata_15420 * (f32)arg));

    q[0] = (f32)cos(angle);
    dead[0] = axis[0];
    dead[1] = axis[1];
    dead[2] = axis[2];

    f32 s = (f32)sin(angle);
    dead[0] *= s;
    dead[1] *= s;
    dead[2] *= s;

    fn_1_5AF9C(tmp, (f32*)((u8*)self + 0x20), q);
}
}
