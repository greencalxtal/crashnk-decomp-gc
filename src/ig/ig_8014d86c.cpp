// ig unit .text 0x8014D86C..0x8014DAD4: field setup of one class (fn_8014D86C).

#include "ig/ig_meta_class.h"

extern "C" void* lbl_80242808;
extern "C" void* lbl_802427E0;
extern "C" void* lbl_80242778;
extern "C" void* lbl_802428C8;
extern "C" void* lbl_8023EBE8;
extern "C" void* lbl_802427F8;
extern "C" void* lbl_802422C8;
extern "C" char lbl_802208D0[];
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

extern "C" void fn_8014D86C() {
    igMetaObject* meta = (igMetaObject*)lbl_80242808;
    igS32 base = fn_80056B18(meta);
    fn_800566BC(meta, lbl_802208D0 + 0x28, 7);
    fieldDefault(meta, base + 0, &lbl_802427E0, 1);
    fieldDefault(meta, base + 1, &lbl_80242778, 1);
    fieldDefault(meta, base + 2, &lbl_802428C8, 1);
    fieldDefault(meta, base + 3, &lbl_8023EBE8, 1);
    fieldDefault(meta, base + 4, &lbl_802427F8, 0);
    fieldDefault(meta, base + 5, &lbl_802422C8, 1);
    fn_80056738(meta, lbl_802208D0 + 0xA8, lbl_802208D0 + 0xC4, lbl_802208D0 + 0xE0, base);
}
