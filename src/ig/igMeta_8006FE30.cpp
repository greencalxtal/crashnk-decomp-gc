// Engine unit .text 0x8006FE30..0x8006FF54: getMetaObject of a class
// (retail fn_8006FE30, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_80233C88;
extern "C" void fn_80058D54(igMetaObject**);
extern "C" igU32 fn_80010750();
extern "C" igMetaObject* fn_8003EEB8();
extern "C" char lbl_801FD064[];
extern "C" void fn_8006FF54();
extern "C" void fn_800700A4();
extern "C" char lbl_801FD058[];

extern "C" void fn_8006FE30(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80028178();
    fn_80057240(&v[0], 1, &lbl_80233C88, fn_80058D54, fn_80010750, fn_8003EEB8, lbl_801FD064, 0x10,
                (void*)0, (void*)0, (void*)fn_8006FF54, (void*)fn_800700A4, (void*)lbl_801FD058);
    IG_META_RETURN(v, out)
}
