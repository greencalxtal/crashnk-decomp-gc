// Engine unit .text 0x80016344..0x80016540: writes a chunk header
// (1 function). Retail name unknown; it keeps its fn_ symbol.
// Flags: cflags_engine in configure.py (GC/2.7).
//
// EQUIVALENT: retail writes the header through bitfields; here the same bits
// are written with masks.

#include "ig/ig_arena_chunk.h"

/* arenaSetHeader is too big for the default inline limit. */
#pragma always_inline on

extern "C" void fn_80016344(Chunk* c, igU32 align, igU32 payload, igU32 size, int flag2,
                            int flag4, igU32 direct, igU32 flag40) {
    arenaSetHeader(c, align, payload, size, flag2, flag4, direct, flag40);
}
