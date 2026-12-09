// Engine unit .text 0x8008FD64..0x8008FE88: getMetaObject of a class
// (retail igGeometryAttr1_5_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_80239480;
extern "C" void igGeometryAttr_getMetaObject(igMetaObject**);
extern "C" igU32 fn_8008FED4();
extern "C" igMetaObject* fn_8008FE88();
extern "C" char lbl_80200E60[];
extern "C" void fn_8008FB44();
extern "C" void fn_8008FEE4();
extern "C" void fn_80088EC4();
extern "C" char lbl_80200E58[];

extern "C" void igGeometryAttr1_5_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80088EC4();
    fn_80057240(&v[0], 0, &lbl_80239480, igGeometryAttr_getMetaObject, fn_8008FED4, fn_8008FE88, lbl_80200E60, 0x34,
                (void*)fn_8008FB44, (void*)0, (void*)fn_8008FEE4, (void*)0, (void*)lbl_80200E58);
    IG_META_RETURN(v, out)
}
