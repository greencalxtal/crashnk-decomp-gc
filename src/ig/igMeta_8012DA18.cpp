// Engine unit .text 0x8012DA18..0x8012DB34: getMetaObject of a class
// (retail igStringValue_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_80242098;
extern "C" void igPropertyValue_getMetaObject(igMetaObject**);
extern "C" igU32 fn_8012DB80();
extern "C" igMetaObject* fn_8012DB34();
extern "C" char lbl_8021C770[];
extern "C" void fn_8012D928();
extern "C" void fn_80125230();
extern "C" void fn_8012DB90();

extern "C" void igStringValue_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80125230();
    fn_80057240(&v[0], 0, &lbl_80242098, igPropertyValue_getMetaObject, fn_8012DB80, fn_8012DB34, lbl_8021C770, 0xC,
                (void*)fn_8012D928, (void*)0, (void*)fn_8012DB90, (void*)0, (void*)0);
    IG_META_RETURN(v, out)
}
