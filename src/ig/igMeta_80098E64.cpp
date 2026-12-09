// Engine unit .text 0x80098E64..0x80098F88: getMetaObject of a class
// (retail igTextureCubeAttr_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_802396E8;
extern "C" void igTextureAttr_getMetaObject(igMetaObject**);
extern "C" igU32 fn_80098FD4();
extern "C" igMetaObject* fn_80098F88();
extern "C" char lbl_802037D0[];
extern "C" void fn_80098C64();
extern "C" void fn_80098FE4();
extern "C" void fn_80088EC4();
extern "C" char lbl_802037C8[];

extern "C" void igTextureCubeAttr_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80088EC4();
    fn_80057240(&v[0], 0, &lbl_802396E8, igTextureAttr_getMetaObject, fn_80098FD4, fn_80098F88, lbl_802037D0, 0x68,
                (void*)fn_80098C64, (void*)0, (void*)fn_80098FE4, (void*)0, (void*)lbl_802037C8);
    IG_META_RETURN(v, out)
}
