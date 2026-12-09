// Engine unit .text 0x801345F0..0x8013470C: getMetaObject of a class
// (retail igTransformSequence_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_80242298;
extern "C" void igTransformSource_getMetaObject(igMetaObject**);
extern "C" igU32 fn_800F268C();
extern "C" igMetaObject* fn_8013470C();
extern "C" char lbl_8021D770[];
extern "C" void fn_80134758();
extern "C" void fn_80125230();
extern "C" char lbl_8021D760[];

extern "C" void igTransformSequence_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80125230();
    fn_80057240(&v[0], 1, &lbl_80242298, igTransformSource_getMetaObject, fn_800F268C, fn_8013470C, lbl_8021D770, 0x38,
                (void*)0, (void*)0, (void*)fn_80134758, (void*)0, (void*)lbl_8021D760);
    IG_META_RETURN(v, out)
}
