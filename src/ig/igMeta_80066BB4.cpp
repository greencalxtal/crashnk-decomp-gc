// Engine unit .text 0x80066BB4..0x80066CD4: getMetaObject of a class
// (retail fn_80066BB4, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_802339E8;
extern "C" void igMetaField_getMetaObject(igMetaObject**);
extern "C" igU32 fn_8001F6B0();
extern "C" igMetaObject* fn_80066CD4();
extern "C" char lbl_801FC008[];
extern "C" void fn_80066AD0();
extern "C" void fn_80066A18();
extern "C" char lbl_801FC000[];

extern "C" void fn_80066BB4(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80057240(&v[0], 0, &lbl_802339E8, igMetaField_getMetaObject, fn_8001F6B0, fn_80066CD4, lbl_801FC008, 0x34,
                (void*)fn_80066AD0, (void*)fn_80066A18, (void*)0, (void*)0, (void*)lbl_801FC000);
    IG_META_RETURN(v, out)
}
