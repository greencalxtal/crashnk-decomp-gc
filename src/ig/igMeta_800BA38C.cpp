// Engine unit .text 0x800BA38C..0x800BA4A8: getMetaObject of a class
// (retail igCustomMatrixState_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_8023A2D0;
extern "C" void fn_800C7874(igMetaObject**);
extern "C" igU32 fn_800BA4F4();
extern "C" igMetaObject* fn_800BA4A8();
extern "C" char lbl_80208FD0[];
extern "C" void fn_800BA264();
extern "C" void fn_800C7D3C();
extern "C" void fn_800BA504();

extern "C" void igCustomMatrixState_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_800C7D3C();
    fn_80057240(&v[0], 0, &lbl_8023A2D0, fn_800C7874, fn_800BA4F4, fn_800BA4A8, lbl_80208FD0, 0x4C,
                (void*)fn_800BA264, (void*)0, (void*)fn_800BA504, (void*)0, (void*)0);
    IG_META_RETURN(v, out)
}
