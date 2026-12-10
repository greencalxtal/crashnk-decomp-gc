// Engine unit .text 0x8008E598..0x8008E640: a vtable call with two by-pointer
// results and a two-member teardown (2 functions).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

#define VT(obj) (*(void***)(obj))

extern "C" void fn_8008E598(void* self, igS32 a, igS32 b, igS32 c, igS32 d) {
    igS32 x = -1;
    igS32 y = -1;
    ((void (*)(void*, igS32, igS32, igS32, igS32*, igS32*, igS32, igS32))
         VT(self)[0x84 / 4])(self, a, b, c, &x, &y, d, 0);
}

struct Owner {
    igU8 _00[0x0C];
    void* p0C;      // 0x0C
    void* p10;      // 0x10
};

extern "C" void fn_8008E5E0(Owner* self) {
    if (self->p0C)
        ((void (*)(void*))VT(self->p0C)[0xD8 / 4])(self->p0C);
    if (self->p10)
        ((void (*)(void*))VT(self->p10)[0x80 / 4])(self->p10);
}
