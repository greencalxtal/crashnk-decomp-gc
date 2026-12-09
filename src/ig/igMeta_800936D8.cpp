// Engine unit .text 0x800936D8..0x80093764: lazy singleton accessor
// (retail fn_800936D8, 1 function). The singleton is created on first use and the
// old value released. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

extern "C" igObject* lbl_8023958C;
extern "C" igObject* fn_8004E1C0();
extern "C" igObject* fn_80093924(igObject* p);

extern "C" igObject* fn_800936D8() {
    if (lbl_8023958C == 0) {
        igObject* p = fn_8004E1C0();
        if (lbl_8023958C)
            lbl_8023958C->release();
        lbl_8023958C = fn_80093924(p);
    }
    return lbl_8023958C;
}
