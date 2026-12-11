// Engine unit .text 0x800B070C..0x800B0918: releases the twelve global engine
// references at lbl_80239C18+0xFC..0x128 (1 function). Reconstructed from the
// retail disassembly. Flags: cflags_engine (GC/2.7).

#include "ig/ig_object.h"

typedef igU8 u8;

extern "C" {
extern u8 lbl_80239C18[];
}

extern "C" void fn_800B070C() {
    igObject** p = (igObject**)(lbl_80239C18 + 0xFC);
    for (int i = 0; i < 12; i++) {
        igObject* o = p[i];
        if (o) {
            o->_refCount--;
            if ((o->_refCount & 0x7FFFFF) == 0)
                fn_800590E4(o);
        }
    }
}
