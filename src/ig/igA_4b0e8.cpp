// Engine unit .text 0x8004B0E8..0x8004B124: default-pool allocate
// (1 function, 0x3C bytes). It forwards the size to slot 0xB4 of the default
// engine pool lbl_802334E4 and returns its result. Retail name unknown; it
// keeps its fn_ symbol. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"
#include "ig/ig_vtable.h"

extern "C" void* lbl_802334E4;

extern "C" void* fn_8004B0E8(igU32 size) {
    return ((igObjectVt*)lbl_802334E4)->v0x0B4((void*)size);
}
