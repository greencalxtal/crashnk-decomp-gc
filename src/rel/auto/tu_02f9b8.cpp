// REL unit .text 0x2F9B8..0x2FF50: fn_1_2F9B8 writes self+0xC plus one and
// self+0x10 (4 bits each), a global word (32 bits), a "self+0x14 != -1" flag
// and, when set, self+0x14 (32 bits).
//
// EQUIVALENT: see include/rel/bitwriter.h.

#include "rel/bitwriter.h"

typedef unsigned char u8;
typedef unsigned int u32;

#define W(p, o) (*(u32*)((u8*)(p) + (o)))

extern "C" void* lbl_1_bss_84C0;

extern "C" void fn_1_2F9B8(void* self, BitWriter* bs) {
    write_bits(bs, W(self, 0xC) + 1, 4);
    write_bits(bs, W(self, 0x10), 4);
    write_bits(bs, W(*(void**)((u8*)lbl_1_bss_84C0 + 0x4), 0xC), 32);
    int has = W(self, 0x14) != 0xFFFFFFFF;
    write_flag(bs, has);
    if (has)
        write_bits(bs, W(self, 0x14), 32);
}
