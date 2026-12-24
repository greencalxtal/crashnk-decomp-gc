// fn_8013DBD4: field registration of a class (cached default in lbl_80242518).
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
extern void* lbl_80242520;
extern char lbl_8021E168[];
extern void* lbl_80242518;
igS32 fn_80056B18(void* meta);
void fn_800566BC(void* meta, void* creators, igS32 count);
void* fn_80056674(void* meta, igS32 index);
void fn_80056738(void* meta, void* names, void* slots, void* offsets, igS32 first);
void* fn_800575B0(void* pool);
}

static inline void* cached(void*& slot) {
    if (!slot)
        slot = fn_800575B0(lbl_802329D0->_34);
    return slot;
}

extern "C" void fn_8013DBD4() {
    void* meta = lbl_80242520;
    char* base = lbl_8021E168;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x1C, 1);
    char* f = (char*)fn_80056674(meta, n);
    *(void**)(f + 0x38) = cached(lbl_80242518);
    f[0x34] = 1;
    f[0x26] = 0;
    fn_80056738(meta, base + 0x30, base + 0x34, base + 0x38, n);
}
