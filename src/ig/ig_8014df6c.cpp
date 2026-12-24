// ig unit .text 0x8014DF6C..0x8014E074: field setup of one class with two function-pointer fields (fn_8014DF6C).

#include "ig/ig_meta_class.h"

extern "C" void* lbl_80242828;
extern "C" void* lbl_802425A0;
extern "C" char lbl_80220AD0[];
extern "C" void* fn_800575B0(void* p);
extern "C" void fn_800A1134();
extern "C" void fn_8009E4F8();
extern "C" void fn_80031D30(void* field, const char* name);

// shortcut: the class default is created once from the engine globals (+0x34) and cached in the slot.
static void* classDefault(void** slot) {
    if (*slot == 0)
        *slot = fn_800575B0(*(void**)((char*)lbl_802329D0 + 0x34));
    return *slot;
}

extern "C" void fn_8014DF6C() {
    igMetaObject* meta = (igMetaObject*)lbl_80242828;
    igS32 base = fn_80056B18(meta);
    fn_800566BC(meta, lbl_80220AD0 + 0x18, 3);
    char* f = (char*)fn_80056674(meta, base);
    fn_80031D30(f, lbl_80220AD0 + 0x60);
    *(igU32*)(f + 0x34) = (igU32)fn_800A1134;
    f = (char*)fn_80056674(meta, base + 1);
    fn_80031D30(f, lbl_80220AD0 + 0x64);
    *(igU32*)(f + 0x34) = (igU32)fn_8009E4F8;
    f = (char*)fn_80056674(meta, base + 2);
    *(void**)(f + 0x38) = classDefault(&lbl_802425A0);
    fn_80056738(meta, lbl_80220AD0 + 0x3C, lbl_80220AD0 + 0x48, lbl_80220AD0 + 0x54, base);
}
