// ig unit .text 0x80128B90-0x80128CA0 (fn_80128B90): field setup of one class, with a
// cached field class and a lazily created default object.
// Flags: cflags_engine in configure.py (GC/2.7).
#include "ig/ig_meta_class.h"

extern "C" {
extern igMetaObject* lbl_80241C20;
extern char lbl_8021BA98[];
extern void* lbl_80241C18;
extern void* lbl_80239A84;

void* fn_800575B0(void* p);
void fn_800A978C();
}

extern "C" void fn_80128B90() {
    igMetaObject* meta = lbl_80241C20;
    char* const base = lbl_8021BA98;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x14, 3);

    char* f = (char*)fn_80056674(meta, n);
    if (lbl_80241C18 == 0)
        lbl_80241C18 = fn_800575B0(lbl_802329D0->_34);
    *(void**)(f + 0x38) = lbl_80241C18;
    f[0x34] = 1;

    f = (char*)fn_80056674(meta, n + 1);
    if (lbl_80239A84 == 0)
        fn_800A978C();
    *(void**)(f + 0x3C) = lbl_80239A84;
    f[0x35] = 1;
    f[0x40] = 1;
    f[0x41] = 1;

    fn_80056738(meta, base + 0x4C, base + 0x58, base + 0x64, n);
}
