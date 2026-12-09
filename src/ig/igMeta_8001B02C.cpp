// Engine unit .text 0x8001B02C..0x8001B060: free with the pool's default
// alignment (1 function). Retail name unknown; it keeps its fn_ symbol.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_arena.h"

extern "C" void fn_8001B02C(igArenaMemoryPool* self, void* ptr) {
    self->vf_160(ptr, -1, self->_5C);
}
