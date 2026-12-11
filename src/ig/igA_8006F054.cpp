// Engine unit .text 0x8006F054..0x8006F380: the engine's 64 MB page table over
// the 32-bit address space (3 functions). fn_8006F054 copies a range into the
// pages (allocating a 0x1000-byte page on demand through vtable +0x7C) and
// tracks the lowest/highest touched address; fn_8006F160 checks that a range
// is present and readable; fn_8006F240 finds the first offset of a run of at
// least the requested length. Reconstructed from the retail disassembly;
// every call's arguments were traced in the asm.
#include "ig/ig_object.h"

extern "C" {
extern void* lbl_80233B7C[64];
extern igU32 lbl_801FCD60;
extern igU32 lbl_80233C7C;

igU32 fn_8006F790(void* page, igU32 off);
igU32 fn_8006F830(void* page, igU32 off, igU32 len, igU32 expected, igU32 mask);
void fn_8006F7D0(void* page, igU32 off, igU32 len, void* src);
void* memset(void* p, int c, igU32 n);
}

extern "C" void fn_8006F054(igResult* out, void* self, void* src, igU32 start, igU32 size) {
    igU32 end = start + size;
    igU32 firstPage = start >> 26;
    igU32 lastPage = end >> 26;
    igU32 firstOff = (start >> 12) & 0x3FFF;
    igU32 lastOff = (end >> 12) & 0x3FFF;
    for (igU32 p = firstPage; p <= lastPage; p++) {
        void* page = lbl_80233B7C[p & 0x3F];
        if (!page) {
            page = ((void* (*)(void*, igU32))((void**)*(void**)self)[31])(self, 0x1000);
            memset(page, 0, 0x1000);
            lbl_80233B7C[p & 0x3F] = page;
        }
        igU32 off = (p == firstPage) ? firstOff : 0;
        igU32 lim = (p == lastPage) ? lastOff : 0x4000;
        fn_8006F7D0(page, off, lim - off, src);
    }
    if (start < lbl_801FCD60)
        lbl_801FCD60 = start;
    if (end > lbl_80233C7C)
        lbl_80233C7C = end;
    out->value = lbl_802339D8.value;
}

extern "C" igU32 fn_8006F160(void* unused, igU32 start, igU32 size) {
    if (!size)
        return 0;
    igU32 end = start + size;
    igU32 firstPage = start >> 26;
    igU32 lastPage = end >> 26;
    igU32 firstOff = (start >> 12) & 0x3FFF;
    igU32 lastOff = (end >> 12) & 0x3FFF;
    for (igU32 p = firstPage; p <= lastPage; p++) {
        void* page = lbl_80233B7C[p & 0x3F];
        if (!page)
            continue;
        igU32 off = (p == firstPage) ? firstOff : 0;
        igU32 lim = (p == lastPage) ? lastOff : 0x4000;
        igU32 tag = fn_8006F790(page, off);
        if (tag != 1)
            return 0;
        // Retail passes the run limit as the expected tag and the tag as the
        // mask (r6 = lim - off, r7 = tag); kept as is.
        igU32 n = fn_8006F830(page, off, size, lim - off, tag);
        if (n >= size)
            return 1;
        size -= n;
    }
    return 0;
}

extern "C" igU32 fn_8006F240(void* self, igU32 arg) {
    igU32 minAddr = lbl_801FCD60;
    igU32 maxAddr = lbl_80233C7C;
    igU32 firstPage = minAddr >> 26;
    igU32 lastPage = maxAddr >> 26;
    igU32 need = (arg + 0xFFF) >> 12;
    igU32 found = 0;
    igU32 base = minAddr;
    for (igU32 p = firstPage; p <= lastPage; p++) {
        igU32 off = (p == firstPage) ? ((minAddr >> 12) & 0x3FFF) : 0;
        igU32 pageBase = p << 26;
        igU32 lim = (p == lastPage) ? ((maxAddr >> 12) & 0x3FFF) : 0x4000;
        void* page = lbl_80233B7C[p & 0x3F];
        if (!page)
            continue;
        while (off < lim) {
            igU32 n;
            igU32 tag = fn_8006F790(page, off);
            if (tag == 1) {
                n = fn_8006F830(page, off, need, tag, 3);
                if (!found)
                    base = pageBase + (off << 12);
                found += n;
                if (found >= need)
                    return base;
            } else {
                n = fn_8006F830(page, off, 0x4000, tag, 3);
                found = 0;
            }
            off += n;
        }
    }
    return (igU32)-1;
}
