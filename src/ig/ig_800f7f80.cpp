// ig unit .text 0x800F7F80: field defaults of the meta object in lbl_8023EC08.
#include "ig/ig_object.h"

extern "C" void* lbl_8023EC08;
extern "C" char lbl_80215838[];
extern "C" void* lbl_802392B8;
extern "C" void* lbl_80241FC8;

extern "C" igS32 fn_80056B18(void* meta);
extern "C" void fn_800566BC(void* meta, const char* name, igS32 count);
extern "C" void* fn_80056674(void* meta, igS32 index);
extern "C" void* fn_800575B0(void* arg);
extern "C" void fn_80056738(void* meta, const char* a, const char* b, const char* c, igS32 index);
extern "C" void fn_80045A94(void* field, igS32 value);

/* Name and slot tables of the class, inside lbl_80215838. */
struct Desc800F7F80 {
    char _00[0x1C];
    char name[0xE4 - 0x1C];
    char a[0x104 - 0xE4];
    char b[0x124 - 0x104];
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

/* Field kind that keeps its default at +0x38 and clears the byte at +0x3C. */
static inline void bindAt3C(void* field, void** slot) {
    igU8* f = (igU8*)field;
    *(void**)(f + 0x38) = cached(slot);
    f[0x3C] = 0;
}

extern "C" void fn_800F7F80() {
    void* meta = lbl_8023EC08;
    Desc800F7F80* tbl = (Desc800F7F80*)lbl_80215838;
    igS32 idx = fn_80056B18(meta);
    fn_800566BC(meta, tbl->name, 8);

    bind(fn_80056674(meta, idx + 0), &lbl_802392B8, 0);
    fn_80045A94(fn_80056674(meta, idx + 1), -1);
    bindAt3C(fn_80056674(meta, idx + 4), &lbl_802392B8);
    bindAt3C(fn_80056674(meta, idx + 6), &lbl_802392B8);
    bindAt3C(fn_80056674(meta, idx + 7), &lbl_80241FC8);

    fn_80056738(meta, tbl->a, tbl->b, tbl->c, idx);
}
