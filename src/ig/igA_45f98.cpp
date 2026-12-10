// Engine unit .text 0x80045F98..0x8004606C: grow the array of a vector-like
// object to a capacity greater than n (1 function). Retail name unknown; it
// keeps its fn_ symbol.
// Flags: cflags_engine in configure.py (GC/2.7).
#include "ig/ig_object.h"

extern "C" igU32 fn_8004B34C(void* data);
extern "C" void* fn_8005A728(void* self, void* old, igU32 bytes);
extern "C" void* memset(void*, int, unsigned long);

struct Vec {
    igU8 pad0[8];
    igU32* data;  // 0x08
    igU32 count;  // 0x0C

    igS32 capacity() { return !data ? 0 : (igS32)(fn_8004B34C(data) >> 2); }
};

extern "C" void fn_80045F98(Vec* self, igS32 n) {
    if (n < self->capacity())
        return;
    igS32 count = self->capacity();
    igS32 newcap = count;
    if (newcap == 0)
        newcap = 4;
    while (newcap <= n) {
        if (newcap < 512)
            newcap <<= 1;
        else
            newcap += 512;
    }
    self->data = (igU32*)fn_8005A728(self, self->data, newcap << 2);
    memset((void*)((count << 2) + (igU32)self->data), 0, (newcap - count) << 2);
}
