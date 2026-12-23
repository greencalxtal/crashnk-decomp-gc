// REL unit .text 0x17BF80..0x17C19C: releases the handles of a scene-object record
// (vtable 8021D440 block at +0x38..+0x60, then 8021D328 block at +0x8..+0x14), and frees
// it when the flag is positive (signed halfword test).
//
// EQUIVALENT, not matching: same release order as retail; register allocation differs.
#include "rel/meta_getter.h"

extern "C" {
extern char lbl_8021D440[];
extern char lbl_8021D328[];
}

extern "C" void fn_1_17BF80(void* p, s32 flag) {
    if (!p) return;
    setVt(p, lbl_8021D440);
    relAt(p, 0x60);
    relAt(p, 0x44);
    relAt(p, 0x40);
    relAt(p, 0x3C);
    relAt(p, 0x38);
    setVt(p, lbl_8021D328);
    relAt(p, 0x14);
    relAt(p, 0x10);
    relAt(p, 0xC);
    relAt(p, 0x8);
    if ((s16)flag > 0) __dl__8igObjectFPv(p);
}
