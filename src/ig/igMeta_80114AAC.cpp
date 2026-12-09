// Engine unit .text 0x80114AAC..0x80114BD8: getMetaObject of a class
// (retail fn_80114AAC, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_802408F8;
extern "C" void fn_80136478(igMetaObject**);
extern "C" igU32 fn_80101188();
extern "C" igMetaObject* fn_80114BD8();
extern "C" char lbl_80218D88[];
extern "C" void fn_801148A4();
extern "C" void fn_80114C24();
extern "C" void fn_80114E78();
extern "C" void fn_80125230();
extern "C" char lbl_80218D70[];

extern "C" void fn_80114AAC(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80125230();
    fn_80057240(&v[0], 0, &lbl_802408F8, fn_80136478, fn_80101188, fn_80114BD8, lbl_80218D88, 0x40,
                (void*)fn_801148A4, (void*)0, (void*)fn_80114C24, (void*)fn_80114E78, (void*)lbl_80218D70);
    IG_META_RETURN(v, out)
}
