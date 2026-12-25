// Engine unit .text 0x8001A68C..0x8001ABD0: igArenaMemoryPool allocation taken
// straight from the system allocator (1 function). The block always has the
// long header, marked as external. Retail name unknown; it keeps its fn_
// symbol. Flags: cflags_engine in configure.py (GC/2.7).
//
// With the debug prefix on (_70 bit 0) the block carries the prefix size and
// 0xAAAAAAAF before the payload and 0xBBBBBBBF in its last word.

#include "ig/ig_arena_chunk.h"
#include "ig/ig_vtable.h"
#ifndef PORT // the port prelude already declares memset
#include "string.h"
#endif

#pragma always_inline on

#define IG_ARENA_TAIL_SENTINEL 0xBBBBBBBFu

class SystemAllocatorVt {
public:
    IG_MWCC_VT_HEADER();
    virtual void v0x008();
    virtual void v0x00C();
    virtual void* v0x010(igU32 size);
};

extern "C" {
extern SystemAllocatorVt* lbl_80233B78;
void fn_80019BE4(igArenaMemoryPool* pool);               // lock
void* fn_80019C60(igArenaMemoryPool* pool, void* value); // unlock, return value
igU32 fn_8004E494(igArenaMemoryPool* pool);              // alignment tag
}

// A block of the system allocator with room for the long header.
static inline Chunk* systemBlock(igU32 request) {
    request += 12;
    return (Chunk*)lbl_80233B78->v0x010(request);
}

extern "C" void* fn_8001A68C(igArenaMemoryPool* pool, igU32 size) {
    igU8* silenced = lbl_80232898;
    char* strings = lbl_801EEB98;
    fn_80019BE4(pool);

    igU32* memory;
    int prefix = 0;
    memory = 0;
    if (pool->_70 & 1)
        prefix = 12;

    for (;;) {
        if (!(pool->_20 + size > pool->_48)) {
            fn_8004E494(pool);
            igU32 request = size + prefix;
            Chunk* c = systemBlock(request);
            if (c) {
                arenaSetHeader(c, fn_8004E494(pool), request, 0, 0, 0, 0, 1);
                pool->_20 += size;
                pool->_28 += chunkSize(c);
                if (pool->_20 > pool->_78)
                    pool->_78 = pool->_20;
                if (pool->_28 > pool->_80)
                    pool->_80 = pool->_28;
                pool->_3C++;
                if (pool->_3C - pool->_40 > (igS32)pool->_88)
                    pool->_88 = pool->_3C - pool->_40;

                memory = (igU32*)(c + chunkHeaderSize(c));
                if (pool->_70 >> 1 & 1)
                    memset(memory, 0xCD, chunkSize(c) - chunkHeaderSize(c) - prefix);
                else if (pool->_70 & 4)
                    memset(memory, 0, chunkSize(c) - chunkHeaderSize(c) - prefix);
                if (prefix) {
                    memory[1] = IG_ARENA_HEAD_SENTINEL;
                    memory[0] = 8;
                    memory += 2;
                    *(igU32*)(c + chunkSize(c) - 4) = IG_ARENA_TAIL_SENTINEL;
                }
            } else if (pool->_6C >= 3 && !silenced[0x9A]) {
                ARENA_REPORT(silenced[0x9A], strings + 0x1224, pool->_64, size);
            }
            break;
        }
        if (pool->vf_050(size, 1))
            continue;
        if (pool->_70 & 0x20) {
            // retail reports only if the limit holds the request after all
            ARENA_CHECK(pool, !(pool->_20 + size > pool->_48), silenced[0x9B], strings + 0x1268,
                        (igU32)pool->_48, (igU32)pool->_20);
        } else if (pool->_6C >= 3 && !silenced[0x9C]) {
            ARENA_REPORT(silenced[0x9C], strings + 0x12CC, pool->_64, size, (igU32)pool->_20,
                         (igU32)pool->_48);
        }
        break;
    }
    return fn_80019C60(pool, memory);
}
