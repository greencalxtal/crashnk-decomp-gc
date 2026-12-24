// ig unit .text 0x800F8890: field defaults of the meta object in lbl_8023EC38.
#include "ig/ig_object.h"

extern "C" void* lbl_8023EC38;
extern "C" char lbl_80215B98[];
extern "C" void* lbl_80232AF8;
extern "C" void* lbl_80239290;
extern "C" void* lbl_802392C8;
extern "C" void* lbl_802392D0;
extern "C" void* lbl_8023A2A8;
extern "C" void* lbl_8023EC30;
extern "C" void* lbl_80241B40;
extern "C" void* lbl_80233394;

extern "C" igS32 fn_80056B18(void* meta);
extern "C" void fn_800566BC(void* meta, const char* name, igS32 count);
extern "C" void* fn_80056674(void* meta, igS32 index);
extern "C" void* fn_800575B0(void* arg);
extern "C" void fn_80056738(void* meta, const char* a, const char* b, const char* c, igS32 index);
extern "C" void fn_80045CE0();
extern "C" void fn_80056B24(void* callback);
extern "C" void fn_800F8D0C();

/* Name and slot tables of the class, inside lbl_80215B98. */
struct Desc800F8890 {
    char _00[0x38];
    char name[0x1C8 - 0x38];
    char a[0x20C - 0x1C8];
    char b[0x250 - 0x20C];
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

extern "C" void fn_800F8890() {
    void* meta = lbl_8023EC38;
    Desc800F8890* tbl = (Desc800F8890*)lbl_80215B98;
    igS32 idx = fn_80056B18(meta);
    fn_800566BC(meta, tbl->name, 0x11);

    bind(fn_80056674(meta, idx + 1), &lbl_8023EC30, 1);
    bind(fn_80056674(meta, idx + 2), &lbl_802392C8, 1);
    bind(fn_80056674(meta, idx + 3), &lbl_80232AF8, 1);
    bind(fn_80056674(meta, idx + 4), &lbl_80232AF8, 1);
    bind(fn_80056674(meta, idx + 5), &lbl_80232AF8, 1);
    bind(fn_80056674(meta, idx + 6), &lbl_802392D0, 1);
    bind(fn_80056674(meta, idx + 7), &lbl_80232AF8, 1);
    bind(fn_80056674(meta, idx + 8), &lbl_802392D0, 1);
    bind(fn_80056674(meta, idx + 0xA), &lbl_8023A2A8, 0);
    bind(fn_80056674(meta, idx + 0xB), &lbl_80239290, 0);
    bind(fn_80056674(meta, idx + 0xD), &lbl_80241B40, 1);

    /* Last field: its default sits at +0x3C, and the slot is filled by
     * fn_80045CE0 instead of fn_800575B0. */
    igU8* f = (igU8*)fn_80056674(meta, idx + 0xF);
    if (lbl_80233394 == 0)
        fn_80045CE0();
    *(void**)(f + 0x3C) = lbl_80233394;
    f[0x35] = 1;
    f[0x40] = 1;
    f[0x41] = 1;


    fn_80056738(meta, tbl->a, tbl->b, tbl->c, idx);
    fn_80056B24((void*)fn_800F8D0C);
}
