// Engine unit .text 0x80012EB4..0x80012F18: arena bookkeeping wrapper
// (1 function). Retail name unknown; it keeps its fn_ symbol.
// Flags: cflags_engine in configure.py (GC/2.7).
//
// Locks the pool, asks vtable +0x15C for a result, unlocks it and hands the
// result back.

#include "ig/ig_arena.h"

extern "C" void fn_80019BE4(igArenaMemoryPool* pool);
extern "C" void fn_80019C24(igArenaMemoryPool* pool);

extern "C" void fn_80012EB4(igResult* out, igArenaMemoryPool* pool) {
    igResult r;
    fn_80019BE4(pool);
    r = pool->vf_15C();
    fn_80019C24(pool);
    *out = r;
}
