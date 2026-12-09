// Engine unit .text 0x80118048..0x80118164: getMetaObject of a class
// (retail igModelViewMatrixBoneSelect_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_80240970;
extern "C" void igGroup_getMetaObject(igMetaObject**);
extern "C" igU32 fn_800EB7B8();
extern "C" igMetaObject* fn_80118164();
extern "C" char lbl_80219288[];
extern "C" void fn_80117E6C();
extern "C" void fn_80125230();
extern "C" void fn_801181B0();

extern "C" void igModelViewMatrixBoneSelect_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80125230();
    fn_80057240(&v[0], 0, &lbl_80240970, igGroup_getMetaObject, fn_800EB7B8, fn_80118164, lbl_80219288, 0x24,
                (void*)fn_80117E6C, (void*)0, (void*)fn_801181B0, (void*)0, (void*)0);
    IG_META_RETURN(v, out)
}
