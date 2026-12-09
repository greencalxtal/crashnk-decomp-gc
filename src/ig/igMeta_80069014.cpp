// Engine unit .text 0x80069014..0x80069138: getMetaObject of a class
// (retail igStringArrayMetaField_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_80233A40;
extern "C" void fn_8006A1F4(igMetaObject**);
extern "C" igU32 fn_80069184();
extern "C" igMetaObject* fn_80069138();
extern "C" char lbl_801FC500[];
extern "C" void fn_80068F08();
extern "C" void fn_80069194();
extern "C" char lbl_801FC4F8[];

extern "C" void igStringArrayMetaField_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80028178();
    fn_80057240(&v[0], 0, &lbl_80233A40, fn_8006A1F4, fn_80069184, fn_80069138, lbl_801FC500, 0x40,
                (void*)fn_80068F08, (void*)0, (void*)fn_80069194, (void*)0, (void*)lbl_801FC4F8);
    IG_META_RETURN(v, out)
}
