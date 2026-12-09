// Engine unit .text 0x800A0EE8..0x800A1004: getMetaObject of a class
// (retail igInterfaceManager_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_80239910;
extern "C" void fn_80058D54(igMetaObject**);
extern "C" igU32 fn_80010750();
extern "C" igMetaObject* fn_800A1004();
extern "C" char lbl_80205DF0[];
extern "C" void fn_800A1050();
extern "C" void fn_8009EEB0();
extern "C" char lbl_80205DE8[];

extern "C" void igInterfaceManager_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_8009EEB0();
    fn_80057240(&v[0], 1, &lbl_80239910, fn_80058D54, fn_80010750, fn_800A1004, lbl_80205DF0, 0xC,
                (void*)0, (void*)0, (void*)fn_800A1050, (void*)0, (void*)lbl_80205DE8);
    IG_META_RETURN(v, out)
}
