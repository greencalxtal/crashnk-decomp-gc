// Engine unit .text 0x80093764..0x8009382C: releases the cached global object
// and forwards a temporary result through two virtual slots (2 functions).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
extern igObject* lbl_8023958C;
void fn_800A66FC(void* out);
}

extern "C" void fn_80093764() {
    if (lbl_8023958C != 0)
        lbl_8023958C->release();
    lbl_8023958C = 0;
}

extern "C" void fn_800937BC(void** self, void** arg) {
    igF32 buf[16];
    fn_800A66FC(buf);
    ((void (*)(void*, igS32, void*))(*(void***)arg)[0x330 / 4])(arg, 1, buf);
    ((void (*)(void*, void*))(*(void***)self)[0x74 / 4])(self, buf);
}
