// Engine unit .text 0x8006E5EC..0x8006E710: getMetaObject of a class
// (retail igSymbolTable_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_80233B50;
extern "C" void fn_80058D54(igMetaObject**);
extern "C" igU32 fn_80010750();
extern "C" igMetaObject* fn_8006E710();
extern "C" char lbl_801FCC38[];
extern "C" void fn_8006E46C();
extern "C" void fn_8006E75C();
extern "C" char lbl_801FCC28[];

extern "C" void igSymbolTable_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80028178();
    fn_80057240(&v[0], 0, &lbl_80233B50, fn_80058D54, fn_80010750, fn_8006E710, lbl_801FCC38, 0x2C,
                (void*)fn_8006E46C, (void*)0, (void*)fn_8006E75C, (void*)0, (void*)lbl_801FCC28);
    IG_META_RETURN(v, out)
}
