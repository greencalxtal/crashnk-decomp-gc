// Engine unit .text 0x8008E3C4..0x8008E4D8: getMetaObject of a class
// (retail fn_8008E3C4, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_80239478;
extern "C" void igAttrDefaultManager_getMetaObject(igMetaObject**);
extern "C" igU32 fn_8008D9D8();
extern "C" igMetaObject* fn_8008E4D8();
extern "C" char lbl_80200CF0[];
extern "C" void fn_80088EC4();
extern "C" void fn_8008E328();

extern "C" void fn_8008E3C4(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80088EC4();
    fn_80057240(&v[0], 0, &lbl_80239478, igAttrDefaultManager_getMetaObject, fn_8008D9D8, fn_8008E4D8, lbl_80200CF0, 0x8,
                (void*)fn_8008E328, (void*)0, (void*)0, (void*)0, (void*)0);
    IG_META_RETURN(v, out)
}
