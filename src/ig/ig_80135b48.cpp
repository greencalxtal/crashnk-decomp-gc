// ig unit .text 0x80135B48-0x80135E70

#include "ig/ig_twins.h"

extern "C" void* fn_800575B0(void* pool);
extern "C" void fn_8005D548(void* self, igS32 a);
extern "C" char lbl_802422F8[];
extern "C" char lbl_8021DBE8[];
extern "C" void* lbl_802392D8;
extern "C" void* lbl_80242508;
extern "C" void* lbl_80240A80;

static inline void* cached(void*& slot) {
    if (slot == 0)
        slot = fn_800575B0(lbl_802329D0->_34);
    return slot;
}

static inline char* editField(igMetaObject* meta, const char* name, igS32& index) {
    void* field = fn_80056688(meta, name);
    index = ((igFieldArray*)meta->_fields)->indexOf(field);
    return (char*)fn_8005A4DC(field, 1);
}

static inline void refField(igMetaObject* meta, const char* name, void*& slot, void* setter) {
    igS32 index;
    char* f = editField(meta, name, index);
    *(void**)(f + 0x38) = cached(slot);
    f[0x34] = 1;
    f[0x26] = 0;
    *(void**)(f + 0x1C) = setter;
    fn_800565F4(meta, index, (igMetaField*)f);
}

extern "C" void fn_80135B48() {
    char* bss = lbl_802422F8;
    char* names = lbl_8021DBE8;
    igMetaObject* meta = *(igMetaObject**)(bss + 0x1A8);
    refField(meta, names + 0x28, lbl_802392D8, bss + 0x1AC);
    refField(meta, names + 0x38, lbl_802392D8, bss + 0x1B0);

    igS32 index;
    char* f = editField(meta, names + 0x48, index);
    *(void**)(f + 0x38) = cached(lbl_80242508);
    fn_8005D548(f, 0);
    f[0x26] = 0;
    *(void**)(f + 0x1C) = bss + 0x1B4;
    fn_800565F4(meta, index, (igMetaField*)f);

    refField(meta, names + 0x54, lbl_80240A80, bss + 0x1B8);
}
