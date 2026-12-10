// Engine unit .text 0x8008AACC..0x8008AB70: a stored pointer set from a
// helper, from a vtable slot and from a sub-object lookup (3 functions).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

#define VT(obj) (*(void***)(obj))

extern "C" {
void fn_800B3AE0(void* arg, igU32 value);
void* fn_800AE070(void* sub, igS32 value);
}

struct Owner {
    igU8 _00[0x0C];
    igU8 sub[0x1C - 0x0C];   // 0x0C
    void* p1C;              // 0x1C
};

extern "C" void fn_8008AACC(Owner* self, void* arg) {
    fn_800B3AE0(arg, *(igU32*)((char*)self + 0x1C));
}

extern "C" void fn_8008AAF8(Owner* self, void* arg) {
    self->p1C = ((void* (*)(void*))VT(arg)[0x100 / 4])(arg);
}

extern "C" void fn_8008AB38(Owner* self) {
    self->p1C = fn_800AE070(self->sub, 1);
}
