// Engine unit .text 0x80125394..0x801254A8: getMetaObject of a class
// (retail igShader2_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_80241B88;
extern "C" void igGroup_getMetaObject(igMetaObject**);
extern "C" igU32 fn_800EB7B8();
extern "C" igMetaObject* fn_801254A8();
extern "C" char lbl_8021B0A8[];
extern "C" void fn_80125230();
extern "C" void fn_801254F4();

extern "C" void igShader2_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80125230();
    fn_80057240(&v[0], 1, &lbl_80241B88, igGroup_getMetaObject, fn_800EB7B8, fn_801254A8, lbl_8021B0A8, 0x24,
                (void*)0, (void*)0, (void*)fn_801254F4, (void*)0, (void*)0);
    IG_META_RETURN(v, out)
}
