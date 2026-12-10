// Engine unit .text 0x80068A9C..0x80068C94: registration of one engine class
// and its twelve properties (1 function). Each property entry is fetched from
// the registration object; default-value objects are created lazily, and the
// object's +0x40 slot is set to the class factory fn_80060234.
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm.
#include "ig/ig_object.h"

extern "C" {
extern void* lbl_80233A18;
extern char lbl_801FC310[];
extern void* lbl_802339E0;
extern void* lbl_80233934;
igU32 fn_80056B18(void* reg);
void* fn_80056674(void* reg, igU32 idx);
void fn_800566BC(void* reg, char* name, igU32 count);
void fn_80056738(void* reg, char* a, char* b, char* c, igU32 idx);
void fn_80071A18(void* obj, igU32 value);
void* fn_800575B0(void* arg);
void fn_80060C3C();
void fn_80060234();
}

extern "C" void fn_80068A9C() {
    void* reg = lbl_80233A18;
    igU32 idx = fn_80056B18(reg);
    fn_800566BC(reg, lbl_801FC310 + 0x18, 8);

    char* o = (char*)fn_80056674(reg, idx);
    if (lbl_802339E0 == 0)
        lbl_802339E0 = fn_800575B0(lbl_802329D0->_34);
    *(void**)(o + 0x38) = lbl_802339E0;
    *(igU8*)(o + 0x34) = 1;

    o = (char*)fn_80056674(reg, idx + 1);
    if (lbl_802339E0 == 0)
        lbl_802339E0 = fn_800575B0(lbl_802329D0->_34);
    *(void**)(o + 0x38) = lbl_802339E0;
    *(igU8*)(o + 0x34) = 1;

    o = (char*)fn_80056674(reg, idx + 2);
    if (lbl_802339E0 == 0)
        lbl_802339E0 = fn_800575B0(lbl_802329D0->_34);
    *(void**)(o + 0x38) = lbl_802339E0;
    *(igU8*)(o + 0x34) = 1;

    o = (char*)fn_80056674(reg, idx + 3);
    fn_80071A18(o, 4);

    o = (char*)fn_80056674(reg, idx + 6);
    if (lbl_80233934 == 0)
        fn_80060C3C();
    *(void**)(o + 0x3C) = lbl_80233934;
    *(igU8*)(o + 0x35) = 1;
    *(igU8*)(o + 0x40) = 1;
    *(igU8*)(o + 0x41) = 1;

    o = (char*)fn_80056674(reg, idx + 7);
    fn_80071A18(o, 0x2000);

    fn_80056738(reg, lbl_801FC310 + 0xA0, lbl_801FC310 + 0xC0, lbl_801FC310 + 0xE0, idx);
    *(void**)((char*)lbl_80233A18 + 0x40) = (void*)fn_80060234;
}
