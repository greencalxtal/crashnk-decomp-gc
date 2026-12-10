// Engine unit .text 0x800912F4..0x80091428: setters of one attribute object
// (vectors, scalars and the dirty flag) (10 functions).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

struct Vec4 { igF32 x, y, z, w; };
struct Vec3 { igF32 x, y, z; };

struct Attr {
    igU8 _00[0x10];
    igS32 s10;      // 0x10
    igF32 f14;        // 0x14
    igF32 f18;        // 0x18
    igF32 f1C;        // 0x1C
    igF32 f20;        // 0x20
    igF32 f24;        // 0x24
    igF32 f28;        // 0x28
    igF32 f2C;        // 0x2C
    igF32 f30;        // 0x30
    igF32 f34;        // 0x34
    igF32 f38;        // 0x38
    igF32 f3C;        // 0x3C
    igF32 f40;        // 0x40
    igF32 f44;        // 0x44
    igF32 f48;        // 0x48
    igF32 f4C;        // 0x4C
    igF32 f50;        // 0x50
    igF32 f54;        // 0x54
    igF32 f58;        // 0x58
    igF32 f5C;        // 0x5C
    igF32 f60;        // 0x60
    igF32 f64;        // 0x64
    igF32 f68;        // 0x68
    igF32 f6C;        // 0x6C
    igU8 _70[0x90 - 0x70];
    igU8 b90;       // 0x90
    igU8 b91;       // 0x91
};

extern "C" void fn_800912F4(Attr* self) {
    self->s10 = -1;
    self->b90 = 1;
    self->b91 = 1;
}

extern "C" void fn_8009130C(Attr* self, Vec4* v) {
    self->f30 = v->x;
    self->f34 = v->y;
    self->f38 = v->z;
    self->f3C = v->w;
    self->b90 = 1;
}

extern "C" void fn_80091338(Attr* self, Vec4* v) {
    self->f20 = v->x;
    self->f24 = v->y;
    self->f28 = v->z;
    self->f2C = v->w;
    self->b90 = 1;
}

extern "C" void fn_80091364(Attr* self, Vec4* v) {
    self->f40 = v->x;
    self->f44 = v->y;
    self->f48 = v->z;
    self->f4C = v->w;
    self->b90 = 1;
}

extern "C" void fn_80091390(Attr* self, Vec3* v) {
    self->f14 = v->x;
    self->f18 = v->y;
    self->f1C = v->z;
    self->b90 = 1;
}

extern "C" void fn_800913B4(Attr* self, Vec3* v) {
    self->f50 = v->x;
    self->f54 = v->y;
    self->f58 = v->z;
    self->b90 = 1;
}

extern "C" void fn_800913D8(Attr* self, igF32 value) {
    self->f60 = value;
    self->b90 = 1;
}

extern "C" void fn_800913E8(Attr* self, igF32 value) {
    self->f5C = value;
    self->b90 = 1;
}

extern "C" void fn_800913F8(Attr* self, Vec3* v) {
    self->f64 = v->x;
    self->f68 = v->y;
    self->f6C = v->z;
    self->b90 = 1;
}

extern "C" void fn_8009141C(Attr* self) {
    self->b90 = 1;
}
