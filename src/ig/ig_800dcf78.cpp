// ig unit .text 0x800DCF78-0x800DCFD0: releases the object held at +0xC
// (fn_800590E4 when its count drops to zero) and clears the slot.
#include "ig/ig_object.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))

extern "C" void fn_800DCF78(void* self) {
    igObject* held = FLD(igObject*, self, 0xC);
    if (held)
        held->release();
    FLD(igObject*, self, 0xC) = 0;
}
