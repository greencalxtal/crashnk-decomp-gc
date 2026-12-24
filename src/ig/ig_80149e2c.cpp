// Engine unit .text 0x80149E2C..0x8014A084: meta field setup for the engine meta object, six slots (fn_80149E2C).
#include "ig/ig_twins.h"

extern "C" void* lbl_80242738;
extern "C" void* lbl_80242708;
extern "C" void* lbl_80242710;
extern "C" void* lbl_802426F8;
extern "C" void* lbl_80242808;
extern "C" void* lbl_80242730;
extern "C" char lbl_8021FF30[];

extern "C" igS32 fn_80056B18(void* meta);
extern "C" void fn_800566BC(void* meta, void* creators, igS32 count);
extern "C" void* fn_80056674(void* meta, igS32 index);
extern "C" void* fn_800575B0(void* p);
extern "C" void fn_80056738(void* meta, void* a, void* b, void* c, igS32 index);

static void* ensureGlobal(void*& slot) {
    if (!slot)
        slot = fn_800575B0(lbl_802329D0->_34);
    return slot;
}

extern "C" void fn_80149E2C() {
    void* meta = lbl_80242738;
    char* tbl = lbl_8021FF30;
    igS32 idx = fn_80056B18(meta);
    fn_800566BC(meta, tbl + 0x28, 7);
    igU8* f = (igU8*)fn_80056674(meta, idx);
    *(void**)(f + 0x38) = ensureGlobal(lbl_80242708);
    f = (igU8*)fn_80056674(meta, idx + 1);
    *(void**)(f + 0x38) = ensureGlobal(lbl_80242710);
    f = (igU8*)fn_80056674(meta, idx + 2);
    *(void**)(f + 0x38) = ensureGlobal(lbl_802426F8);
    f = (igU8*)fn_80056674(meta, idx + 3);
    *(void**)(f + 0x38) = ensureGlobal(lbl_80242738);
    f[0x3c] = 0;
    f = (igU8*)fn_80056674(meta, idx + 4);
    *(void**)(f + 0x38) = ensureGlobal(lbl_80242808);
    f[0x3c] = 0;
    f = (igU8*)fn_80056674(meta, idx + 5);
    *(void**)(f + 0x38) = ensureGlobal(lbl_80242730);
    f[0x34] = 1;
    fn_80056738(meta, tbl + 0x84, tbl + 0xa0, tbl + 0xbc, idx);
}
