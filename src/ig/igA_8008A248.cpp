// Engine unit .text 0x8008A248..0x8008A334: pushes stored fields into a
// builder and reads them back through vtable slots (2 functions).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"
#include "ig/ig_vtable.h"

#define VT(obj) (*(void***)(obj))

extern "C" {
void fn_800B28F4(void* arg, igF32 value);
void fn_800B2818(void* arg, igU32 value);
void fn_800B2964(void* arg, igU32 value);
void fn_800B25B0(void* arg, igU32 value);
}

typedef void* (*FnGet)(void*);
typedef igF64 (*FnGetF)(void*);

struct Owner {
    igU8 _00[0x0C];
    igU32 w0C;      // 0x0C
    igU8 _10[0x30 - 0x10];
    igF64 f30;      // 0x30
    igU32 w38;      // 0x38
    igU32 w3C;      // 0x3C
};

extern "C" void fn_8008A248(Owner* self, void* arg) {
    fn_800B28F4(arg, (igF32)self->f30);
    fn_800B2818(arg, self->w3C);
    fn_800B2964(arg, self->w38);
    if (self->w0C)
        fn_800B25B0(arg, self->w0C);
}

extern "C" void fn_8008A2B8(Owner* self, void* arg) {
    self->w38 = (igU32)((igObjectVtBig0*)arg)->v0x2D0();
    self->f30 = ((igObjectVtBigF0*)arg)->v0x2C8();
    self->w3C = (igU32)((igObjectVtBig0*)arg)->v0x2C0();
}
