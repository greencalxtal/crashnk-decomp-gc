// Engine unit .text 0x80115008..0x80115054: release of a global
// reference (retail fn_80115008, 1 function). Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

extern "C" igObject* lbl_80240930;
extern "C" void fn_80115008() {
    if (lbl_80240930)
        lbl_80240930->release();
}
