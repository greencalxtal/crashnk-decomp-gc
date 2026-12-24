// ig unit .text 0x801365F0-0x801366D4

#include "ig/ig_twins.h"

extern "C" igS32 fn_80056B18(igMetaObject* meta);
extern "C" void fn_800566BC(igMetaObject* meta, const char* name, int count);
extern "C" char* fn_80056674(igMetaObject* meta, igS32 index);
extern "C" void* fn_800575B0(void* pool);
extern "C" void fn_80056738(igMetaObject* meta, const char* a, const char* b, const char* c, igS32 index);

struct Names {
    char s[0x200]; // string table of the class; keeps its base in a register
};

// lazily looked up meta object cached in a static slot
static inline void* cached(void*& slot) {
    if (slot == 0)
        slot = fn_800575B0(lbl_802329D0->_34);
    return slot;
}

extern "C" igMetaObject* lbl_802424C0;
extern "C" char lbl_8021DD10[];
extern "C" void* lbl_80241B30;
extern "C" void fn_80048270(void* field, long long value);
extern "C" void fn_80056B24(void (*callback)());
extern "C" void fn_80136700();

extern "C" void fn_801365F0() {
    igMetaObject* meta = lbl_802424C0;
    Names* base = (Names*)lbl_8021DD10;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, base->s + 0x14, 5);
    fn_80048270(fn_80056674(meta, n + 2), -1);
    char* f = fn_80056674(meta, n + 4);
    *(void**)(f + 0x38) = cached(lbl_80241B30);
    fn_80056738(meta, base->s + 0x78, base->s + 0x8C, base->s + 0xA0, n);
    fn_80056B24(fn_80136700);
}
