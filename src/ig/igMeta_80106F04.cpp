// Engine unit .text 0x80106F04..0x80107028: getMetaObject of a class
// (retail igCompiledGraph_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_8023F840;
extern "C" void igGroup_getMetaObject(igMetaObject**);
extern "C" igU32 fn_800EB7B8();
extern "C" igMetaObject* fn_80107028();
extern "C" char lbl_80217194[];
extern "C" void fn_80106A74();
extern "C" void fn_80107074();
extern "C" void fn_80125230();
extern "C" char lbl_80217170[];

extern "C" void igCompiledGraph_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80125230();
    fn_80057240(&v[0], 0, &lbl_8023F840, igGroup_getMetaObject, fn_800EB7B8, fn_80107028, lbl_80217194, 0x5C,
                (void*)fn_80106A74, (void*)0, (void*)fn_80107074, (void*)0, (void*)lbl_80217170);
    IG_META_RETURN(v, out)
}
