// REL unit .text 0x1389A0..0x1389C8: element count of the +0x20 list times the
// element size at +0x28.
#include "rel/block_heap.h"

extern "C" {
u32 fn_1_1389A0(Heap* self) {
    u32 total = 0;
    for (BlockLink* n = HEAP_LIST(self, 0x20); n != 0; n = n->next)
        total += (u32)self->mPeakCount;
    return total;
}
}
