// Engine unit .text 0x8012BC78..0x8012BD9C: getMetaObject of a class
// (retail igRenderPackage_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_80241FC8;
extern "C" void fn_80058D54(igMetaObject**);
extern "C" igU32 fn_80010750();
extern "C" igMetaObject* fn_8012BD9C();
extern "C" char lbl_8021BEBC[];
extern "C" void fn_8012BB2C();
extern "C" void fn_8012BDE8();
extern "C" void fn_80125230();
extern "C" char lbl_8021BEB0[];

extern "C" void igRenderPackage_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80125230();
    fn_80057240(&v[0], 0, &lbl_80241FC8, fn_80058D54, fn_80010750, fn_8012BD9C, lbl_8021BEBC, 0x20,
                (void*)fn_8012BB2C, (void*)0, (void*)fn_8012BDE8, (void*)0, (void*)lbl_8021BEB0);
    IG_META_RETURN(v, out)
}
