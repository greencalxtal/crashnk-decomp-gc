// Engine unit .text 0x80136034..0x80136080: release of a global
// reference (retail fn_80136034, 1 function). Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

extern "C" igObject* lbl_802424B8;
extern "C" void fn_80136034() {
    if (lbl_802424B8)
        lbl_802424B8->release();
}
