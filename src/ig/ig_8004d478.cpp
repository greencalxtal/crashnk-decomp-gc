// ig unit .text 0x8004D478-0x8004D5C8: copies up to count*size bytes out of the buffer at +0x30 and returns the element count.
#include "ig/ig_object.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))
#define VFN(p, off) (*(void**)(*(igU8**)(p) + (off)))
#define RELEASE(p) do { void* _r = (void*)(p); if (_r && !((FLD(igU32, _r, 4) -= 1) & 0x7FFFFF)) fn_800590E4((igObject*)_r); } while (0)

extern "C" void* memcpy(void*, const void*, unsigned long);

extern "C" igS32 fn_8004D478(void* self, void* dst, igS32 count, igS32 size) {
    if (FLD(igU8, self, 0x2C) == 0)
        return -1;
    igS32 n = count * size;
    igS32 pos = FLD(igS32, self, 0x38);
    igS32 avail = FLD(igS32, self, 0x34) - pos;
    if (n > avail)
        n = avail;
    if (n <= 0)
        return 0;
    memcpy(dst, FLD(igU8*, self, 0x30) + pos, n);
    FLD(igS32, self, 0x38) = pos + n;
    return n / count;
}
