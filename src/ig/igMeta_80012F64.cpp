// Engine unit .text 0x80012F64..0x800130FC: arena heap check
// (1 function). Retail name was igArenaMemoryPool::checkHeap; it keeps its
// fn_ symbol. Flags: cflags_engine in configure.py (GC/2.7).
//
// Validates the bin array of the arena state, reports (once) when it is
// inconsistent and walks every free range through fn_800130FC, keeping the
// worst status. The status is a plain word kept in a register across the
// calls; the per-range result goes through a separate stack temporary.

#include "ig/ig_arena.h"

extern "C" void fn_800130FC(igS32* out, igArenaMemoryPool* pool, igS32 index, igU32 start, igU32 end);
extern "C" int fn_800643C8(const char* fmt, ...);
extern "C" char lbl_801EF540[];
extern "C" char lbl_801EF578[];
extern "C" igU8 lbl_80232909;
extern "C" igU8 lbl_8023290A;

extern "C" void fn_80012F64(igResult* out, igArenaMemoryPool* pool) {
    igArenaState* m = pool->_08;
    igS32 status = (igS32)lbl_802339D8.value;
    if (m->_7EC == 0) {
        out->value = status;
        return;
    }
    if ((igU32)m->_7E4 == 0 || m->_7E8 == 0) {
        if (pool->_6C >= 1 && lbl_80232909 == 0) {
            int r = fn_800643C8(lbl_801EF540);
            if (r != 1 && r == 2)
                lbl_80232909 = 1;
        }
        status = (igS32)lbl_802339DC.value;
    }
    if (m->_7EC < 0 || m->_7E8 < 0 || m->_7EC > m->_7E8) {
        if (pool->_6C >= 3 && lbl_8023290A == 0) {
            int r = fn_800643C8(lbl_801EF578);
            if (r != 1 && r == 2)
                lbl_8023290A = 1;
        }
        out->value = (igS32)lbl_802339DC.value;
        return;
    }
    int i;
    int off;
    igS32 temp;
    for (i = 0, off = 0; i < m->_7EC; i += 2, off += 8) {
        fn_800130FC(&temp, pool, i, ((igU32*)m->_7E4)[i], ((igU32*)m->_7E4)[i + 1]);
        if (temp == (igS32)lbl_802339DC.value) {
            status = (igS32)lbl_802339DC.value;
            break;
        }
    }
    out->value = status;
}
