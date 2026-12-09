// Engine unit .text 0x80101010..0x8010113C: getMetaObject of a class
// (retail fn_80101010, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_8023F728;
extern "C" void fn_80136478(igMetaObject**);
extern "C" igU32 fn_80101188();
extern "C" igMetaObject* fn_8010113C();
extern "C" char lbl_8021665C[];
extern "C" void fn_80100988();
extern "C" void fn_80101198();
extern "C" void fn_80101D1C();
extern "C" void fn_80125230();
extern "C" char lbl_802165F8[];

extern "C" void fn_80101010(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80125230();
    fn_80057240(&v[0], 0, &lbl_8023F728, fn_80136478, fn_80101188, fn_8010113C, lbl_8021665C, 0x1D8,
                (void*)fn_80100988, (void*)0, (void*)fn_80101198, (void*)fn_80101D1C, (void*)lbl_802165F8);
    IG_META_RETURN(v, out)
}
