// REL unit .text 0x1371FC..0x137248: marks the block at addr (rounded up to 4)
// as a free block of the remaining size, then calls fn_1_136D48 with the same args.
#include "rel/block_heap.h"

extern "C" {
void fn_1_136D48(Heap* self, void* mem, u32 size, u32 flag);

void fn_1_1371FC(Heap* self, void* addr, u32 size, u32 flag) {
    u8* start = (u8*)(((u32)addr + 3) & ~3u);
    ((Block*)start)->SetFree((u32)addr + size - (u32)start);
    fn_1_136D48(self, addr, size, flag);
}
}
