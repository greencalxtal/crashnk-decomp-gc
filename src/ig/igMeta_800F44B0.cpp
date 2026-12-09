// Engine unit .text 0x800F44B0..0x800F45D4: getMetaObject of a class
// (retail igAnimationState_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_8023EB30;
extern "C" void fn_80058D54(igMetaObject**);
extern "C" igU32 fn_80010750();
extern "C" igMetaObject* fn_800F45D4();
extern "C" char lbl_80214CA0[];
extern "C" void fn_800F4364();
extern "C" void fn_800F4620();
extern "C" void fn_80125230();
extern "C" char lbl_80214C98[];

extern "C" void igAnimationState_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80125230();
    fn_80057240(&v[0], 0, &lbl_8023EB30, fn_80058D54, fn_80010750, fn_800F45D4, lbl_80214CA0, 0x98,
                (void*)fn_800F4364, (void*)0, (void*)fn_800F4620, (void*)0, (void*)lbl_80214C98);
    IG_META_RETURN(v, out)
}
