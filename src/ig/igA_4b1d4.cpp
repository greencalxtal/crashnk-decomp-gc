// Engine unit .text 0x8004B1D4..0x8004B244: pool realloc (1 function, 0x70
// bytes). Retail name unknown; it keeps its fn_ symbol. Flags: cflags_engine
// in configure.py (GC/2.7).
//
// With a null block it forwards to the allocator fn_8004B0E8; otherwise it
// asks the engine pool registry (fn_8004E358) for the pool that owns the
// block and calls its virtual slot 0xC4 (realloc).
//
// EQUIVALENT: reconstructed from the retail disassembly, not matched.

#include "ig/ig_object.h"
#include "ig/ig_vtable.h"

extern "C" {
void* fn_8004B0E8(igU32 size);
void* fn_8004E358(void* arg);

void* fn_8004B1D4(void* p, igU32 size) {
    if (!p)
        return fn_8004B0E8(size);
    void* pool = fn_8004E358(p);
    if (!pool)
        return 0;
    return ((igObjectVt2*)pool)->v0x0C4(p, (void*)size);
}
}
