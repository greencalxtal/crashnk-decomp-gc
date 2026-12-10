// Engine unit .text 0x80014514..0x80014830: gives the unused end of the top
// chunk back to the system (dlmalloc's systrim; 1 function). Retail name
// unknown; it keeps its fn_ symbol. Flags: cflags_engine in configure.py.
//
// EQUIVALENT: same computation; the header write goes through masks.

#include "ig/ig_arena_chunk.h"

/* arenaSetHeader is too big for the default inline limit. */
#pragma always_inline on

extern "C" void fn_80011FA0(igArenaMemoryPool* pool);

class TrimPool : public igArenaMemoryPool {
public:
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual igResult release(igU32 address, igS32 size); /* +0x168 */
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void updateRange(igU32 address, igS32 size); /* +0x17C */
};

extern "C" int fn_80014514(TrimPool* pool, igU32 pad) {
    igArenaState* m = pool->_08;
    Chunk* top = ARENA_TOP(m);
    igU32 page = ARENA_FIELD(m, igU32, 0x7DC);

    if (top != (Chunk*)m + 0x48 && pool->_50 == 0) {
        igU32 topSize = chunkSize(top);
        igU32 minimum = pool->_58;
        igS32 extra = page * ((topSize - pad + page - 17) / page - 1);
        if (minimum && (igU64)(pool->_30 - (long long)extra) < (igU64)minimum)
            extra = page * ((page + ((igU32)pool->_30 - minimum) - 1) / page - 1);
        if (extra > 0) {
            igU32 address = (igU32)(top + topSize) - extra;
            pool->release(address, extra);
            ARENA_FIELD(m, igS32, 0x7FC) -= extra;
            arenaSetHeader(ARENA_TOP(m), pool->_64, 0xFFFFFFFF, topSize - extra, 0, 0, 0, 0);
            ARENA_TOP(m)[0] |= 0x80;
            pool->updateRange(address, -extra);
            if (pool->_68 >= 2)
                fn_80011FA0(pool);
            return 1;
        }
    }
    return 0;
}
