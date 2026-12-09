// Engine unit .text 0x800F8718..0x800F8844: getMetaObject of a class
// (retail fn_800F8718, 1 function). The fn_80057240 arguments are read from the
// retail registers: r4 abstract, r5 meta slot, r6 parent, r7 hook,
// r8 getMeta, r9 class name, r10 instance size; the five stack
// arguments are create, unused, init, unused, fields.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

#pragma auto_inline off

extern "C" igMetaObject* lbl_8023EC38;
extern "C" void fn_80058D54(igMetaObject**);
extern "C" igU32 fn_80010750();
extern "C" igMetaObject* fn_800F8844();
extern "C" char lbl_80215BBC[];
extern "C" void fn_800F83EC();
extern "C" void fn_800F8890();
extern "C" void fn_800F8CE4();
extern "C" void fn_80125230();
extern "C" char lbl_80215B98[];

extern "C" void fn_800F8718(igMetaObject** out) {
    igMetaObject* v[2];
    fn_80125230();
    fn_80057240(&v[0], 0, &lbl_8023EC38, fn_80058D54, fn_80010750, fn_800F8844, lbl_80215BBC, 0x4C,
                (void*)fn_800F83EC, (void*)0, (void*)fn_800F8890, (void*)fn_800F8CE4, (void*)lbl_80215B98);
    IG_META_RETURN(v, out)
}
