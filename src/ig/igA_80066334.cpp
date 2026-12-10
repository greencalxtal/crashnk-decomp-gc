// Engine unit .text 0x80066334..0x8006666C: registration of one engine class
// and its sixteen properties (2 functions). Property entries come from the
// registration object; default-value objects are created lazily, and the
// .ctors word at 0x801E6128 installs fn_80066650, which initialises two
// engine result globals.
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm.
#include "ig/ig_meta_class.h"

extern "C" {
extern igMetaObject* lbl_80233990;
extern char lbl_801FBCA8[];
extern igMetaField* lbl_80232BB0;
extern igMetaField* lbl_80232BE8;
extern igMetaField* lbl_80233918;
extern igMetaField* lbl_80233CA8;
extern igMetaField* lbl_80233B00;
extern igMetaField* lbl_80232AF8;
extern igMetaField* lbl_80233500;

igMetaField* fn_800575B0(void* arg);
void fn_8001F2FC(igMetaField* field, igS32 n);
void fn_80045A94(igMetaField* field, igS32 n);

// Property entry returned by fn_80056674.
struct Entry : igObject {
    igU8 _08[0x26 - 0x08];
    igU8 b26;           // 0x26
    igU8 _27[0x34 - 0x27];
    igU8 b34;           // 0x34
    igU8 _35[3];
    igMetaField* p38;   // 0x38
};
}

extern "C" void fn_80066334() {
    igMetaObject* reg = lbl_80233990;
    igS32 idx = fn_80056B18(reg);
    fn_800566BC(reg, lbl_801FBCA8 + 0x28, 0x10);

    Entry* o = (Entry*)fn_80056674(reg, idx);
    if (!lbl_80232BB0)
        lbl_80232BB0 = fn_800575B0(lbl_802329D0->_34);
    o->p38 = lbl_80232BB0;

    o = (Entry*)fn_80056674(reg, idx + 1);
    if (!lbl_80232BE8)
        lbl_80232BE8 = fn_800575B0(lbl_802329D0->_34);
    o->p38 = lbl_80232BE8;
    o->b34 = 1;
    o->b26 = 0;

    fn_80069550(fn_80056674(reg, idx + 2), 0);
    fn_80069550(fn_80056674(reg, idx + 3), 0);

    o = (Entry*)fn_80056674(reg, idx + 5);
    if (!lbl_80233918)
        lbl_80233918 = fn_800575B0(lbl_802329D0->_34);
    o->p38 = lbl_80233918;

    o = (Entry*)fn_80056674(reg, idx + 6);
    if (!lbl_80233CA8)
        lbl_80233CA8 = fn_800575B0(lbl_802329D0->_34);
    o->p38 = lbl_80233CA8;

    fn_8001F2FC(fn_80056674(reg, idx + 7), 1);

    o = (Entry*)fn_80056674(reg, idx + 8);
    if (!lbl_80233B00)
        lbl_80233B00 = fn_800575B0(lbl_802329D0->_34);
    o->p38 = lbl_80233B00;
    o->b26 = 0;

    o = (Entry*)fn_80056674(reg, idx + 9);
    if (!lbl_80232AF8)
        lbl_80232AF8 = fn_800575B0(lbl_802329D0->_34);
    o->p38 = lbl_80232AF8;
    o->b26 = 0;

    fn_8001F2FC(fn_80056674(reg, idx + 0xA), 1);

    ((Entry*)fn_80056674(reg, idx + 0xB))->p38 = lbl_80233500;
    ((Entry*)fn_80056674(reg, idx + 0xC))->p38 = lbl_80233500;
    ((Entry*)fn_80056674(reg, idx + 0xD))->p38 = lbl_80233500;

    fn_8001F2FC(fn_80056674(reg, idx + 0xE), 1);
    fn_80045A94(fn_80056674(reg, idx + 0xF), 0x20000);

    fn_80056738(reg, lbl_801FBCA8 + 0x198, lbl_801FBCA8 + 0x1D8,
                lbl_801FBCA8 + 0x218, idx);
}

extern "C" void fn_80066650() {
    lbl_802339D8.value = 0;
    lbl_802339DC.value = 1;
}
