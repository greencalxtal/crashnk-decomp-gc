// Engine unit .text 0x80038380..0x8003849C: getMetaObject of a class
// (retail fn_80038380, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_80232F48;
extern "C" void igDirEntry_getMetaObject(igMetaObject**);
extern "C" igU32 fn_800384E8();
extern "C" igMetaObject* fn_8003849C();
extern "C" char lbl_801F5840[];
extern "C" void fn_800381C4();
extern "C" void fn_800384F8();

extern "C" void fn_80038380(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80028178();
    fn_80057240(&v[0], 0, &lbl_80232F48, igDirEntry_getMetaObject, fn_800384E8, fn_8003849C, lbl_801F5840, 0x2C,
                (void*)fn_800381C4, (void*)0, (void*)fn_800384F8, (void*)0, (void*)0);
    IG_META_RETURN(v, out)
}
