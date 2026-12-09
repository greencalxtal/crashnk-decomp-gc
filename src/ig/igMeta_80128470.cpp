// Engine unit .text 0x80128470..0x8012858C: getMetaObject of a class
// (retail igSkeletonBoneInfo_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_80241C08;
extern "C" void igNamedObject_getMetaObject(igMetaObject**);
extern "C" igU32 fn_8002A8B0();
extern "C" igMetaObject* fn_8012858C();
extern "C" char lbl_8021B8C8[];
extern "C" void fn_80128370();
extern "C" void fn_80125230();
extern "C" void fn_801285D8();

extern "C" void igSkeletonBoneInfo_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80125230();
    fn_80057240(&v[0], 0, &lbl_80241C08, igNamedObject_getMetaObject, fn_8002A8B0, fn_8012858C, lbl_8021B8C8, 0x18,
                (void*)fn_80128370, (void*)0, (void*)fn_801285D8, (void*)0, (void*)0);
    IG_META_RETURN(v, out)
}
