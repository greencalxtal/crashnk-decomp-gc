// ig unit .text 0x8004E7C4-0x8004E7F8: releases obj when it is set.
#include "ig/ig_object.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))
#define VFN(p, off) (*(void**)(*(igU8**)(p) + (off)))
#define RELEASE(p) do { void* _r = (void*)(p); if (_r && !((FLD(igU32, _r, 4) -= 1) & 0x7FFFFF)) fn_800590E4((igObject*)_r); } while (0)

extern "C" void fn_800590E4(igObject* object);

extern "C" void fn_8004E7C4(void* self, void* obj) {
    RELEASE(obj);
}
