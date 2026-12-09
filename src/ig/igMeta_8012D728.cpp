// Engine unit .text 0x8012D728..0x8012D844: getMetaObject of a class
// (retail igStringKey_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_80242090;
extern "C" void igPropertyKey_getMetaObject(igMetaObject**);
extern "C" igU32 fn_8012D890();
extern "C" igMetaObject* fn_8012D844();
extern "C" char lbl_8021C6F0[];
extern "C" void fn_8012D638();
extern "C" void fn_80125230();
extern "C" void fn_8012D8A0();

extern "C" void igStringKey_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80125230();
    fn_80057240(&v[0], 0, &lbl_80242090, igPropertyKey_getMetaObject, fn_8012D890, fn_8012D844, lbl_8021C6F0, 0xC,
                (void*)fn_8012D638, (void*)0, (void*)fn_8012D8A0, (void*)0, (void*)0);
    IG_META_RETURN(v, out)
}
