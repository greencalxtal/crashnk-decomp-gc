// Engine unit .text 0x8010E55C..0x8010E688: getMetaObject of a class
// (retail fn_8010E55C, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_80240390;
extern "C" void fn_80101010(igMetaObject**);
extern "C" igU32 fn_801041F8();
extern "C" igMetaObject* fn_8010E688();
extern "C" char lbl_802182EC[];
extern "C" void fn_8010E2F8();
extern "C" void fn_8010E6D4();
extern "C" void fn_8010E8A8();
extern "C" void fn_80125230();
extern "C" char lbl_802182E0[];

extern "C" void fn_8010E55C(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80125230();
    fn_80057240(&v[0], 0, &lbl_80240390, fn_80101010, fn_801041F8, fn_8010E688, lbl_802182EC, 0x230,
                (void*)fn_8010E2F8, (void*)0, (void*)fn_8010E6D4, (void*)fn_8010E8A8, (void*)lbl_802182E0);
    IG_META_RETURN(v, out)
}
