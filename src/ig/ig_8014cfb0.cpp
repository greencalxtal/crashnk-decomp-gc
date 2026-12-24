// ig unit .text 0x8014CFB0..0x8014D15C: field setup of one class (fn_8014CFB0).
// Equivalent: the table is addressed by byte offsets; igMetaField +0x34 (flag) and +0x38 (default) are raw offsets.

#include "ig/ig_meta_class.h"

extern "C" void* lbl_802427E0;
extern "C" void* lbl_80240A60;
extern "C" void* lbl_80242778;
extern "C" void* lbl_8023F728;
extern "C" void* lbl_80239430;
extern "C" char lbl_80220728[];
extern "C" void* fn_800575B0(void* p);

// shortcut: the class default is created once from the engine globals (+0x34) and cached in the slot.
static void* classDefault(void** slot) {
    if (*slot == 0)
        *slot = fn_800575B0(*(void**)((char*)lbl_802329D0 + 0x34));
    return *slot;
}

static void fieldDefault(igMetaObject* meta, igS32 index, void** slot, igU8 flag) {
    char* f = (char*)fn_80056674(meta, index);
    *(void**)(f + 0x38) = classDefault(slot);
    if (flag)
        f[0x34] = 1;
}

extern "C" void fn_8014CFB0() {
    igMetaObject* meta = (igMetaObject*)lbl_802427E0;
    igS32 base = fn_80056B18(meta);
    fn_800566BC(meta, lbl_80220728 + 0x28, 4);
    fieldDefault(meta, base + 0, &lbl_80240A60, 0);
    fieldDefault(meta, base + 1, &lbl_80242778, 0);
    fieldDefault(meta, base + 2, &lbl_8023F728, 1);
    fieldDefault(meta, base + 3, &lbl_80239430, 0);
    fn_80056738(meta, lbl_80220728 + 0x70, lbl_80220728 + 0x80, lbl_80220728 + 0x90, base);
}
