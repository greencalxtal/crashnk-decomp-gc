// ig unit .text 0x8014D3C0..0x8014D4A8: field setup of one class (fn_8014D3C0).

#include "ig/ig_meta_class.h"

extern "C" void* lbl_802427F8;
extern "C" void* lbl_802426D0;
extern "C" char lbl_80220828[];
extern "C" float lbl_801E7FF8;
extern "C" void* fn_800575B0(void* p);
extern "C" void fn_800AD3B4(void* field, float* vec);

// shortcut: the class default is created once from the engine globals (+0x34) and cached in the slot.
static void* classDefault(void** slot) {
    if (*slot == 0)
        *slot = fn_800575B0(*(void**)((char*)lbl_802329D0 + 0x34));
    return *slot;
}

extern "C" void fn_8014D3C0() {
    igMetaObject* meta = (igMetaObject*)lbl_802427F8;
    igS32 base = fn_80056B18(meta);
    fn_800566BC(meta, lbl_80220828 + 0x18, 2);
    char* f = (char*)fn_80056674(meta, base);
    *(void**)(f + 0x38) = classDefault(&lbl_802426D0);
    f = (char*)fn_80056674(meta, base + 1);
    float vec[2] = {lbl_801E7FF8, lbl_801E7FF8};
    fn_800AD3B4(f, vec);
    fn_80056738(meta, lbl_80220828 + 0x3c, lbl_80220828 + 0x44, lbl_80220828 + 0x4c, base);
}
