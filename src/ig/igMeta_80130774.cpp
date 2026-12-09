// Engine unit .text 0x80130774..0x80130890: getMetaObject of a class
// (retail igTransformRecorder_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_80242140;
extern "C" void igGroup_getMetaObject(igMetaObject**);
extern "C" igU32 fn_800EB7B8();
extern "C" igMetaObject* fn_80130890();
extern "C" char lbl_8021D208[];
extern "C" void fn_80130584();
extern "C" void fn_80125230();
extern "C" void fn_801308DC();

extern "C" void igTransformRecorder_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80125230();
    fn_80057240(&v[0], 0, &lbl_80242140, igGroup_getMetaObject, fn_800EB7B8, fn_80130890, lbl_8021D208, 0xA0,
                (void*)fn_80130584, (void*)0, (void*)fn_801308DC, (void*)0, (void*)0);
    IG_META_RETURN(v, out)
}
