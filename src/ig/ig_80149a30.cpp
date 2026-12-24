// Engine unit .text 0x80149A30..0x80149AFC: meta field setup for the global meta object (fn_80149A30).
#include "ig/ig_twins.h"

extern "C" void* lbl_80242730;
extern "C" void* lbl_80242738;
extern "C" char lbl_8021FEA8[];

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

extern "C" void fn_80149A30() {
    void* meta = lbl_80242730;
    char* tbl = lbl_8021FEA8;
    igS32 idx = fn_80056B18(meta);
    fn_800566BC(meta, tbl + 0x1c, 1);
    igU8* f = (igU8*)fn_80056674(meta, idx);
    *(void**)(f + 0x38) = ensureGlobal(lbl_80242738);
    f[0x3c] = 0;
    fn_80056738(meta, tbl + 0x2c, tbl + 0x30, tbl + 0x34, idx);
}
