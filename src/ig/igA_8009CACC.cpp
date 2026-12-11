// Engine unit .text 0x8009CACC..0x8009CBFC: registers seven callback table
// entries, lazily creates a shared object through fn_800575B0 and initialises
// the element flags (1 function). Reconstructed from the retail disassembly;
// every call's arguments were traced in the asm. Flags: cflags_engine (GC/2.7).

#include "ig/ig_object.h"

typedef igS32 s32;
typedef igU8 u8;

extern "C" {
extern void* lbl_802397C0;
extern void* lbl_80242558;

struct Table {
    u8 _00[0x24];
    s32 f24;
    u8 _28[0xB0];
    s32 fD8;
    u8 _DC[0x18];
    s32 fF4;
    u8 _F8[0x18];
    s32 f110;
};
extern Table lbl_80204530;
extern s32 fn_80056B18(void* a);
extern void fn_800566BC(void* a, void* b, s32 c);
extern void* fn_80056674(void* a, s32 b);
extern void fn_80056738(void* a, void* b, void* c, void* d, s32 e);
extern void* fn_800575B0(void* a);
extern void fn_80045A94(void* a, s32 b);
}

struct Element {
    u8 _00[0x26];
    u8 f26;
    u8 _27[0x05];
    u8 f2C;
    u8 _2D[0x07];
    u8 f34;
    u8 _35[0x03];
    void* f38;
};

extern "C" void fn_8009CACC() {
    Table* table = &lbl_80204530;
    void* object = lbl_802397C0;
    s32 index = fn_80056B18(object);
    fn_800566BC(object, &table->f24, 7);
    Element* e0 = (Element*)fn_80056674(object, index);
    if (!lbl_80242558)
        lbl_80242558 = fn_800575B0(lbl_802329D0->_34);
    e0->f38 = lbl_80242558;
    e0->f34 = 1;
    Element* e3 = (Element*)fn_80056674(object, index + 3);
    e3->f26 = 0;
    e3->f2C = 3;
    Element* e4 = (Element*)fn_80056674(object, index + 4);
    e4->f26 = 0;
    Element* e5 = (Element*)fn_80056674(object, index + 5);
    e5->f26 = 0;
    Element* e6 = (Element*)fn_80056674(object, index + 6);
    e6->f26 = 0;
    fn_80045A94(e6, -1);
    e6->f26 = 0;
    fn_80056738(object, &table->fD8, &table->fF4, &table->f110, index);
}

#ifndef PORT
// 0x8009CBFC: forwards the second argument with the byte at +0xC.
extern "C" {
void fn_800E4088(void* a, unsigned char b);
}

extern "C" void fn_8009CBFC(void* self, void* arg) {
    fn_800E4088(arg, *(unsigned char*)((char*)self + 0xC));
}
#endif
