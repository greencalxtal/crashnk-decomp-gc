// Engine unit .text 0x80126980..0x80126AAC: getMetaObject of a class
// (retail fn_80126980, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_80241BD0;
extern "C" void igInfo_getMetaObject(igMetaObject**);
extern "C" igU32 fn_80058064();
extern "C" igMetaObject* fn_80126AAC();
extern "C" char lbl_8021B508[];
extern "C" void fn_8012682C();
extern "C" void fn_80126AF8();
extern "C" void fn_80126BD0();
extern "C" void fn_80125230();
extern "C" char lbl_8021B500[];

extern "C" void fn_80126980(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80125230();
    fn_80057240(&v[0], 0, &lbl_80241BD0, igInfo_getMetaObject, fn_80058064, fn_80126AAC, lbl_8021B508, 0x18,
                (void*)fn_8012682C, (void*)0, (void*)fn_80126AF8, (void*)fn_80126BD0, (void*)lbl_8021B500);
    IG_META_RETURN(v, out)
}
