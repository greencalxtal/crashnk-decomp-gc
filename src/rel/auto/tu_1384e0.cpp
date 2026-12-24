// REL unit .text 0x1384E0..0x138600: linear heap resize of the last block.
#include "rel/block_heap.h"

extern "C" {
void* fn_1_1384E0(Heap* self, void* p, s32 size) {
    if (self->IsClosed()) return 0;
    if (size <= 0) return 0;
    if (p == 0) return self->Alloc(size);
    self->Lock();
    if ((s32)p != self->mUsed) {
        self->Unlock();
        return 0;
    }
    if ((u32)self->End() - (u32)p < (u32)size) {
        self->Unlock();
        return 0;
    }
    self->mCount = (s32)p + size;
    self->mUsed = (s32)p;
    self->Unlock();
    return p;
}
}
