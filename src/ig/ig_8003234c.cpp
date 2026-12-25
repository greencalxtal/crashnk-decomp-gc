// ig unit .text 0x8003234C-0x80032418: release and lazy creation of a
// reference-counted singleton.
// Flags: cflags_engine in configure.py (GC/2.7).
#include "ig/ig_object.h"

extern "C" {
extern void* lbl_80232C90;
extern igU8 lbl_80232C94;
extern void* lbl_80232C98;
void* fn_80032418(void*);
}

extern "C" void fn_8003234C() {
    igU32* obj = (igU32*)lbl_80232C90;
    if (obj) {
        obj[1]--;
        if ((obj[1] & 0x7FFFFF) == 0)
            fn_800590E4((igObject*)obj);
    }
    lbl_80232C90 = 0;
    lbl_80232C94 = 1;
}

extern "C" void* fn_800323B0() {
    if (!lbl_80232C90 && lbl_80232C98 && !lbl_80232C94)
        lbl_80232C90 = fn_80032418(0);
    return lbl_80232C90;
}
