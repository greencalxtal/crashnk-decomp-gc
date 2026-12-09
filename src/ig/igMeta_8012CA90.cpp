// Engine unit .text 0x8012CA90..0x8012CBB4: getMetaObject of a class
// (retail igSorter_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_80241FF8;
extern "C" void fn_80058D54(igMetaObject**);
extern "C" igU32 fn_80010750();
extern "C" igMetaObject* fn_8012CBB4();
extern "C" char lbl_8021C198[];
extern "C" void fn_8012C48C();
extern "C" void fn_8012CC00();
extern "C" void fn_80125230();
extern "C" char lbl_8021C170[];

extern "C" void igSorter_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80125230();
    fn_80057240(&v[0], 0, &lbl_80241FF8, fn_80058D54, fn_80010750, fn_8012CBB4, lbl_8021C198, 0x84,
                (void*)fn_8012C48C, (void*)0, (void*)fn_8012CC00, (void*)0, (void*)lbl_8021C170);
    IG_META_RETURN(v, out)
}
