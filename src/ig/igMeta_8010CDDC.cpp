// Engine unit .text 0x8010CDDC..0x8010CE28: release of a global
// reference (retail fn_8010CDDC, 1 function). Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

extern "C" igObject* lbl_80240388;
extern "C" void fn_8010CDDC() {
    if (lbl_80240388)
        lbl_80240388->release();
}
