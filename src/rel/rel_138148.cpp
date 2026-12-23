// REL unit .text 0x138148..0x138238: linear heap, creation from a parent heap
// and its Init override.
#include "rel/block_heap.h"

extern "C" {
extern char lbl_1_data_18C38[];
void fn_1_136D48(Heap* self, void* mem, u32 size, u32 flag);

Heap* fn_1_138148(Heap* parent, u32 size) {
    Heap* heap = (Heap*)parent->Alloc(sizeof(Heap));
    if (heap != 0) {
        fn_1_136B4C(heap, parent);
        *(void**)heap = lbl_1_data_18C38;
        heap->mUsed = heap->mCount = 0;
        heap->mPeakUsed = 0;
        heap->mPeakCount = 0;
        heap->f2C = 0;
        heap->mFirst = 0;
        heap->f34 = 0;
    }
    heap->Init(parent->Alloc(size), size, 1);
    return heap;
}

void fn_1_13820C(Heap* self, void* mem, u32 size, u32 flag) {
    self->mUsed = self->mCount = 0;
    fn_1_136D48(self, mem, size, flag);
}
}
