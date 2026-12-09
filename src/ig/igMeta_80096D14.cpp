// Engine unit .text 0x80096D14..0x80096E30: getMetaObject of a class
// (retail fn_80096D14, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_80239670;
extern "C" void igVisualAttribute_getMetaObject(igMetaObject**);
extern "C" igU32 fn_80086A54();
extern "C" igMetaObject* fn_80096E30();
extern "C" char lbl_80203018[];
extern "C" void fn_80096C64();
extern "C" void fn_80088EC4();
extern "C" void fn_80096E7C();

extern "C" void fn_80096D14(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80088EC4();
    fn_80057240(&v[0], 0, &lbl_80239670, igVisualAttribute_getMetaObject, fn_80086A54, fn_80096E30, lbl_80203018, 0x50,
                (void*)fn_80096C64, (void*)0, (void*)fn_80096E7C, (void*)0, (void*)0);
    IG_META_RETURN(v, out)
}
