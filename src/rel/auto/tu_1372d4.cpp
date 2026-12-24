// REL unit .text 0x1372D4..0x1373F8: heap reset. A nonzero low flag byte frees
// the current block at mMem; otherwise the free list starts at mMem rounded up
// to 4 and spans mSize, under the heap lock when enabled. Also the virtual
// flush through slots 0x6C and 0x20 (fn_1_137398, same as fn_1_138344).
#include "rel/block_heap.h"

extern "C" {
void fn_1_136A8C(void* mem);

void fn_1_1372D4(Heap* self, u32 flag) {
    u8* mem = (u8*)self->mMem;
    if ((u8)flag != 0) {
        self->mMem = 0;
        self->mSize = 0;
        fn_1_136A8C(mem);
        return;
    }
    self->Lock();
    u8* start = (u8*)(((u32)mem + 3) & ~3u);
    ((Block*)start)->SetFree((u32)mem + self->mSize - (u32)start);
    self->mUsed = 0;
    self->mCount = 0;
    self->mFirst = start;
    self->Unlock();
}

void fn_1_137398(Heap* self, void* a) {
    self->v20(a, self->v6C());
}
}
