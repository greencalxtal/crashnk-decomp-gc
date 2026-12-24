// REL unit .text 0x2F504..0x2F960: fn_1_2F504 writes self+0x10 (2 bits),
// self+0x14 and self+0x18 (32 bits each) and the flag byte at self+0x1C.
//
// EQUIVALENT: see include/rel/bitwriter.h.

#include "rel/bitwriter.h"

typedef unsigned char u8;
typedef unsigned int u32;

#define W(p, o) (*(u32*)((u8*)(p) + (o)))

extern "C" void fn_1_2F504(void* self, BitWriter* bs) {
    write_bits(bs, W(self, 0x10), 2);
    write_bits(bs, W(self, 0x14), 32);
    write_bits(bs, W(self, 0x18), 32);
    write_flag(bs, *((u8*)self + 0x1C));
}
