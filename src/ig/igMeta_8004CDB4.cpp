// Engine unit .text 0x8004CDB4..0x8004CED0: getMetaObject of a class
// (retail fn_8004CDB4, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_80233468;
extern "C" void igDirEntry_getMetaObject(igMetaObject**);
extern "C" igU32 fn_800384E8();
extern "C" igMetaObject* fn_8004CED0();
extern "C" char lbl_801F8818[];
extern "C" void fn_8004CC98();
extern "C" void fn_8004CF1C();

extern "C" void fn_8004CDB4(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80028178();
    fn_80057240(&v[0], 0, &lbl_80233468, igDirEntry_getMetaObject, fn_800384E8, fn_8004CED0, lbl_801F8818, 0x34,
                (void*)fn_8004CC98, (void*)0, (void*)fn_8004CF1C, (void*)0, (void*)0);
    IG_META_RETURN(v, out)
}
