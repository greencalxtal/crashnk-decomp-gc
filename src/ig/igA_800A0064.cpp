// Engine unit .text 0x800A0064..0x800A01B8: registers ten callback table
// entries, initialises the element types and the shared object pointer
// (1 function). Reconstructed from the retail disassembly; every call's
// arguments were traced in the asm. Flags: cflags_engine (GC/2.7).

#include "ig/ig_object.h"

typedef igS32 s32;
typedef igU8 u8;

extern "C" {
extern void* lbl_802398A8;
extern void* lbl_80239920;

struct Table {
    u8 _00[0x20];
    s32 f20;
    u8 _24[0xBC];
    s32 fE0;
    u8 _E4[0x24];
    s32 f108;
    u8 _10C[0x24];
    s32 f130;
};
extern Table lbl_80205740;
extern s32 fn_80056B18(void* a);
extern void fn_800566BC(void* a, void* b, s32 c);
extern void* fn_80056674(void* a, s32 b);
extern void fn_80056738(void* a, void* b, void* c, void* d, s32 e);
extern void* fn_800575B0(void* a);
extern void fn_80072D28(void* a, s32 b);
extern void fn_800710F8(void* a, s32 b);
}

struct Element {
    u8 _00[0x34];
    s32 f34;
    void* f38;
};

extern "C" void fn_800A0064() {
    char* table = (char*)&lbl_80205740;
    void* object = lbl_802398A8;
    s32 index = fn_80056B18(object);
    fn_800566BC(object, table + 0x20, 0xA);
    Element* e = (Element*)fn_80056674(object, index);
    e->f34 = 2;
    e = (Element*)fn_80056674(object, index + 1);
    e->f34 = 2;
    e = (Element*)fn_80056674(object, index + 3);
    fn_80072D28(e, 0xFFFF);
    Element* e4 = (Element*)fn_80056674(object, index + 4);
    if (!lbl_80239920)
        lbl_80239920 = fn_800575B0(lbl_802329D0->_34);
    e4->f38 = lbl_80239920;
    fn_800710F8(fn_80056674(object, index + 5), 0);
    fn_800710F8(fn_80056674(object, index + 6), 0);
    fn_800710F8(fn_80056674(object, index + 7), 0);
    fn_800710F8(fn_80056674(object, index + 8), 0);
    fn_80056738(object, table + 0xE0, table + 0x108, table + 0x130, index);
}

#ifndef PORT
// 0x800A01B8: returns the global object pointer.
extern "C" {
extern void* lbl_80239828;
}

extern "C" void* fn_800A01B8() {
    return lbl_80239828;
}
#endif
