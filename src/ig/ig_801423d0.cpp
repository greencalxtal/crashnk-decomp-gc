// fn_801423D0: field registration of a class with two cached defaults.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
extern void* lbl_802425E8;
extern char lbl_8021ED88[];
extern void* lbl_802425E0;
extern void* lbl_802396C8;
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

extern "C" void fn_801423D0() {
    void* meta = lbl_802425E8;
    char* base = lbl_8021ED88;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x1C, 2);
    char* f = (char*)fn_80056674(meta, n);
    *(void**)(f + 0x38) = cached(lbl_802425E0);
    f[0x34] = 1;
    f = (char*)fn_80056674(meta, n + 1);
    *(void**)(f + 0x38) = cached(lbl_802396C8);
    f[0x34] = 1;
    fn_80056738(meta, base + 0x48, base + 0x50, base + 0x58, n);
}
