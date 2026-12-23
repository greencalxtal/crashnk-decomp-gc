// Engine unit .text 0x8001B128..0x8001B280:
// igArenaMemoryPool::getMemorySize, named by its own assert string.
// Flags: cflags_engine in configure.py (GC/2.7).
//
// The method must be const and the long-header test must read the block's own
// `bit`: both decide the retail instruction order.

#include "ig/ig_arena.h"

// Variadic error report; returns 2 to silence later reports. The names of the
// function and of its result values are unknown.
extern "C" int fn_800643C8(const char* format, ...);
extern "C" char lbl_801EFFA4[]; // "...getMemorySize(E86): Bad head sentinel..."
extern "C" igU8 lbl_80232939;   // set once the report is silenced

static inline igArenaBlock* getBlock(void* ptr) {
    igArenaBlock* block = (igArenaBlock*)((char*)ptr - 4);
    if (block->bit == 1)
        block = (igArenaBlock*)((char*)ptr - 12);
    return block;
}

static inline igU32 getBlockSize(igArenaBlock* block) {
    if (block->bit == 0)
        return block->size;
    return block->size + (block->extra << 20);
}

static inline igU32 getPayloadSize(void* ptr) {
    igArenaBlock* block = getBlock(ptr);
    if (block == 0)
        return 0;
    return getBlockSize(block);
}

igU32 igArenaMemoryPool::getMemorySize(void* ptr) const {
    if (_70 & 1) {
        if (*(igU32*)((char*)ptr - 4) == IG_ARENA_HEAD_SENTINEL) {
            igU32 prefix = *(igU32*)((char*)ptr - 8);
            ptr = (char*)ptr - prefix;
            igArenaBlock* block = getBlock(ptr);
            if (block == 0)
                return 0;
            return getBlockSize(block) - (prefix + 4);
        }
        if (_6C >= 1 && lbl_80232939 == 0) {
            int result = fn_800643C8(lbl_801EFFA4, (char*)ptr + 4,
                                     IG_ARENA_HEAD_SENTINEL, *(igU32*)ptr);
            if (result != 1) {
                if (result == 2)
                    lbl_80232939 = 1;
            }
        }
    }
    return getPayloadSize(ptr);
}

#ifdef PORT
// The retail vtable slot 0x128 names this method with mwcc's mangling; the
// host compiler emits the Itanium name, so the port provides the mwcc name as
// a forwarding alias (the loaded .data vtable calls it).
extern "C" igU32 getMemorySize__17igArenaMemoryPoolCFPv(const igArenaMemoryPool* self, void* ptr) {
    return self->getMemorySize(ptr);
}
#endif
