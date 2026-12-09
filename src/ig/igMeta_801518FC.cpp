// Engine unit .text 0x801518FC..0x80151A18: getMetaObject of a class
// (retail igScrollListComponentController_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_802428A8;
extern "C" void igBoxController_getMetaObject(igMetaObject**);
extern "C" igU32 fn_80151A64();
extern "C" igMetaObject* fn_80151A18();
extern "C" char lbl_802215C0[];
extern "C" void fn_80151848();
extern "C" void fn_8014A2CC();
extern "C" void fn_80151A74();

extern "C" void igScrollListComponentController_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_8014A2CC();
    fn_80057240(&v[0], 0, &lbl_802428A8, igBoxController_getMetaObject, fn_80151A64, fn_80151A18, lbl_802215C0, 0x18,
                (void*)fn_80151848, (void*)0, (void*)fn_80151A74, (void*)0, (void*)0);
    IG_META_RETURN(v, out)
}
