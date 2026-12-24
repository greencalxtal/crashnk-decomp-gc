// ig unit .text 0x8004D628-0x8004D6FC: moves the cursor at +0x38 (mode 0 absolute, 1 relative, 2 from the end, 3 none).
// Returns 0 when the cursor is inside the buffer, -1 when it is negative or past the end.
#include "ig/ig_object.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))
#define VFN(p, off) (*(void**)(*(igU8**)(p) + (off)))
#define RELEASE(p) do { void* _r = (void*)(p); if (_r && !((FLD(igU32, _r, 4) -= 1) & 0x7FFFFF)) fn_800590E4((igObject*)_r); } while (0)

extern "C" igS32 fn_8004D628(void* self, igS32 value, igS32 mode) {
    if (mode == 1)
        FLD(igS32, self, 0x38) += value;
    else if (mode == 0)
        FLD(igS32, self, 0x38) = value;
    else if (mode == 2)
        FLD(igS32, self, 0x38) = FLD(igS32, self, 0x34) + value;
    igS32 pos = FLD(igS32, self, 0x38);
    if (pos < 0)
        return -1;
    igS32 end = FLD(igS32, self, 0x34);
    igU32 carry = (igU32)end >= (igU32)pos;
    igU32 signEnd = (igU32)end >> 31;
    return (igS32)carry - 1 - (igS32)signEnd;
}
