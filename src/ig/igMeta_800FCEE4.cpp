// Engine unit .text 0x800FCEE4..0x800FCF30: release of a global
// reference (retail fn_800FCEE4, 1 function). Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

extern "C" igObject* lbl_8023F720;
extern "C" void fn_800FCEE4() {
    if (lbl_8023F720)
        lbl_8023F720->release();
}
