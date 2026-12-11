// Engine unit .text 0x80014830..0x800149E8: arena trim
// (1 function). Retail name was igArenaMemoryPool::trim; it keeps its fn_
// symbol. Flags: cflags_engine in configure.py (GC/2.7).
//
// Drops every free range that fn_800149E8 accepts, compacting the bin array,
// and returns whether anything was dropped. EQUIVALENT (95.5 %): the last
// five instructions differ only in the register that holds the address of
// lbl_802329D0 and the base of the first bin load; no declaration order or
// flag changed the allocator's choice.

#include "ig/ig_arena.h"

extern "C" igContext* lbl_802329D0;
extern "C" igU8 lbl_80232915;
extern "C" char lbl_801EF910[];
extern "C" igS32 fn_8004E494(void* object);
extern "C" void fn_80016ED4(igArenaMemoryPool* pool);
extern "C" void fn_800149E8(igS32* out, igArenaMemoryPool* pool, igS32 index, igU32 start, igU32 end);
extern "C" int fn_800643C8(const char* fmt, ...);
extern "C" void* memcpy(void* dst, const void* src, unsigned n);

extern "C" int fn_80014830(igArenaMemoryPool* pool) {
    igArenaState* m = pool->_08;
    int i;
    int result = 0;
    if (*(igU8*)lbl_802329D0 != 0)
        pool->_64 = fn_8004E494(pool);
    fn_80016ED4(pool);
    if (pool->_50 != 0)
        return 0;
    if (m->_7EC < 0 || m->_7E8 < 0 || m->_7EC > m->_7E8) {
        if (pool->_6C >= 3 && lbl_80232915 == 0) {
            int r = fn_800643C8(lbl_801EF910);
            if (r != 1 && r == 2)
                lbl_80232915 = 1;
        }
        return 0;
    }
    for (i = m->_7EC - 2; i >= 0; i -= 2) {
        igS32 status;
        fn_800149E8(&status, pool, i, ((igU32*)m->_7E4)[i], ((igU32*)m->_7E4)[i + 1]);
        if (status == (igS32)lbl_802339D8.value) {
            if (i < m->_7EC - 2)
                memcpy((igU32*)m->_7E4 + i, (igU32*)m->_7E4 + (i + 2), (m->_7EC - (i + 2)) * 4);
            result = 1;
            ((igU32*)m->_7E4)[m->_7EC - 1] = 0;
            ((igU32*)m->_7E4)[m->_7EC - 2] = 0;
            m->_7EC -= 2;
        }
    }
    return result;
}
