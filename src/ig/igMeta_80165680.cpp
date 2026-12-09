// Engine unit .text 0x80165680..0x8016579C: getMetaObject of a class
// (retail igInfoManager_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_802428D8;
extern "C" void igNamedObject_getMetaObject(igMetaObject**);
extern "C" igU32 fn_8002A8B0();
extern "C" igMetaObject* fn_8016579C();
extern "C" char lbl_80224348[];
extern "C" void fn_801657E8();
extern "C" void fn_801688C4();
extern "C" char lbl_80224340[];

extern "C" void igInfoManager_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_801688C4();
    fn_80057240(&v[0], 1, &lbl_802428D8, igNamedObject_getMetaObject, fn_8002A8B0, fn_8016579C, lbl_80224348, 0x10,
                (void*)0, (void*)0, (void*)fn_801657E8, (void*)0, (void*)lbl_80224340);
    IG_META_RETURN(v, out)
}
