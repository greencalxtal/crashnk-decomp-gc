// Engine unit .text 0x800A0A58..0x800A0B98: registers ten callback table
// entries, sets two element limits, initialises the shared object pointer and
// installs the object's +0x40 callback (1 function). Reconstructed from the
// retail disassembly; every call's arguments were traced in the asm.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_object.h"

typedef igS32 s32;
typedef igU8 u8;

extern "C" {
extern void* lbl_802398D8;
extern void* lbl_8023B010;
extern void* fn_800A0B98();

struct Table {
    u8 _00[0x1C];
    s32 f1C;
    u8 _20[0xA0];
    s32 fC0;
    u8 _C4[0x24];
    s32 fE8;
    u8 _EC[0x24];
    s32 f110;
};
extern Table lbl_80205A48;
extern s32 fn_80056B18(void* a);
extern void fn_800566BC(void* a, void* b, s32 c);
extern void* fn_80056674(void* a, s32 b);
extern void fn_80056738(void* a, void* b, void* c, void* d, s32 e);
extern void* fn_800575B0(void* a);
extern void fn_80045A94(void* a, s32 b);
extern void fn_8001F2FC(void* a, s32 b);
extern void fn_80069550(void* a, s32 b);
}

struct Element {
    u8 _00[0x38];
    void* f38;
};

extern "C" void fn_800A0A58() {
    Table* table = &lbl_80205A48;
    void* object = lbl_802398D8;
    s32 index = fn_80056B18(object);
    fn_800566BC(object, &table->f1C, 0xA);
    fn_80045A94(fn_80056674(object, index), 0x280);
    fn_80045A94(fn_80056674(object, index + 1), 0x1C0);
    Element* e4 = (Element*)fn_80056674(object, index + 4);
    if (!lbl_8023B010)
        lbl_8023B010 = fn_800575B0(lbl_802329D0->_34);
    e4->f38 = lbl_8023B010;
    fn_8001F2FC(fn_80056674(object, index + 5), 1);
    fn_80069550(fn_80056674(object, index + 7), 0);
    fn_80045A94(fn_80056674(object, index + 8), -1);
    fn_80056738(object, &table->fC0, &table->fE8, &table->f110, index);
    *(void**)((char*)object + 0x40) = (void*)fn_800A0B98;
}

#ifndef PORT
// 0x800A0B98: lazy meta getter for the class at lbl_80239920.
extern "C" {
extern void* lbl_80239920;
extern void fn_800A11D0();
}

extern "C" void* fn_800A0B98() {
    if (lbl_80239920 == 0 || (*(unsigned*)((char*)lbl_80239920 + 0x24) & 4) == 0)
        fn_800A11D0();
    return lbl_80239920;
}
#endif
