// ig unit .text 0x8004E088-0x8004E0CC: allocates a + b bytes (fn_80073644).
#include "ig/ig_object.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))
#define VFN(p, off) (*(void**)(*(igU8**)(p) + (off)))
#define RELEASE(p) do { void* _r = (void*)(p); if (_r && !((FLD(igU32, _r, 4) -= 1) & 0x7FFFFF)) fn_800590E4((igObject*)_r); } while (0)

extern "C" void* fn_80073644(igU32 size);

extern "C" void* fn_8004E088(igU32 a, igU32 b) {
    return fn_80073644(a + b);
}
