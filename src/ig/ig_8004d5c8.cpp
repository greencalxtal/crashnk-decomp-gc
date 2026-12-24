// ig unit .text 0x8004D5C8-0x8004D628: reads one signed byte from the buffer, or -1 at the end.
#include "ig/ig_object.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))
#define VFN(p, off) (*(void**)(*(igU8**)(p) + (off)))
#define RELEASE(p) do { void* _r = (void*)(p); if (_r && !((FLD(igU32, _r, 4) -= 1) & 0x7FFFFF)) fn_800590E4((igObject*)_r); } while (0)

extern "C" igS32 fn_8004D5C8(void* self) {
    if (FLD(igU8, self, 0x2C) == 0)
        return -1;
    igS32 pos = FLD(igS32, self, 0x38);
    if (FLD(igS32, self, 0x34) - pos < 1)
        return -1;
    igS8 c = (igS8)FLD(igU8, FLD(igU8*, self, 0x30), pos);
    FLD(igS32, self, 0x38) = pos + 1;
    return c;
}
