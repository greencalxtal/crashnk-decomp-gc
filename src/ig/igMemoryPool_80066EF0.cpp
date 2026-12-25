// Engine unit .text 0x80066EF0..0x80067AB0: igMemoryPool block accounting -
// 64-bit use/capacity queries, aligned sub-allocation from a block list at
// self+0x20, bulk allocation with per-block alignment, and release. The pool's
// block headers store (size | 0x80000000) and self+0x1C is the running current
// pointer. Reconstructed from the retail disassembly; every call's arguments
// were traced in the asm.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_types.h"

struct Pool {
    void** vtable;  // 0
    igU32 unk4;     // 4
    igU16 unk8;     // 8: alignment
    igU16 unkA;     // A
    igU32 unkC;     // C
    igU64 unk10;    // 10: 64-bit size
    igU32 unk18;    // 18
    igU32 unk1C;    // 1C: current pointer
    igU32* unk20;   // 20: next block header
    igU8 unk24;     // 24
};

extern "C" {
extern igS32 lbl_802339D8;
extern igS32 lbl_802339DC;

void* memcpy(void*, const void*, igU32);
void* memset(void*, int, igU32);
}

static inline void* vslot(void* obj, igU32 off) {
    return ((void**)(*(void**)obj))[off / 4];
}

extern "C" igS64 fn_80066EF0(void* self) {
    igS64 a = *(igU32*)((char*)self + 0x20);
    igS64 b = *(igU32*)((char*)self + 0x1C);
    igS64 d = a - b;
    return d > 0 ? d : 0;
}

extern "C" igU64 fn_80066F2C(void* self) {
    igU32* p = (igU32*)(*(igU32*)((char*)self + 0x20) + 4);
    igU32 cur = *(igU32*)((char*)self + 0x1C);
    igU32 end = *(igU32*)((char*)self + 0x0C);
    igU64 total = 0;
    while (cur != end) {
        igU32 sz = *p++ & 0x7FFFFFFF;
        total += sz;
        cur -= sz;
    }
    return total;
}

extern "C" igU64 fn_80066F78(void* self) {
    igU64 used = ((igU64(*)(void*))vslot(self, 0xAC))(self);
    return *(igU64*)((char*)self + 0x10) - used;
}

extern "C" igS64 fn_80066FC0(void* self) {
    igS64 a = *(igU32*)((char*)self + 0x20);
    igS64 b = *(igU32*)((char*)self + 0x1C);
    igS64 d = a - b;
    return d > 0 ? d : 0;
}

extern "C" void* fn_80066FFC(Pool* p) {
    if (p->unk24 == 0)
        return 0;
    igU32 size = p->unk18;
    if (size == 0)
        return 0;
    igU32 align = p->unk8;
    igU32 cur = p->unk1C;
    igU32 mask = align - 1;
    igU32 pad = mask & (align - (cur & mask));
    igU32 need = size + pad;
    if ((igS32)((igU32)p->unk20 - cur) < (igS32)need)
        return 0;
    p->unk1C = cur + need;
    *p->unk20 = need;
    p->unk20 -= 1;
    return (void*)(cur + pad);
}

extern "C" void* fn_80067088(Pool* p, igU32 size) {
    if (size == 0)
        return 0;
    igU32 align = p->unk8;
    igU32 cur = p->unk1C;
    igU32 mask = align - 1;
    igU32 pad = mask & (align - (cur & mask));
    igU32 need = size + pad;
    if ((igS32)((igU32)p->unk20 - cur) < (igS32)need)
        return 0;
    p->unk1C = cur + need;
    *p->unk20 = need;
    p->unk20 -= 1;
    return (void*)(cur + pad);
}

extern "C" void* fn_800670F0(Pool* p, igU32 size, igU16 minAlign) {
    if (size == 0)
        size = 1;
    igU32 align = p->unk8;
    if (minAlign > align)
        align = minAlign;
    igU32 cur = p->unk1C;
    igU32 mask = align - 1;
    igU32 pad = mask & (align - (cur & mask));
    igU32 need = size + pad;
    if ((igS32)((igU32)p->unk20 - cur) < (igS32)need)
        return 0;
    p->unk1C = cur + need;
    *p->unk20 = need;
    p->unk20 -= 1;
    return (void*)(cur + pad);
}

extern "C" void* fn_80067178(Pool* p, igS32 n, igS32 elemSize) {
    igU32 size = (igU32)(n * elemSize);
    if (size == 0)
        size = 1;
    if (size == 0)
        return 0;
    igU32 align = p->unk8;
    igU32 cur = p->unk1C;
    igU32 mask = align - 1;
    igU32 pad = mask & (align - (cur & mask));
    igU32 need = size + pad;
    if ((igS32)((igU32)p->unk20 - cur) < (igS32)need)
        return 0;
    p->unk1C = cur + need;
    *p->unk20 = need;
    p->unk20 -= 1;
    memset((void*)(cur + pad), 0, size);
    return (void*)(cur + pad);
}

