// REL unit .text 0x1F6E88..0x1F6EE4: releases the global handle at
// lbl_1_bss_59A78 (refcount in the low 23 bits of +4, destroyed through
// fn_800590E4) and returns 1. Near variant of fn_1_1DCFE8 (rel_1dcfe8),
// which returns nothing.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#include "rel/twins.h"

extern "C" TwinRefObj* lbl_1_bss_59A78;
extern "C" void fn_800590E4(TwinRefObj* o);

extern "C" int fn_1_1F6E88(void) {
    TwinRefObj* p = lbl_1_bss_59A78;
    if (p != 0) {
        p->refs--;
        if ((p->refs & 0x7FFFFF) == 0) fn_800590E4(p);
        lbl_1_bss_59A78 = 0;
    }
    return 1;
}
