// ig unit .text 0x8012920C-0x80129318 (fn_8012920C): field setup of one class with two
// cached field classes.
// Flags: cflags_engine in configure.py (GC/2.7).
#include "ig/ig_meta_class.h"

extern "C" {
extern igMetaObject* lbl_80241C38;
extern char lbl_8021BC98[];
extern void* lbl_80240A60;
extern void* lbl_80239928;

void* fn_800575B0(void* p);
}

extern "C" void fn_8012920C() {
    igMetaObject* meta = lbl_80241C38;
    char* const base = lbl_8021BC98;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x14, 2);

    char* f = (char*)fn_80056674(meta, n);
    if (lbl_80240A60 == 0)
        lbl_80240A60 = fn_800575B0(lbl_802329D0->_34);
    *(void**)(f + 0x38) = lbl_80240A60;

    f = (char*)fn_80056674(meta, n + 1);
    if (lbl_80239928 == 0)
        lbl_80239928 = fn_800575B0(lbl_802329D0->_34);
    *(void**)(f + 0x38) = lbl_80239928;

    fn_80056738(meta, base + 0x34, base + 0x3C, base + 0x44, n);
}
