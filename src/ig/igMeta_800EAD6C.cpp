// Engine unit .text 0x800EAD6C..0x800EAE90: getMetaObject of a class
// (retail igActorInfo_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_8023E1A8;
extern "C" void igInfo_getMetaObject(igMetaObject**);
extern "C" igU32 fn_80058064();
extern "C" igMetaObject* fn_800EAE90();
extern "C" char lbl_80213098[];
extern "C" void fn_800EAB48();
extern "C" void fn_800EAEDC();
extern "C" void fn_80125230();
extern "C" char lbl_80213080[];

extern "C" void igActorInfo_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80125230();
    fn_80057240(&v[0], 0, &lbl_8023E1A8, igInfo_getMetaObject, fn_80058064, fn_800EAE90, lbl_80213098, 0x28,
                (void*)fn_800EAB48, (void*)0, (void*)fn_800EAEDC, (void*)0, (void*)lbl_80213080);
    IG_META_RETURN(v, out)
}
