// ig unit .text 0x800F556C: field defaults of the meta object in lbl_8023EBC8.
#include "ig/ig_object.h"

extern "C" void* lbl_8023EBC8;
extern "C" char lbl_80215370[];
extern "C" void* lbl_80241C38;
extern "C" void* lbl_80241C48;
extern "C" void* lbl_80240978;
extern "C" void* lbl_80233B00;
extern "C" void* lbl_80240A78;

extern "C" igS32 fn_80056B18(void* meta);
extern "C" void fn_800566BC(void* meta, const char* name, igS32 count);
extern "C" void* fn_80056674(void* meta, igS32 index);
extern "C" void* fn_800575B0(void* arg);
extern "C" void fn_80056738(void* meta, const char* a, const char* b, const char* c, igS32 index);

/* Name and slot tables of the class, inside lbl_80215370. */
struct Desc800F556C {
    char _00[0x28];
    char name[0x9C - 0x28];
    char a[0xB0 - 0x9C];
    char b[0xC4 - 0xB0];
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

extern "C" void fn_800F556C() {
    void* meta = lbl_8023EBC8;
    Desc800F556C* tbl = (Desc800F556C*)lbl_80215370;
    igS32 idx = fn_80056B18(meta);
    fn_800566BC(meta, tbl->name, 5);

    bind(fn_80056674(meta, idx + 0), &lbl_80241C38, 0);
    bind(fn_80056674(meta, idx + 1), &lbl_80241C48, 1);
    bind(fn_80056674(meta, idx + 2), &lbl_80240978, 1);
    bind(fn_80056674(meta, idx + 3), &lbl_80233B00, 1);
    bind(fn_80056674(meta, idx + 4), &lbl_80240A78, 1);

    fn_80056738(meta, tbl->a, tbl->b, tbl->c, idx);
}
