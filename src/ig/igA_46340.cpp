// Engine unit .text 0x80046340..0x800463C4: append one element to a
// vector-like object (1 function). Retail name unknown; it keeps its fn_
// symbol.
// Flags: cflags_engine in configure.py (GC/2.7).
#include "ig/ig_object.h"

extern "C" igU32 fn_8004B34C(void* data);
extern "C" void fn_80045F98(void* self, igS32 n);

struct Vec {
    igU8 pad0[8];
    igU32* data;  // 0x08
    igU32 count;  // 0x0C
};

extern "C" void fn_80046340(Vec* self, igU32 value) {
    igS32 count = (igS32)self->count;
    igS32 cap = !self->data ? 0 : (igS32)(fn_8004B34C(self->data) >> 2);
    if (count >= cap)
        fn_80045F98(self, count);
    self->data[self->count] = value;
    self->count++;
}
