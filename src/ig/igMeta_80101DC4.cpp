// Engine unit .text 0x80101DC4..0x80101E10: release of a global
// reference (retail fn_80101DC4, 1 function). Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

extern "C" igObject* lbl_8023F7B8;
extern "C" void fn_80101DC4() {
    if (lbl_8023F7B8)
        lbl_8023F7B8->release();
}
