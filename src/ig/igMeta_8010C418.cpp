// Engine unit .text 0x8010C418..0x8010C534: getMetaObject of a class
// (retail igEnvironmentMapShader2_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_80240328;
extern "C" void igGroup_getMetaObject(igMetaObject**);
extern "C" igU32 fn_800EB7B8();
extern "C" igMetaObject* fn_8010C534();
extern "C" char lbl_80217E74[];
extern "C" void fn_8010C580();
extern "C" void fn_80125230();
extern "C" char lbl_80217E50[];

extern "C" void igEnvironmentMapShader2_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80125230();
    fn_80057240(&v[0], 1, &lbl_80240328, igGroup_getMetaObject, fn_800EB7B8, fn_8010C534, lbl_80217E74, 0x70,
                (void*)0, (void*)0, (void*)fn_8010C580, (void*)0, (void*)lbl_80217E50);
    IG_META_RETURN(v, out)
}
