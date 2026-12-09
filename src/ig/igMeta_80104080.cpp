// Engine unit .text 0x80104080..0x801041AC: getMetaObject of a class
// (retail fn_80104080, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_8023F7F0;
extern "C" void fn_80101010(igMetaObject**);
extern "C" igU32 fn_801041F8();
extern "C" igMetaObject* fn_801041AC();
extern "C" char lbl_80216DD0[];
extern "C" void fn_80103D30();
extern "C" void fn_80104208();
extern "C" void fn_80104554();
extern "C" void fn_80125230();
extern "C" char lbl_80216DB0[];

extern "C" void fn_80104080(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80125230();
    fn_80057240(&v[0], 0, &lbl_8023F7F0, fn_80101010, fn_801041F8, fn_801041AC, lbl_80216DD0, 0x208,
                (void*)fn_80103D30, (void*)0, (void*)fn_80104208, (void*)fn_80104554, (void*)lbl_80216DB0);
    IG_META_RETURN(v, out)
}
