// ig unit .text 0x80167E94-0x801682EC (fn_80167E94): binds the cached default
// values of the engine meta object in lbl_80242910 to twelve of its fields
// (flag byte at +0x34 for nine of them), then hands the name and slot tables
// of lbl_80224890 to fn_80056738. Same shape as fn_80149E2C.
#include "ig/ig_object.h"

extern "C" void* lbl_80242910;
extern "C" char lbl_80224890[];
extern "C" void* lbl_802428E8;
extern "C" void* lbl_80242970;
extern "C" void* lbl_80233378;
extern "C" void* lbl_80239920;
extern "C" void* lbl_8023B010;
extern "C" void* lbl_80242880;
extern "C" void* lbl_80242698;
extern "C" void* lbl_80242908;
extern "C" void* lbl_802429C8;
extern "C" void* lbl_80242888;
extern "C" void* lbl_80233D00;
extern "C" void* lbl_80242968;

extern "C" igS32 fn_80056B18(void* meta);
extern "C" void fn_800566BC(void* meta, const char* name, igS32 count);
extern "C" void* fn_80056674(void* meta, igS32 index);
extern "C" void* fn_800575B0(void* arg);
extern "C" void fn_80056738(void* meta, const char* a, const char* b, const char* c, igS32 index);

/* Fills the cache slot from the engine globals on first use, then returns it. */
static void* cached(void** slot) {
    if (*slot == 0)
        *slot = fn_800575B0(lbl_802329D0->_34);
    return *slot;
}

/* Points a field's default value at the cached object; `flagged` also sets
 * the byte at +0x34 that the engine reads as "has default". */
static void bind(void* field, void** slot, igU8 flagged) {
    igU8* f = (igU8*)field;
    *(void**)(f + 0x38) = cached(slot);
    if (flagged)
        f[0x34] = 1;
}

extern "C" void fn_80167E94() {
    void* meta = lbl_80242910;
    const char* tbl = lbl_80224890;
    igS32 idx = fn_80056B18(meta);
    fn_800566BC(meta, tbl + 0x44, 0x13);

    bind(fn_80056674(meta, idx + 0), &lbl_802428E8, 1);
    bind(fn_80056674(meta, idx + 1), &lbl_80242970, 1);
    bind(fn_80056674(meta, idx + 2), &lbl_80233378, 1);
    bind(fn_80056674(meta, idx + 3), &lbl_80239920, 0);
    bind(fn_80056674(meta, idx + 4), &lbl_8023B010, 0);
    bind(fn_80056674(meta, idx + 5), &lbl_80242880, 1);
    bind(fn_80056674(meta, idx + 6), &lbl_80242698, 1);
    bind(fn_80056674(meta, idx + 7), &lbl_80242908, 1);
    bind(fn_80056674(meta, idx + 8), &lbl_802429C8, 1);
    bind(fn_80056674(meta, idx + 9), &lbl_80242888, 1);
    bind(fn_80056674(meta, idx + 0xA), &lbl_80233D00, 1);
    bind(fn_80056674(meta, idx + 0x12), &lbl_80242968, 1);

    fn_80056738(meta, tbl + 0x19C, tbl + 0x1E8, tbl + 0x234, idx);
}
