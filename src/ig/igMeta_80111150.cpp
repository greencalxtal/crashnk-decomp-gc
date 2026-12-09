// Engine unit .text 0x80111150..0x80111274: getMetaObject of a class
// (retail igGamecubeEnvironmentMapShader_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_80240880;
extern "C" void igEnvironmentMapShader2_getMetaObject(igMetaObject**);
extern "C" igU32 fn_80111274();
extern "C" igMetaObject* fn_8010CAEC();
extern "C" char lbl_802184DC[];
extern "C" void fn_80110B18();
extern "C" void fn_80111284();
extern "C" void fn_80125230();
extern "C" char lbl_802184C8[];

extern "C" void igGamecubeEnvironmentMapShader_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80125230();
    fn_80057240(&v[0], 0, &lbl_80240880, igEnvironmentMapShader2_getMetaObject, fn_80111274, fn_8010CAEC, lbl_802184DC, 0x88,
                (void*)fn_80110B18, (void*)0, (void*)fn_80111284, (void*)0, (void*)lbl_802184C8);
    IG_META_RETURN(v, out)
}
