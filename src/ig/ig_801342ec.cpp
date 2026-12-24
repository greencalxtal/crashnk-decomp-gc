// ig unit .text 0x801342EC-0x801345A8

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

extern "C" igMetaObject* lbl_80242268;
extern "C" char lbl_8021D550[];
extern "C" void* lbl_80232B18;
extern "C" void* lbl_80239990;
extern "C" void* lbl_8023F8E8;
extern "C" char lbl_80242270[];
extern "C" void fn_8005D548(void* self, igS32 a);
extern "C" void fn_800710F8(void* field, igS32 value);
extern "C" void fn_80048270(void* field, long long value);

extern "C" void fn_801342EC() {
    igMetaObject* meta = lbl_80242268;
    Names* base = (Names*)lbl_8021D550;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, base->s + 0x28, 9);
    char* f = fn_80056674(meta, n);
    *(void**)(f + 0x38) = cached(lbl_80232B18);
    f[0x34] = 1;

    void* field = fn_80056688(meta, base->s + 0x184);
    igS32 index = ((igFieldArray*)meta->_fields)->indexOf(field);
    f = (char*)fn_8005A4DC(field, 1);
    fn_8005D548(f, 0);
    f[0x34] = 0;
    *(void**)(f + 0x1C) = lbl_80242270;
    fn_800565F4(meta, index, (igMetaField*)f);

    f = fn_80056674(meta, n + 1);
    *(void**)(f + 0x38) = cached(lbl_80239990);
    f = fn_80056674(meta, n + 2);
    *(void**)(f + 0x38) = cached(lbl_80239990);
    f = fn_80056674(meta, n + 3);
    *(void**)(f + 0x38) = cached(lbl_80239990);
    fn_800710F8(fn_80056674(meta, n + 4), 0xB);
    f = fn_80056674(meta, n + 5);
    *(igS32*)(f + 0x34) = 3;
    fn_80048270(fn_80056674(meta, n + 7), -1);
    f = fn_80056674(meta, n + 8);
    *(void**)(f + 0x38) = cached(lbl_8023F8E8);
    fn_80056738(meta, base->s + 0x118, base->s + 0x13C, base->s + 0x160, n);
}
