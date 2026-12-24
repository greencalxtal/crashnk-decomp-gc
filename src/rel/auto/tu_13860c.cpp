// REL unit .text 0x13860C..0x138624: bytes left in a linear heap.
#include "rel/block_heap.h"

extern "C" {
u32 fn_1_13860C(Heap* self) {
    return (u32)self->End() - (u32)self->mCount;
}
}
