// ig unit .text 0x8004E2A4-0x8004E344: clears self out of the list at lbl_802334F0 (vt 0x68 true) or lbl_802334EC.
#include "ig/ig_object.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))
#define VFN(p, off) (*(void**)(*(igU8**)(p) + (off)))
#define RELEASE(p) do { void* _r = (void*)(p); if (_r && !((FLD(igU32, _r, 4) -= 1) & 0x7FFFFF)) fn_800590E4((igObject*)_r); } while (0)

extern "C" igS32 fn_8004F844(void* pool, void* item);
extern "C" void* lbl_802334EC;
extern "C" void* lbl_802334F0;

extern "C" void fn_8004E2A4(void* self) {
    igU8 kind = ((igU8 (*)(void*))VFN(self, 0x68))(self);
    void* list = kind ? lbl_802334F0 : lbl_802334EC;
    igS32 idx = fn_8004F844(list, self);
    if (idx >= 0)
        FLD(void**, list, 0)[idx] = 0;
}
