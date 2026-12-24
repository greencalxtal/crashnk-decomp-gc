// main_rel unit .text 0x668A8-0x668F0
// fn_1_668A8: calls fn_1_645F8 with the caller's r4 passed through unchanged
// (retail does not set r4 before the call), then sets the timer words at
// +0x244/+0x248 and clears the flag bytes at +0x24C/+0x24D.
//
// EQUIVALENT candidate: same calls, stores and order as retail.

#include "rel/drv_64170.h"

#define WORD(p, o) (*(u32*)((u8*)(p) + (o)))
#define BYTE(p, o) (*(u8*)((u8*)(p) + (o)))

extern "C" {
void fn_1_645F8(Drv* self, int arg);
}

extern "C" void fn_1_668A8(Drv* self, int arg) {
    fn_1_645F8(self, arg);
    WORD(self, 0x244) = 0xBB8;
    WORD(self, 0x248) = 0x3C;
    BYTE(self, 0x24C) = 0;
    BYTE(self, 0x24D) = 0;
}
