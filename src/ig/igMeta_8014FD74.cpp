// Engine unit .text 0x8014FD74..0x8014FE98: getMetaObject of a class
// (retail igPlainElement_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_80242868;
extern "C" void igGeometryElement_getMetaObject(igMetaObject**);
extern "C" igU32 fn_8014EEBC();
extern "C" igMetaObject* fn_8014FE98();
extern "C" char lbl_80220FE0[];
extern "C" void fn_8014FC08();
extern "C" void fn_8014FEE4();
extern "C" void fn_8014A2CC();
extern "C" char lbl_80220FD8[];

extern "C" void igPlainElement_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_8014A2CC();
    fn_80057240(&v[0], 0, &lbl_80242868, igGeometryElement_getMetaObject, fn_8014EEBC, fn_8014FE98, lbl_80220FE0, 0x30,
                (void*)fn_8014FC08, (void*)0, (void*)fn_8014FEE4, (void*)0, (void*)lbl_80220FD8);
    IG_META_RETURN(v, out)
}
