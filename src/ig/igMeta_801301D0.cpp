// Engine unit .text 0x801301D0..0x801302E4: getMetaObject of a class
// (retail igTimeTransform_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_80242130;
extern "C" void igGroup_getMetaObject(igMetaObject**);
extern "C" igU32 fn_800EB7B8();
extern "C" igMetaObject* fn_801302E4();
extern "C" char lbl_8021D130[];
extern "C" void fn_80125230();
extern "C" void fn_80130330();

extern "C" void igTimeTransform_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80125230();
    fn_80057240(&v[0], 1, &lbl_80242130, igGroup_getMetaObject, fn_800EB7B8, fn_801302E4, lbl_8021D130, 0x30,
                (void*)0, (void*)0, (void*)fn_80130330, (void*)0, (void*)0);
    IG_META_RETURN(v, out)
}
