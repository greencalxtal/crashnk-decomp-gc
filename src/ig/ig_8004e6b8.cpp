// ig unit .text 0x8004E6B8-0x8004E6E4: virtual slot 0xB4 of self.
#include "ig/ig_object.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))
#define VFN(p, off) (*(void**)(*(igU8**)(p) + (off)))
#define RELEASE(p) do { void* _r = (void*)(p); if (_r && !((FLD(igU32, _r, 4) -= 1) & 0x7FFFFF)) fn_800590E4((igObject*)_r); } while (0)

extern "C" igS32 fn_8004E6B8(void* self) {
    return ((igS32 (*)(void*))VFN(self, 0xB4))(self);
}
