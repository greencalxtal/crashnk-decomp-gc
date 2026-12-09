// Engine unit .text 0x8003CEF4..0x8003D008: getMetaObject of a class
// (retail igGamecubeLongTimer_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_80233048;
extern "C" void igLongTimer_getMetaObject(igMetaObject**);
extern "C" igU32 fn_8003D054();
extern "C" igMetaObject* fn_8003D008();
extern "C" char lbl_801F66F8[];
extern "C" void fn_8003CE4C();

extern "C" void igGamecubeLongTimer_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80028178();
    fn_80057240(&v[0], 0, &lbl_80233048, igLongTimer_getMetaObject, fn_8003D054, fn_8003D008, lbl_801F66F8, 0x28,
                (void*)fn_8003CE4C, (void*)0, (void*)0, (void*)0, (void*)0);
    IG_META_RETURN(v, out)
}