extern "C" void* fn_8006721C(Pool* p, igS32 n, igS32 elemSize, igU16 minAlign) {
    igU32 size = (igU32)(n * elemSize);
    if (size == 0)
        size = 1;
    igU32 align = p->unk8;
    if (minAlign > align)
        align = minAlign;
    if (size == 0)
        return 0;
    igU32 cur = p->unk1C;
    igU32 mask = align - 1;
    igU32 pad = mask & (align - (cur & mask));
    igU32 need = size + pad;
    if ((igS32)((igU32)p->unk20 - cur) < (igS32)need)
        return 0;
    p->unk1C = cur + need;
    *p->unk20 = need;
    p->unk20 -= 1;
    memset((void*)(cur + pad), 0, size);
    return (void*)(cur + pad);
}

extern "C" igU32 fn_800672D4(void** self, igU32 src, igU32 len) {
    igU32 dst = len != 0 ? ((igU32(*)(void*, igU32))vslot(self, 0xB4))(self, len) : 0;
    if (src != 0) {
        if (dst != 0) {
            igU32 cap = ((igU32(*)(void*, igU32))vslot(self, 0x128))(self, src);
            igU32 n = len;
            if (cap < len)
                n = cap;
            if (dst != 0) // retail tests dst again
                memcpy((void*)dst, (void*)src, n);
        }
        ((void(*)(void*, igU32))vslot(self, 0xE4))(self, src);
    }
    return dst;
}

extern "C" igU32 fn_80067398(void** self, igU32 src, igU32 len, igS32 arg3) {
    igU32 dst = len != 0 ? ((igU32(*)(void*, igU32, igS32))vslot(self, 0xB8))(self, len, arg3) : 0;
    if (src != 0) {
        if (dst != 0) {
            igU32 cap = ((igU32(*)(void*, igU32))vslot(self, 0x128))(self, src);
            igU32 n = len;
            if (cap < len)
                n = cap;
            if (dst != 0) // retail tests dst again
                memcpy((void*)dst, (void*)src, n);
        }
        ((void(*)(void*, igU32))vslot(self, 0xE4))(self, src);
    }
    return dst;
}

extern "C" void fn_80067460(igS32* out, Pool* p, igU16 count, igU32 sizes, igU32 addrs) {
    igS32 total = 0;
    igU32 i = 0;
    for (igU16 k = count; k != 0; k--) {
        total += *(igU32*)(sizes + i);
        i += 4;
    }
    igU32* hdr = p->unk20;
    igU32 cur = p->unk1C;
    igU32 avail = (igU32)(hdr + 1) - cur;
    igU32 need = (igU32)total + ((p->unk8 - 1 + 4) * count);
    if (need <= avail) {
        igU32* slot = hdr;
        igU32 j = 0;
        for (igU16 k = count; k != 0; k--) {
            igU32 c = p->unk1C;
            igU32 mask = p->unk8 - 1;
            igU32 pad = mask & (p->unk8 - (c & mask));
            *(igU32*)(addrs + j) = c + pad;
            igU32 sz = pad + *(igU32*)(sizes + j);
            j += 4;
            p->unk1C += sz;
            *slot = sz;
            slot -= 1;
        }
        p->unk20 = slot;
        *out = lbl_802339D8;
        return;
    }
    if (need - (igU32)((p->unk8 - 1) * count) <= avail) {
        igU32* slot = hdr;
        igU32 cur2 = cur;
        igU32 done = 0;
        igU32 j = 0;
        for (igU16 k = count; k != 0; k--) {
            igU32 c = p->unk1C;
            igU32 mask = p->unk8 - 1;
            igU32 pad = mask & (p->unk8 - (c & mask));
            igU32 sz = pad + *(igU32*)(sizes + j);
            if ((igU32)((char*)slot - (char*)cur2) >= sz) {
                cur2 += sz;
                *(igU32*)(addrs + j) = c + pad;
                done++;
                j += 4;
                *slot = sz;
                slot -= 1;
            }
        }
        if (done == count) {
            p->unk1C = cur2;
            p->unk20 = slot;
            *out = lbl_802339D8;
            return;
        }
    }
    {
        igU32 j = 0;
        for (igU16 k = count; k != 0; k--) {
            *(igU32*)(addrs + j) = 0;
            j += 4;
        }
        *out = lbl_802339DC;
    }
}

