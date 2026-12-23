// REL unit .text 0x1382C4..0x138344: linear heap release / rewind.
#include "rel/block_heap.h"

extern "C" {
void fn_1_136A8C(void* mem); // frees mem from whichever heap holds it

void fn_1_1382C4(Heap* self, bool release) {
    if (release) {
        u8* mem = self->mMem;
        self->mMem = 0;
        self->mSize = 0;
        fn_1_136A8C(mem);
    } else {
        self->Lock();
        self->mCount = (s32)self->mMem;
        self->mUsed = 0;
        self->Unlock();
    }
}
}
