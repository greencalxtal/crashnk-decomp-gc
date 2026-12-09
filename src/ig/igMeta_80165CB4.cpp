// Engine unit .text 0x80165CB4..0x80165DD0: getMetaObject of a class
// (retail fn_80165CB4, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_802428E8;
extern "C" void igDependencyOrderedList_getMetaObject(igMetaObject**);
extern "C" igU32 fn_80147C4C();
extern "C" igMetaObject* fn_80165DD0();
extern "C" char lbl_80224450[];
extern "C" void fn_80165AFC();
extern "C" void fn_801688C4();
extern "C" char lbl_80224448[];

extern "C" void fn_80165CB4(igMetaObject** out) {
    igMetaObject* v[2];
    fn_801688C4();
    fn_80057240(&v[0], 0, &lbl_802428E8, igDependencyOrderedList_getMetaObject, fn_80147C4C, fn_80165DD0, lbl_80224450, 0x1C,
                (void*)fn_80165AFC, (void*)0, (void*)0, (void*)0, (void*)lbl_80224448);
    IG_META_RETURN(v, out)
}
