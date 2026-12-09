// Engine unit .text 0x8012FF50..0x8013006C: getMetaObject of a class
// (retail igTimeTransform1_5_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_80242120;
extern "C" void igTimeTransform_getMetaObject(igMetaObject**);
extern "C" igU32 fn_801300B8();
extern "C" igMetaObject* fn_8013006C();
extern "C" char lbl_8021CFF8[];
extern "C" void fn_8012FD50();
extern "C" void fn_80125230();
extern "C" void fn_801300C8();

extern "C" void igTimeTransform1_5_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80125230();
    fn_80057240(&v[0], 0, &lbl_80242120, igTimeTransform_getMetaObject, fn_801300B8, fn_8013006C, lbl_8021CFF8, 0x40,
                (void*)fn_8012FD50, (void*)0, (void*)fn_801300C8, (void*)0, (void*)0);
    IG_META_RETURN(v, out)
}
