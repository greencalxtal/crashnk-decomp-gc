// Engine unit .text 0x800AFAC0..0x800AFBDC: getMetaObject of a class
// (retail igVectorBlending_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_80239C00;
extern "C" void fn_80058D54(igMetaObject**);
extern "C" igU32 fn_80010750();
extern "C" igMetaObject* fn_800AFBDC();
extern "C" char lbl_802081C8[];
extern "C" void fn_800AFA30();
extern "C" void fn_800A6634();
extern "C" void fn_800AFC28();

extern "C" void igVectorBlending_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_800A6634();
    fn_80057240(&v[0], 0, &lbl_80239C00, fn_80058D54, fn_80010750, fn_800AFBDC, lbl_802081C8, 0x8,
                (void*)fn_800AFA30, (void*)0, (void*)0, (void*)fn_800AFC28, (void*)0);
    IG_META_RETURN(v, out)
}
