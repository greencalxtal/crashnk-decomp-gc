// Engine unit .text 0x8003BBD8..0x8003BCFC: getMetaObject of a class
// (retail igGamecubeFile_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_80233000;
extern "C" void igFile_getMetaObject(igMetaObject**);
extern "C" igU32 fn_8003BCFC();
extern "C" igMetaObject* fn_80039B68();
extern "C" char lbl_801F6348[];
extern "C" void fn_8003BA18();
extern "C" void fn_8003BD0C();
extern "C" char lbl_801F6340[];

extern "C" void igGamecubeFile_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80028178();
    fn_80057240(&v[0], 0, &lbl_80233000, igFile_getMetaObject, fn_8003BCFC, fn_80039B68, lbl_801F6348, 0x84,
                (void*)fn_8003BA18, (void*)0, (void*)fn_8003BD0C, (void*)0, (void*)lbl_801F6340);
    IG_META_RETURN(v, out)
}
