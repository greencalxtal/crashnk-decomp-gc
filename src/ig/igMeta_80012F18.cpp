// Engine unit .text 0x80012F18..0x80012F64: arena heap-check wrapper
// (1 function). Retail name unknown; it keeps its fn_ symbol.
// Flags: cflags_engine in configure.py (GC/2.7).
//
// Runs fn_80012F64 (checkHeap) into a local, then fn_80011FA0, and hands the
// checked value back. The copy of the value into a second local before the
// second call is what keeps it in a callee-saved register (retail does).

#include "ig/ig_arena.h"

extern "C" void fn_80012F64(igS32* out, igArenaMemoryPool* pool);
extern "C" void fn_80011FA0(igArenaMemoryPool* pool);

extern "C" void fn_80012F18(igS32* out, igArenaMemoryPool* pool) {
    igS32 value;
    fn_80012F64(&value, pool);
    igS32 saved = value;
    fn_80011FA0(pool);
    *out = saved;
}
