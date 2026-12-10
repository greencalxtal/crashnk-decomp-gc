// Engine unit .text 0x800130FC..0x80013458: validate one free range of the
// arena (1 function). Retail name unknown; it keeps its fn_ symbol.
// Flags: cflags_engine in configure.py (GC/2.7).
//
// Checks both ends of [p, end) against the pool bounds (vtable +0x174/+0x178),
// reports each violation once, then walks the chunk chain. EQUIVALENT (73.4 %
// instruction-exact): mwcc allocates six callee-saved registers where retail
// uses eight (it keeps both report-table bases live), so the whole body shifts
// by two registers; the control flow and every constant follow the retail asm.

#include "ig/ig_arena.h"

class Pool2 : public igArenaMemoryPool {
public:
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual igU32 vf_174();
    virtual igU32 vf_178(void* fmt, void* flags);
};

extern "C" char lbl_801EEB98[];
extern "C" igU8 lbl_80232898[];
extern "C" int fn_800643C8(const char* fmt, ...);

static inline igU32 word(void* p, int off) { return *(igU32*)((char*)p + off); }
static inline igU16 half(void* p, int off) { return *(igU16*)((char*)p + off); }
static inline igU8 byte(void* p, int off) { return *(igU8*)((char*)p + off); }

extern "C" void fn_800130FC(igResult* out, Pool2* pool, void* arg2, igU8* p, igU8* arg4) {
    igU32 hi = pool->vf_178(lbl_801EEB98, lbl_80232898);
    igU32 lo = pool->vf_174();
    igU8* size = 0;
    igU32 ok = 0;
    if (p < (igU8*)lo || p > (igU8*)hi) {
        if (pool->_6C >= 1 && lbl_80232898[0x73] == 0) {
            int r = fn_800643C8(lbl_801EEB98 + 0xA24, arg2, p, lo, hi);
            if (r != 1 && r == 2)
                lbl_80232898[0x73] = 1;
        }
        out->value = lbl_802339DC.value;
        return;
    }
    if (arg4 < (igU8*)lo || arg4 > (igU8*)hi) {
        if (pool->_6C >= 1 && lbl_80232898[0x74] == 0) {
            int r = fn_800643C8(lbl_801EEB98 + 0xA88, arg2, arg4, lo, hi);
            if (r != 1 && r == 2)
                lbl_80232898[0x74] = 1;
        }
        out->value = lbl_802339DC.value;
        return;
    }
    if (arg4 < p) {
        if (pool->_6C >= 1 && lbl_80232898[0x75] == 0) {
            int r = fn_800643C8(lbl_801EEB98 + 0xAF0, arg2, arg4, p);
            if (r != 1 && r == 2)
                lbl_80232898[0x75] = 1;
        }
        out->value = lbl_802339DC.value;
        return;
    }
    if (!((*p >> 7) & 1)) {
        if (pool->_6C >= 1 && lbl_80232898[0x76] == 0) {
            int r = fn_800643C8(lbl_801EEB98 + 0xB5C);
            if (r != 1 && r == 2)
                lbl_80232898[0x76] = 1;
        }
        out->value = lbl_802339DC.value;
        return;
    }
loop:
    if (p < arg4) {
        igU32 sz = (word(p, 0) >> 8) & 0xFFFFF;
        if ((byte(p, 3) & 1) == 1)
            sz += ((igU32)half(p, 8) << 16) & 0xFFF00000;
        size = (igU8*)(((sz + 3) & 0xFFFFFFFC) + ((((word(p, 0) >> 4) & 7) + 1) * 4));
        igU8* next = p + (igU32)size;
        if ((igU32)size < 0x10) {
            if ((igU32)(arg4 - p) <= 0x10) {
                ok = 1;
            } else {
                igU32 nsz;
                if (!(byte(next, 3) & 1))
                    nsz = (word(next, 0) >> 8) & 0xFFFFF;
                else
                    nsz = ((word(next, 0) >> 8) & 0xFFFFF) + (((igU32)half(next, 8) << 16) & 0xFFF00000);
                if (nsz < 0x10 && (igU32)(arg4 - next) <= 0x20)
                    ok = 1;
            }
        } else if (next <= arg4 && next >= p) {
            p = next;
            goto loop;
        }
    } else {
        ok = ok;
    }
    if ((p != arg4) && ok == 0)
        goto error;
    out->value = lbl_802339D8.value;
    return;
error:
    if (pool->_6C >= 1 && lbl_80232898[0x77] == 0) {
        int r = fn_800643C8(lbl_801EEB98 + 0xBD0, p, arg2, size);
        if (r != 1 && r == 2)
            lbl_80232898[0x77] = 1;
    }
    out->value = lbl_802339DC.value;
}
