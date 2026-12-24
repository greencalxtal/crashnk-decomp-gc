// REL unit .text 0x136EE0..0x137050: the 0x10 flag bit at +0x18 and the table
// of four protected ranges (12-byte entries: used, addr, size) at lbl_1_data_18B80.
#include "rel/block_heap.h"

extern "C" {
void OSProtectRange(u32 chan, void* addr, u32 nBytes, u32 control);

struct ProtEntry {
    u8 used;     // 0x00
    u8 pad[3];
    void* addr;  // 0x04
    u32 size;    // 0x08
};
extern ProtEntry lbl_1_data_18B80[4];

void fn_1_136EE0(Heap* self) {
    *((u8*)self + 0x18) |= 0x10;
}

void fn_1_136EF4(Heap* self) {
    *((u8*)self + 0x18) &= ~0x10;
}

u32 fn_1_136F08(Heap* self) {
    return (*((u8*)self + 0x18) >> 4) & 1;
}

// r3 is overwritten before it is read: the first argument is a dummy.
s32 fn_1_136F20(u32 unused, void* addr, u32 nBytes, u32 ctl) {
    for (s32 i = 0; i < 4; i++) {
        ProtEntry* e = &lbl_1_data_18B80[i];
        if (e->used == 0) {
            OSProtectRange(i, addr, nBytes, ctl & 3);
            e->addr = addr;
            e->size = nBytes;
            e->used = 1;
            return 1;
        }
    }
    return 0;
}

void fn_1_136FD8(u32 unused, void* addr, u32 nBytes) {
    for (s32 i = 0; i < 4; i++) {
        ProtEntry* e = &lbl_1_data_18B80[i];
        if (e->addr == addr && e->size == nBytes) {
            OSProtectRange(i, addr, nBytes, 3);
            e->used = 0;
            return;
        }
    }
}
}
