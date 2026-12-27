// Engine unit .text 0x800BB730..0x800BB784: fn_800BB730 fetches a global
// singleton and calls its virtual at slot 0x60 with (a, 1, b).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine (GC/2.7).

#include "ig/ig_types.h"

typedef igS32 s32;

#define VT(obj) (*(void***)(obj))

extern "C" {
extern void* fn_80152D74(void*);
}

typedef void (*VFn4)(void* self, s32 a, s32 b, void* c);

// PNG read callback: the file object is the png struct's I/O pointer.
extern "C" void fn_800BB730(void* png, s32 a, void* b) {
    void* o = fn_80152D74(png);
    ((VFn4)VT(o)[0x60 / 4])(o, a, 1, b);
}
