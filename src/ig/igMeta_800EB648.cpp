// Engine unit .text 0x800EB648..0x800EB76C: getMetaObject of a class
// (retail igActor_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_8023E1C8;
extern "C" void igGroup_getMetaObject(igMetaObject**);
extern "C" igU32 fn_800EB7B8();
extern "C" igMetaObject* fn_800EB76C();
extern "C" char lbl_802132C4[];
extern "C" void fn_800EB340();
extern "C" void fn_800EB7C8();
extern "C" void fn_80125230();
extern "C" char lbl_802132B0[];

extern "C" void igActor_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80125230();
    fn_80057240(&v[0], 0, &lbl_8023E1C8, igGroup_getMetaObject, fn_800EB7B8, fn_800EB76C, lbl_802132C4, 0x100,
                (void*)fn_800EB340, (void*)0, (void*)fn_800EB7C8, (void*)0, (void*)lbl_802132B0);
    IG_META_RETURN(v, out)
}
