// ig unit .text 0x800F5E94: field default of the meta object in lbl_8023EBE8.
#include "ig/ig_object.h"

extern "C" void* lbl_8023EBE8;
extern "C" char lbl_80215648[];
extern "C" void* lbl_802392C8;

extern "C" igS32 fn_80056B18(void* meta);
extern "C" void fn_800566BC(void* meta, const char* name, igS32 count);
extern "C" void* fn_80056674(void* meta, igS32 index);
extern "C" void* fn_800575B0(void* arg);
extern "C" void fn_80056738(void* meta, const char* a, const char* b, const char* c, igS32 index);

/* Name and slot tables of the class, inside lbl_80215648. */
struct Desc800F5E94 {
    char _00[0x14];
    char name[0x34 - 0x14];
    char a[0x3C - 0x34];
    char b[0x44 - 0x3C];
    char c[4];
};

/* Fills the cache slot from the engine globals on first use, then returns it. */
static inline void* cached(void** slot) {
    if (*slot == 0)
        *slot = fn_800575B0(lbl_802329D0->_34);
    return *slot;
}

/* Points a field's default value at the cached object; `flagged` also sets
 * the byte at +0x34 that the engine reads as "has default". */
static inline void bind(void* field, void** slot, igU8 flagged) {
    igU8* f = (igU8*)field;
    *(void**)(f + 0x38) = cached(slot);
    if (flagged)
        f[0x34] = 1;
}

extern "C" void fn_800F5E94() {
    void* meta = lbl_8023EBE8;
    Desc800F5E94* tbl = (Desc800F5E94*)lbl_80215648;
    igS32 idx = fn_80056B18(meta);
    fn_800566BC(meta, tbl->name, 2);

    bind(fn_80056674(meta, idx + 0), &lbl_802392C8, 1);

    fn_80056738(meta, tbl->a, tbl->b, tbl->c, idx);
}
