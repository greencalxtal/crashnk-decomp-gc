// REL unit .text 0x137FB8..0x138060: walks the blocks of the free-list heap
// under its lock (whatever retail did per block is compiled out).
#include "rel/block_heap.h"

extern "C" void fn_1_137FB8(Heap* self) {
    if (self->mMem != 0) {
        self->Lock();
        Block* p = (Block*)self->mMem;
        Block* b = (Block*)(((u32)self->mMem + 3) & ~3);
        s32 end = self->End();
        while ((s32)(p = b) < end) {
            b = p->Next();
        }
        self->Unlock();
    }
}
