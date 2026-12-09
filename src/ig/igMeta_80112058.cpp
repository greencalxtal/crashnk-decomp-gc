// Engine unit .text 0x80112058..0x80112184: getMetaObject of a class
// (retail fn_80112058, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_802408A8;
extern "C" void igAttrSet_getMetaObject(igMetaObject**);
extern "C" igU32 fn_800FA9A8();
extern "C" igMetaObject* fn_80112184();
extern "C" char lbl_802186C8[];
extern "C" void fn_80111DE8();
extern "C" void fn_801121D0();
extern "C" void fn_80112318();
extern "C" void fn_80125230();
extern "C" char lbl_802186C0[];

extern "C" void fn_80112058(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80125230();
    fn_80057240(&v[0], 0, &lbl_802408A8, igAttrSet_getMetaObject, fn_800FA9A8, fn_80112184, lbl_802186C8, 0x2C,
                (void*)fn_80111DE8, (void*)0, (void*)fn_801121D0, (void*)fn_80112318, (void*)lbl_802186C0);
    IG_META_RETURN(v, out)
}
