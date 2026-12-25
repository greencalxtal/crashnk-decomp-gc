// ig unit .text 0x8004E0CC-0x8004E108: calls the hook at lbl_802334DC when it is set, returns 0 otherwise.
#include "ig/ig_object.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))
#define VFN(p, off) (*(void**)(*(igU8**)(p) + (off)))
#define RELEASE(p) do { void* _r = (void*)(p); if (_r && !((FLD(igU32, _r, 4) -= 1) & 0x7FFFFF)) fn_800590E4((igObject*)_r); } while (0)

extern "C" void* lbl_802334DC;

// r3..r5 are forwarded to the hook (retail builds the address in r6)
extern "C" igS32 fn_8004E0CC(void* a, void* b, void* c) {
    if (!lbl_802334DC)
        return 0;
    return ((igS32 (*)(void*, void*, void*))lbl_802334DC)(a, b, c);
}
