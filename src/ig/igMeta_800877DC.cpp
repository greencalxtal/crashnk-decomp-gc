// Engine unit .text 0x800877DC..0x80087868: lazy singleton accessor
// (retail fn_800877DC, 1 function). The singleton is created on first use and the
// old value released. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

extern "C" igObject* lbl_802392A4;
extern "C" igObject* fn_8004E1C0();
extern "C" igObject* fn_80087B84(igObject* p);

extern "C" igObject* fn_800877DC() {
    if (lbl_802392A4 == 0) {
        igObject* p = fn_8004E1C0();
        if (lbl_802392A4)
            lbl_802392A4->release();
        lbl_802392A4 = fn_80087B84(p);
    }
    return lbl_802392A4;
}
