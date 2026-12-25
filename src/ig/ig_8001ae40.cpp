// Engine unit .text 0x8001AE40..0x8001B02C: igArenaMemoryPool reset (1
// function): reports outstanding blocks, adds the pool's byte counters to the
// global totals and returns the arena state to the system allocator. Retail
// name unknown; it keeps its fn_ symbol.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_arena_chunk.h"
#include "ig/ig_vtable.h"

class SystemAllocatorVt {
public:
    IG_MWCC_VT_HEADER();
    virtual void v0x008();
    virtual void v0x00C();
    virtual void* v0x010(igU32 size);
    virtual void* v0x014(igU32 size, igU32 align);
    virtual void v0x018();
    virtual void v0x01C();
    virtual void v0x020(void* block);
};

extern "C" {
extern SystemAllocatorVt* lbl_80233B78;
extern char lbl_801EFF04[];
extern char lbl_801EFF58[];
void fn_80016ED4(igArenaMemoryPool* pool);
}

extern "C" void fn_8001AE40(igArenaMemoryPool* pool) {
    igU8* globals = lbl_80232898;

    if (pool->_50 == 0)
        fn_80016ED4(pool);

    if (pool->_20 != 0) {
        if (pool->_6C >= 3 && !globals[0x9F])
            ARENA_REPORT(globals[0x9F], lbl_801EFF04, pool->_64, (igU32)pool->_20);
    } else if (pool->_3C != pool->_40) {
        if (pool->_6C >= 3 && !globals[0xA0])
            ARENA_REPORT(globals[0xA0], lbl_801EFF58, pool->_64, pool->_3C, pool->_40);
    }

    *(igU32*)(globals + 0x90) += (igU32)pool->_20;
    *(igU32*)(globals + 0x94) += (igU32)pool->_28;

    if (pool->_50 == 0)
        pool->vf_060();

    if (pool->_08) {
        if (pool->_08->_7E4) {
            lbl_80233B78->v0x020((void*)pool->_08->_7E4);
            pool->_08->_7E8 = 0;
            pool->_08->_7EC = 0;
            pool->_08->_7F0 = 0;
        }
        lbl_80233B78->v0x020(pool->_08);
        pool->_08 = 0;
    }
    pool->_08 = 0;
    *(igS32*)(globals + 0x8C) -= 1;
}
