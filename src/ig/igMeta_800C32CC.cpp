// Engine unit .text 0x800C32CC..0x800C33F0: getMetaObject of a class
// (retail igGamecubeVisualContext_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_8023A728;
extern "C" void igVisualContext_getMetaObject(igMetaObject**);
extern "C" igU32 fn_800C343C();
extern "C" igMetaObject* fn_800C33F0();
extern "C" char lbl_8020B014[];
extern "C" void fn_800C2D68();
extern "C" void fn_800C344C();
extern "C" void fn_800C7D3C();
extern "C" char lbl_8020B000[];

extern "C" void igGamecubeVisualContext_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_800C7D3C();
    fn_80057240(&v[0], 0, &lbl_8023A728, igVisualContext_getMetaObject, fn_800C343C, fn_800C33F0, lbl_8020B014, 0x6B0,
                (void*)fn_800C2D68, (void*)0, (void*)fn_800C344C, (void*)0, (void*)lbl_8020B000);
    IG_META_RETURN(v, out)
}
