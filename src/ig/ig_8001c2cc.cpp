// Engine unit .text 0x8001C2CC..0x8001C37C: igArenaMemoryPool gives a block
// back to the system allocator (1 function). Refused while the pool has memory
// of its own (_50); otherwise the external byte counter drops by `size`, never
// below zero. Retail name unknown; it keeps its fn_ symbol.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_arena.h"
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
    virtual void v0x024();
    virtual void v0x028();
    virtual igResult v0x02C(void* block, igS32 size);
};
extern "C" SystemAllocatorVt* lbl_80233B78;

extern "C" igResult fn_8001C2CC(igArenaMemoryPool* pool, void* block, igS32 size) {
    if (pool->_50 != 0)
        return lbl_802339DC;
    if (pool->_30 > (igU64)size)
        pool->_30 -= size;
    else
        pool->_30 = 0;
    return lbl_80233B78->v0x02C(block, size);
}
