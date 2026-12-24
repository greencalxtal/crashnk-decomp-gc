// ig unit .text 0x800D4CA4-0x800D4D00 (fn_800D4CA4) and 0x800D4D00-0x800D4E8C
// (fn_800D4D00): the lazily built sampler table cache and a probe object.
#include "ig/ig_twins.h"

extern "C" void* lbl_8023AC08;
extern "C" char lbl_80210618[];

extern "C" igU32 fn_80054328(void* a, void* b, void* c, igS32 n);

extern "C" void* fn_800D4CA4() {
    igU8* tbl = (igU8*)lbl_80210618;
    if (lbl_8023AC08 == 0)
        lbl_8023AC08 = (void*)fn_80054328(tbl + 0x9c, tbl + 0x7c, tbl + 0x8c, 4);
    return lbl_8023AC08;
}

extern "C" char lbl_80210424[];

static inline void releaseRef(void* p) {
    if (p) ((igObject*)p)->release();
}

/* Probe object: builds a 0x50-byte object, reads the engine-global slot, then
 * releases its five reference fields and frees it. */
extern "C" void* fn_800D4D00() {
    igU8* p = (igU8*)__nw__8igObjectFUlP12igMemoryPool(0x50, 0);
    if (p) {
        __ct__8igObjectFv(p);
        *(void**)(p + 0x00) = lbl_80210424;
        *(igU32*)(p + 0x08) = 0;
        *(igU32*)(p + 0x28) = 0;
        *(igU32*)(p + 0x2C) = 0;
        *(igU32*)(p + 0x30) = 0;
        *(igU32*)(p + 0x44) = 0;
    }
    void* result = *(void**)(p + lbl_802329D0->_390);
    if (p) {
        *(void**)(p + 0x00) = lbl_80210424;
        releaseRef(*(void**)(p + 0x44));
        releaseRef(*(void**)(p + 0x30));
        releaseRef(*(void**)(p + 0x2C));
        releaseRef(*(void**)(p + 0x28));
        releaseRef(*(void**)(p + 0x08));
        __dl__8igObjectFPv(p);
    }
    return result;
}