extern "C" void fn_80067608(igS32* out, Pool* p, igU16 count, igU32 sizes, igU32 addrs, igU32 aligns) {
    igU32 total = 0;
    igU32 aligned = 0;
    igU32 i = 0;
    igU32 a = 0;
    for (igU16 k = count; k != 0; k--) {
        igU32 align = p->unk8;
        igU16 want = *(igU16*)(aligns + a);
        total += *(igU32*)(sizes + i);
        if (want > align)
            align = want;
        i += 4;
        aligned += align;
        a += 2;
    }
    igU32* hdr = p->unk20;
    igU32 cur = p->unk1C;
    igU32 extra = aligned - count;
    igU32 need = extra + (count * 4 + total);
    igU32 avail = (igU32)(hdr + 1) - cur;
    if (need <= avail) {
        igU32* slot = hdr;
        igU32 j = 0;
        igU32 a2 = 0;
        for (igU16 k = count; k != 0; k--) {
            igU32 align = p->unk8;
            igU16 want = *(igU16*)(aligns + a2);
            if (want > align)
                align = want;
            igU32 c = p->unk1C;
            igU32 mask = align - 1;
            igU32 pad = mask & (align - (c & mask));
            *(igU32*)(addrs + j) = c + pad;
            igU32 sz = pad + *(igU32*)(sizes + j);
            j += 4;
            p->unk1C += sz;
            *slot = sz;
            slot -= 1;
            a2 += 2;
        }
        p->unk20 = slot;
        *out = lbl_802339D8;
        return;
    }
    if (need - extra <= avail) {
        igU32* slot = hdr;
        igU32 cur2 = cur;
        igU32 done = 0;
        igU32 j = 0;
        igU32 a2 = 0;
        for (igU16 k = count; k != 0; k--) {
            igU32 align = p->unk8;
            igU16 want = *(igU16*)(aligns + a2);
            if (want > align)
                align = want;
            igU32 c = p->unk1C;
            igU32 mask = align - 1;
            igU32 pad = mask & (align - (c & mask));
            igU32 sz = pad + *(igU32*)(sizes + j);
            if ((igU32)((char*)slot - (char*)cur2) >= sz) {
                cur2 += sz;
                *(igU32*)(addrs + j) = c + pad;
                done++;
                j += 4;
                a2 += 2;
                *slot = sz;
                slot -= 1;
            }
        }
        if (done == count) {
            p->unk1C = cur2;
            p->unk20 = slot;
            *out = lbl_802339D8;
            return;
        }
    }
    {
        igU32 j = 0;
        for (igU16 k = count; k != 0; k--) {
            *(igU32*)(addrs + j) = 0;
            j += 4;
        }
        *out = lbl_802339DC;
    }
}

extern "C" igS32 fn_80067814(Pool* p, igU32 arg1) {
    if (((igU8(*)(void*))vslot(p, 0x12C))(p) == 0)
        return 0;
    igU32* hdr = p->unk20;
    igU32* walk = hdr + 1;
    igU32 cur = p->unk1C - (hdr[1] & 0x7FFFFFFF);
    while (cur > arg1) {
        igU32 sz = walk[1] & 0x7FFFFFFF;
        walk++;
        cur -= sz;
    }
    return (igS32)(walk[0] & 0x7FFFFFFF) - (igS32)(arg1 - cur);
}

extern "C" igS32 fn_800678A8(Pool* p, igU32 arg1) {
    if (arg1 < p->unkC)
        return 0;
    return (igU64)arg1 < p->unk10 + p->unkC;
}

extern "C" void fn_800678E8(Pool* p, igU32 count, igU32 addrs) {
    igU32* hdr = p->unk20;
    igU32* walk = hdr + 1;
    igU32 cur = p->unk1C - hdr[1];
    igU32* a = (igU32*)(addrs + count * 4);
    if (cur <= a[-1]) {
        p->unk1C = cur;
        for (igU32 k = count - 1; k != 0; k--) {
            p->unk1C -= *++walk & 0x7FFFFFFF;
        }
        while (p->unk1C != p->unkC && (*walk & 0x80000000)) {
            p->unk1C -= *walk++ & 0x7FFFFFFF;
        }
        p->unk20 = walk - 1;
        return;
    }
    igU32* walk2 = walk + 1;
    igU32 left = cur - (walk2[0] & 0x7FFFFFFF);
    while (left > *(igU32*)(addrs + count * 4 - 4)) {
        left -= *++walk2 & 0x7FFFFFFF;
    }
    for (igU32 k = count; k != 0; k--)
        *walk2++ |= 0x80000000;
}

extern "C" void fn_800679C8(Pool* p, igU32 arg1) {
    if (arg1 != 0 && ((igU8(*)(void*))vslot(p, 0x12C))(p) != 0) {
        igU32* hdr = p->unk20;
        igU32 cur = p->unk1C;
        igU32 head = hdr[1];
        igU32 size = cur - head;
        if (size <= arg1) {
            igU32* walk = hdr + 2;
            p->unk1C = cur - (head & 0x7FFFFFFF);
            while (p->unk1C != p->unkC && (*walk & 0x80000000)) {
                p->unk1C -= *walk++ & 0x7FFFFFFF;
            }
            p->unk20 = walk - 1;
            return;
        }
        igU32* walk = hdr + 2;
        igU32 left = size - (hdr[2] & 0x7FFFFFFF);
        while (left > arg1) {
            left -= *++walk & 0x7FFFFFFF;
        }
        walk[0] |= 0x80000000;
    }
}
