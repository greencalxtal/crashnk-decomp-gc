// Engine unit .text 0x80109600..0x80109724: getMetaObject of a class
// (retail igCompressedTransformSequence1_5Data_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_8023F8E8;
extern "C" void fn_80058D54(igMetaObject**);
extern "C" igU32 fn_80010750();
extern "C" igMetaObject* fn_80109724();
extern "C" char lbl_80217B78[];
extern "C" void fn_80109480();
extern "C" void fn_80109770();
extern "C" void fn_80125230();
extern "C" char lbl_80217B70[];

extern "C" void igCompressedTransformSequence1_5Data_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80125230();
    fn_80057240(&v[0], 0, &lbl_8023F8E8, fn_80058D54, fn_80010750, fn_80109724, lbl_80217B78, 0x30,
                (void*)fn_80109480, (void*)0, (void*)fn_80109770, (void*)0, (void*)lbl_80217B70);
    IG_META_RETURN(v, out)
}
