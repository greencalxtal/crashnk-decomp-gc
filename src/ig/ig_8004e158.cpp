// ig unit .text 0x8004E158-0x8004E1B8: sets the global at lbl_802334E8 to self, releasing the old value unless it is self.
#include "ig/ig_object.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))
#define VFN(p, off) (*(void**)(*(igU8**)(p) + (off)))
#define RELEASE(p) do { void* _r = (void*)(p); if (_r && !((FLD(igU32, _r, 4) -= 1) & 0x7FFFFF)) fn_800590E4((igObject*)_r); } while (0)

extern "C" void* lbl_802334E8;

extern "C" void fn_8004E158(void* self) {
    void* old = lbl_802334E8;
    if (old && old != self)
        RELEASE(old);
    lbl_802334E8 = self;
}
