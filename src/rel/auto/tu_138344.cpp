// REL unit .text 0x138344..0x1384D8: a Heap flush through two vtable slots
// (0x6C returns a value, 0x20 takes it), and the aligned linear allocation.
#include "rel/block_heap.h"

extern "C" {
void fn_1_138344(Heap* self, void* a) {
    self->v20(a, self->v6C());
}

void* fn_1_1383A4(Heap* self, s32 size, u32 align) {
    if (self->IsClosed()) return 0;
    s32 bit = 1;
    if (align != 0) {
        bit = -1;
        for (s32 i = 0; i < 32; i++) {
            if ((1u << i) == ((1u << i) & align)) {
                bit = i;
                break;
            }
        }
    }
    if (bit == -1) return 0;
    if (size <= 0) return 0;
    self->Lock();
    u32 mask = align - 1; // align 0 gives mask -1 and p 0, as retail does
    u32 p = ((u32)self->mCount + mask) & ~mask;
    if ((u32)self->End() - p < (u32)size) {
        self->Unlock();
        return 0;
    }
    self->mCount = (s32)(p + size);
    self->mUsed = (s32)p;
    self->Unlock();
    return (void*)p;
}
}
