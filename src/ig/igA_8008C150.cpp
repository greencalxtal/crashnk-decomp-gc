// Engine unit .text 0x8008C150..0x8008C1AC: calls a virtual slot, probes a
// global flag and clears the cached object (1 function).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
extern igS32 lbl_802393F8;
igS32 fn_8005645C(igS32 value, igS32 flag);
void fn_80058A5C(void* self);
}

typedef igS32 (*Fn4C)(void*);

extern "C" void fn_8008C150(void** self) {
    igS32 value = ((Fn4C)((void**)*self)[0x4C / 4])(self);
    if (fn_8005645C(value, 1) == 0)
        lbl_802393F8 = 0;
    fn_80058A5C(self);
}
