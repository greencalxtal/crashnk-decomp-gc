// Engine unit .text 0x800A1050..0x800A1190: registers one callback table
// entry with its shared object pointer and installs the +0x3C callback, then
// lazily creates the 0x69-byte singleton (2 functions). Reconstructed from the
// retail disassembly; every call's arguments were traced in the asm.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_object.h"

typedef igS32 s32;
typedef igU8 u8;

extern "C" {
extern void* lbl_80239910;
extern void* lbl_80239908;
extern void* lbl_80239918;
extern void fn_8009EB50();

struct Table {
    u8 _00[0x1C];
    s32 f1C;
    u8 _20[0x0C];
    s32 f2C;
    s32 f30;
    s32 f34;
};
extern Table lbl_80205DE8;

struct Table2 {
    u8 _00[0x3AC];
    s32 f3AC;
    u8 _3B0[0x550 - 0x3B0];
    s32 f550;
    u8 _554[0x6F4 - 0x554];
    s32 f6F4;
};
extern Table2 lbl_80205E20;
extern s32 fn_80056B18(void* a);
extern void fn_800566BC(void* a, void* b, s32 c);
extern void* fn_80056674(void* a, s32 b);
extern void fn_80056738(void* a, void* b, void* c, void* d, s32 e);
extern void* fn_800575B0(void* a);
extern void* fn_80054328(void* a, void* b, void* c, s32 size);
}

struct Element {
    u8 _00[0x34];
    u8 f34;
    u8 _35[0x03];
    void* f38;
};

extern "C" void fn_800A1050() {
    Table* table = &lbl_80205DE8;
    void* object = lbl_80239910;
    s32 index = fn_80056B18(object);
    fn_800566BC(object, &table->f1C, 1);
    Element* e0 = (Element*)fn_80056674(object, index);
    if (!lbl_80239908)
        lbl_80239908 = fn_800575B0(lbl_802329D0->_34);
    e0->f38 = lbl_80239908;
    e0->f34 = 1;
    fn_80056738(object, &table->f2C, &table->f30, &table->f34, index);
    *(void**)((char*)object + 0x3C) = (void*)fn_8009EB50;
}

extern "C" void* fn_800A1134() {
    Table2* table = &lbl_80205E20;
    if (!lbl_80239918)
        lbl_80239918 = fn_80054328((void*)&table->f6F4, (void*)&table->f3AC,
                                  (void*)&table->f550, 0x69);
    return lbl_80239918;
}

#ifndef PORT
extern "C" {
extern void* lbl_80239920;
extern void* fn_800561D8(void* meta, void* pool);
extern void fn_80057158(void (*getMetaObject)(igMetaObject**));
extern void igWindow_getMetaObject(igMetaObject** out);
}

extern "C" void fn_800A11D0();

// 0x800A1190: registers the class and publishes the object.
extern "C" void* fn_800A1190(void* self) {
    fn_800A11D0();
    return fn_800561D8(lbl_80239920, self);
}

// 0x800A11D0: registers the class of lbl_80239920.
extern "C" void fn_800A11D0() {
    fn_80057158(igWindow_getMetaObject);
}
#endif
