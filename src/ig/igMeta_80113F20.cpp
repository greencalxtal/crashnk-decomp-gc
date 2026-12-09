// Engine unit .text 0x80113F20..0x80114044: getMetaObject of a class
// (retail igHashedUserInfo_getMetaObject, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_802408E0;
extern "C" void igUserInfo_getMetaObject(igMetaObject**);
extern "C" igU32 fn_80114090();
extern "C" igMetaObject* fn_80114044();
extern "C" char lbl_80218B38[];
extern "C" void fn_80113CB0();
extern "C" void fn_801140A0();
extern "C" void fn_80125230();
extern "C" char lbl_80218B30[];

extern "C" void igHashedUserInfo_getMetaObject(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80125230();
    fn_80057240(&v[0], 0, &lbl_802408E0, igUserInfo_getMetaObject, fn_80114090, fn_80114044, lbl_80218B38, 0x28,
                (void*)fn_80113CB0, (void*)0, (void*)fn_801140A0, (void*)0, (void*)lbl_80218B30);
    IG_META_RETURN(v, out)
}
