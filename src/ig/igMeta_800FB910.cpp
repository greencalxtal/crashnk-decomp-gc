// Engine unit .text 0x800FB910..0x800FBA2C: getMetaObject of a class
// (retail igCamera_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_8023F200;
extern "C" void igNode_getMetaObject(igMetaObject**);
extern "C" igU32 fn_800FBA78();
extern "C" igMetaObject* fn_800FBA2C();
extern "C" char lbl_802163C0[];
extern "C" void fn_800FB788();
extern "C" void fn_80125230();
extern "C" void fn_800FBA88();

extern "C" void igCamera_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80125230();
    fn_80057240(&v[0], 0, &lbl_8023F200, igNode_getMetaObject, fn_800FBA78, fn_800FBA2C, lbl_802163C0, 0x38,
                (void*)fn_800FB788, (void*)0, (void*)fn_800FBA88, (void*)0, (void*)0);
    IG_META_RETURN(v, out)
}
