// ig unit .text 0x8004E0CC-0x8004E108: calls the hook at lbl_802334DC when it is set, returns 0 otherwise.
#include "ig/ig_object.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))
#define VFN(p, off) (*(void**)(*(igU8**)(p) + (off)))
#define RELEASE(p) do { void* _r = (void*)(p); if (_r && !((FLD(igU32, _r, 4) -= 1) & 0x7FFFFF)) fn_800590E4((igObject*)_r); } while (0)

extern "C" void* lbl_802334DC;

extern "C" igS32 fn_8004E0CC() {
    if (!lbl_802334DC)
        return 0;
    return ((igS32 (*)())lbl_802334DC)();
}
