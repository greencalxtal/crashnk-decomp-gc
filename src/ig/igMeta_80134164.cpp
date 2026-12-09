// Engine unit .text 0x80134164..0x80134290: getMetaObject of a class
// (retail fn_80134164, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_80242268;
extern "C" void igTransformSequence_getMetaObject(igMetaObject**);
extern "C" igU32 fn_801342DC();
extern "C" igMetaObject* fn_80134290();
extern "C" char lbl_8021D560[];
extern "C" void fn_80133E74();
extern "C" void fn_801342EC();
extern "C" void fn_801345A8();
extern "C" void fn_80125230();
extern "C" char lbl_8021D550[];

extern "C" void fn_80134164(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80125230();
    fn_80057240(&v[0], 0, &lbl_80242268, igTransformSequence_getMetaObject, fn_801342DC, fn_80134290, lbl_8021D560, 0x68,
                (void*)fn_80133E74, (void*)0, (void*)fn_801342EC, (void*)fn_801345A8, (void*)lbl_8021D550);
    IG_META_RETURN(v, out)
}
