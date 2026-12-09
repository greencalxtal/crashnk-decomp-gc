// Engine unit .text 0x80116CB0..0x80116DD4: getMetaObject of a class
// (retail igLightSet_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_80240940;
extern "C" void igNode_getMetaObject(igMetaObject**);
extern "C" igU32 fn_800FBA78();
extern "C" igMetaObject* fn_80116DD4();
extern "C" char lbl_80218F48[];
extern "C" void fn_80116AF0();
extern "C" void fn_80116E20();
extern "C" void fn_80125230();
extern "C" char lbl_80218F40[];

extern "C" void igLightSet_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80125230();
    fn_80057240(&v[0], 0, &lbl_80240940, igNode_getMetaObject, fn_800FBA78, fn_80116DD4, lbl_80218F48, 0x20,
                (void*)fn_80116AF0, (void*)0, (void*)fn_80116E20, (void*)0, (void*)lbl_80218F40);
    IG_META_RETURN(v, out)
}
