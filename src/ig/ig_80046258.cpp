// ig unit .text 0x80046258-0x80046340
// Engine unit (2 functions) of the object vector (data +8, count +0xC):
// release the elements from `first` on, and zero the unused capacity.
#include "ig/ig_object.h"

extern "C" igU32 fn_8004B34C(void* p);

struct Vec {
    igU8 pad0[8];
    igObject** data; // 0x08
    igS32 count;     // 0x0C
};

extern "C" void fn_80046258(Vec* self, igS32 first) {
    for (igS32 i = first; i < self->count; i++)
        self->data[i]->release();
}

extern "C" void fn_800462CC(Vec* self) {
    for (igS32 i = self->count; i < (igS32)(!self->data ? 0 : fn_8004B34C(self->data) >> 2); i++)
        self->data[i] = 0;
}
