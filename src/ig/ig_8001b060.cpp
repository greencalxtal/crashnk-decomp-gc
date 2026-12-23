// Engine unit .text 0x8001B060..0x8001B128: tests whether an arena block
// belongs to this pool, by the pool index stored in its header (1 function).
// Retail name unknown; it keeps its fn_ symbol.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_arena.h"

extern "C" unsigned long fn_8004E544(unsigned long id);

static inline igArenaBlock* getBlock(void* ptr) {
    igArenaBlock* block = (igArenaBlock*)((char*)ptr - 4);
    if (block->bit == 1)
        block = (igArenaBlock*)((char*)ptr - 12);
    return block;
}

static inline igU32 getPoolId(igArenaBlock* block) {
    if (block->bit == 0)
        return block->poolLo << 1;
    return (block->poolLo + (block->poolHi << 5)) << 1;
}

extern "C" int fn_8001B060(igArenaMemoryPool* self, void* ptr) {
    if (ptr == 0)
        return 0;
    if (self->_70 & 1) {
        if (*(igU32*)((char*)ptr - 4) != IG_ARENA_HEAD_SENTINEL)
            return 0;
        ptr = (char*)ptr - *(igU32*)((char*)ptr - 8);
    }
    igArenaBlock* block = getBlock(ptr);
    if (block == 0)
        return 0;
    return fn_8004E544(getPoolId(block)) == (unsigned long)self;
}
