// Engine unit .text 0x8008C150..0x8008C1AC: calls a virtual slot, probes a
// global flag and clears the cached object (1 function).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"
#include "ig/ig_vtable_header.h"

extern "C" {
extern igS32 lbl_802393F8;
igS32 fn_8005645C(igS32 value, igS32 flag);
void fn_80058A5C(void* self);
}

struct VSelf {
    IG_MWCC_VT_HEADER();
    virtual void d00(); virtual void d01(); virtual void d02(); virtual void d03(); virtual void d04(); virtual void d05(); virtual void d06(); virtual void d07(); virtual void d08(); virtual void d09(); virtual void d10(); virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15(); virtual void d16();
    virtual igS32 get(); // +0x4C
};

extern "C" void fn_8008C150(void** self) {
    igS32 value = ((VSelf*)self)->get();
    if (fn_8005645C(value, 1) == 0)
        lbl_802393F8 = 0;
    fn_80058A5C(self);
}
