// fn_8013DFD8: field registration of a class with five fields.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
extern void* lbl_80242528;
extern char lbl_8021E1F8[];
extern void* lbl_802337FC;
extern void* lbl_802335F8;
extern void* lbl_80242510;
void fn_80069550(void* field, igS32 value);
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

extern "C" void fn_8013DFD8() {
    void* meta = lbl_80242528;
    char* base = lbl_8021E1F8;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x14, 5);
    char* f = (char*)fn_80056674(meta, n);
    *(void**)(f + 0x38) = lbl_802337FC;
    f[0x34] = 1;
    f = (char*)fn_80056674(meta, n + 1);
    *(void**)(f + 0x38) = lbl_802335F8;
    f[0x26] = 0;
    fn_80069550(fn_80056674(meta, n + 2), 0);
    fn_80069550(fn_80056674(meta, n + 3), 0);
    f = (char*)fn_80056674(meta, n + 4);
    *(void**)(f + 0x38) = cached(lbl_80242510);
    fn_80056738(meta, base + 0x70, base + 0x84, base + 0x98, n);
}
