// Engine unit .text 0x8004B34C..0x8004B38C: size of a vector-like object's
// array in bytes (1 function). It asks the engine object fn_8004E358 for the
// allocator and forwards the array pointer to its slot 0x128. Retail name
// unknown; it keeps its fn_ symbol.
// Flags: cflags_engine in configure.py (GC/2.7).
#include "ig/ig_object.h"
#include "ig/ig_vtable.h"

extern "C" void* fn_8004E358(void* arg);

extern "C" igU32 fn_8004B34C(void* data) {
    return (igU32)((igObjectVt*)fn_8004E358(data))->v0x128(data);
}
