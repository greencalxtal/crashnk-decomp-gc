// Engine unit .text 0x80087868..0x800878C0: releases the cached global object
// and clears it (1 function).
// Reconstructed from the retail disassembly; the reference release is the
// inline igObject::release sequence. Flags: cflags_engine in configure.py
// (GC/2.7).

#include "ig/ig_object.h"

extern "C" igObject* lbl_802392A4;

extern "C" void fn_80087868() {
    if (lbl_802392A4)
        lbl_802392A4->release();
    lbl_802392A4 = 0;
}
