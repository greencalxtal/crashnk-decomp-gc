// Engine unit .text 0x8001A608..0x8001A618: result getter (1 function).
// Retail name unknown; it keeps its fn_ symbol.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

extern "C" igResult lbl_802339DC; // failure

extern "C" void fn_8001A608(igResult* out) {
    *out = lbl_802339DC;
}
