// Engine unit .text 0x800CC74C..0x800CC870: getMetaObject of a class
// (retail fn_800CC74C, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_8023AB10;
extern "C" void fn_80058D54(igMetaObject**);
extern "C" igU32 fn_80010750();
extern "C" igMetaObject* fn_800BFAA0();
extern "C" char lbl_8020FE20[];
extern "C" void fn_800CC870();
extern "C" void fn_800CCA44();
extern "C" void fn_800C7D3C();
extern "C" char lbl_8020FE18[];

extern "C" void fn_800CC74C(igMetaObject** out) {
    igMetaObject* v[2];
    fn_800C7D3C();
    fn_80057240(&v[0], 1, &lbl_8023AB10, fn_80058D54, fn_80010750, fn_800BFAA0, lbl_8020FE20, 0x5C,
                (void*)0, (void*)0, (void*)fn_800CC870, (void*)fn_800CCA44, (void*)lbl_8020FE18);
    IG_META_RETURN(v, out)
}
