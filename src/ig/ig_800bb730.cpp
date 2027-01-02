// Engine unit .text 0x800BB730..0x800BB784: fn_800BB730 fetches a global
// singleton and calls its virtual at slot 0x60 with (a, 1, b).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine (GC/2.7).

#include "ig/ig_types.h"
#include "ig/ig_vtable_header.h"

typedef igS32 s32;

extern "C" {
extern void* fn_80152D74(void*);
}

struct V {
    IG_MWCC_VT_HEADER();
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3C();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4C();
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void v5C();
    virtual void call(s32 a, s32 b, void* c);
};

// Vtable layout: the vptr is at +0, slot 0x60 is the 23rd virtual (8 + 4 * 22).
// PNG read callback: the file object is the png struct's I/O pointer.
extern "C" void fn_800BB730(void* png, s32 a, void* b) {
    void* o = fn_80152D74(png);
    ((V*)o)->call(a, 1, b);
}
