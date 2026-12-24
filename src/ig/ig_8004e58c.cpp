// ig unit .text 0x8004E58C-0x8004E6B8: true when an entry of lbl_802334F0 or lbl_802334EC passes both tests (vt 0x78, then 0x60).
#include "ig/ig_object.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))
#define VFN(p, off) (*(void**)(*(igU8**)(p) + (off)))
#define RELEASE(p) do { void* _r = (void*)(p); if (_r && !((FLD(igU32, _r, 4) -= 1) & 0x7FFFFF)) fn_800590E4((igObject*)_r); } while (0)

extern "C" void* lbl_802334EC;
extern "C" void* lbl_802334F0;

static igU8 scan(void* list) {
    igU8 found = 0;
    igS32 i = FLD(igS32, list, 0x4) - 1;
    while (i >= 0) {
        void* e = FLD(void**, list, 0)[i];
        if (e && ((igU8 (*)(void*))VFN(e, 0x78))(e) && ((igU8 (*)(void*))VFN(e, 0x60))(e))
            found = 1;
        i--;
    }
    return found;
}

extern "C" igU8 fn_8004E58C() {
    igU8 found = scan(lbl_802334F0);
    if (scan(lbl_802334EC))
        found = 1;
    return found;
}
