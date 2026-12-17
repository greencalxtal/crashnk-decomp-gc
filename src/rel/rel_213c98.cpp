// REL unit .text 0x213C98..0x213D9C (was auto/tu_213c98): six leaf setters
// on one object. Each stores a value into a field and sets one bit of the
// flags word at +0x0C (the bit is set, the others are kept).
//
// Retail (GC/2.7) uses lfs/stfs from the argument registers only; no calls.
// The clamp at 0x213CB0 reads its two bounds (-1.0f, 1.0f) from the REL
// .rodata objects lbl_1_rodata_176F8 / lbl_1_rodata_176FC.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned int u32;
typedef float f32;

struct Vec3_213c98 {
    f32 x;
    f32 y;
    f32 z;
};

struct Obj_213c98 {
    char pad0[0x0C];
    u32 flags;        // +0x0C
    char pad1[0x0C];
    f32 f1C;          // +0x1C
    f32 f20;          // +0x20 clamped to [-1, 1]
    f32 v24[3];       // +0x24
    f32 v30[3];       // +0x30
    f32 f3C;          // +0x3C
    f32 f40;          // +0x40
};

// Stores `v` at +0x1C and sets flag 0x4.
extern "C" void fn_1_213C98(Obj_213c98* self, f32 v) {
    self->f1C = v;
    self->flags = (self->flags & ~4u) | 4;
}

// Clamps `v` into [-1, 1] at +0x20 and sets flag 0x8. Retail order of the
// compares: lower bound first, upper bound second; NaN falls through to the
// upper-bound branch (the bounds are -1.0f and 1.0f).
extern "C" void fn_1_213CB0(Obj_213c98* self, f32 v) {
    f32 t = (-1.0f > v) ? -1.0f : v;
    if (1.0f < t) {
        t = 1.0f;
    } else {
        t = (-1.0f > v) ? -1.0f : v;
    }
    self->f20 = t;
    self->flags = (self->flags & ~8u) | 8;
}

// Copies the 3 floats at `src` to +0x24 and sets flag 0x10.
extern "C" void fn_1_213D14(Obj_213c98* self, const Vec3_213c98* src) {
    self->v24[0] = src->x;
    self->v24[1] = src->y;
    self->v24[2] = src->z;
    self->flags = (self->flags & ~0x10u) | 0x10;
}

// Copies the 3 floats at `src` to +0x30 and sets flag 0x20.
extern "C" void fn_1_213D40(Obj_213c98* self, const Vec3_213c98* src) {
    self->v30[0] = src->x;
    self->v30[1] = src->y;
    self->v30[2] = src->z;
    self->flags = (self->flags & ~0x20u) | 0x20;
}

// Stores `v` at +0x3C and sets flag 0x40.
extern "C" void fn_1_213D6C(Obj_213c98* self, f32 v) {
    self->f3C = v;
    self->flags = (self->flags & ~0x40u) | 0x40;
}

// Stores `v` at +0x40 and sets flag 0x80.
extern "C" void fn_1_213D84(Obj_213c98* self, f32 v) {
    self->f40 = v;
    self->flags = (self->flags & ~0x80u) | 0x80;
}
