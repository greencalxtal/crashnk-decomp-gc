// Engine unit .text 0x8004861C..0x80048730: getMetaObject of a class
// (retail igLongTimer_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_80233400;
extern "C" void igTimer_getMetaObject(igMetaObject**);
extern "C" igU32 fn_8004877C();
extern "C" igMetaObject* fn_80048730();
extern "C" char lbl_801F8098[];
extern "C" void fn_8004878C();

extern "C" void igLongTimer_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80028178();
    fn_80057240(&v[0], 1, &lbl_80233400, igTimer_getMetaObject, fn_8004877C, fn_80048730, lbl_801F8098, 0x28,
                (void*)0, (void*)0, (void*)fn_8004878C, (void*)0, (void*)0);
    IG_META_RETURN(v, out)
}
