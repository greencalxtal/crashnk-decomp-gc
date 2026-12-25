// ig unit .text 0x8004D070-0x8004D0C0: releases the object at lbl_80233488 and clears the global.
#include "ig/ig_object.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))
#define RELEASE(p) do { void* _r = (void*)(p); if (_r && !((FLD(igU32, _r, 4) -= 1) & 0x7FFFFF)) fn_800590E4((igObject*)_r); } while (0)

extern "C" void fn_800590E4(igObject* object);
extern "C" void* lbl_80233488;

extern "C" void fn_8004D070() {
    void* r = lbl_80233488; // retail has no null test here
    if (!((FLD(igU32, r, 4) -= 1) & 0x7FFFFF))
        fn_800590E4((igObject*)r);
    lbl_80233488 = 0;
}
