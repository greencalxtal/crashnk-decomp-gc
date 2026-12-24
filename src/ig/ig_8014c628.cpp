// ig unit .text 0x8014C628..0x8014C7FC (fn_8014C628): meta field initialiser with four
// cached field slots and one float-parameter field.

#include "ig/ig_meta_class.h"

extern "C" {
extern igMetaObject* lbl_802427B0;
extern char lbl_80220590[];
extern void* lbl_80242808;
extern void* lbl_802408F8;
extern void* lbl_80239A98;
extern void* lbl_802408C0;
extern const float lbl_801E7FF0;
void* fn_800575B0(void* p);
void fn_8003A1D4(void* field, float value);
}

extern "C" void fn_8014C628(void) {
    igMetaObject* meta = lbl_802427B0;
    char* const data = lbl_80220590;
    igS32 first = fn_80056B18(meta);
    fn_800566BC(meta, data + 0x28, 7);

    char* field = (char*)fn_80056674(meta, first);
    if (lbl_80242808 == 0)
        lbl_80242808 = fn_800575B0(lbl_802329D0->_34);
    *(void**)(field + 0x38) = lbl_80242808;
    field[0x3C] = 0;

    field = (char*)fn_80056674(meta, first + 1);
    if (lbl_802408F8 == 0)
        lbl_802408F8 = fn_800575B0(lbl_802329D0->_34);
    *(void**)(field + 0x38) = lbl_802408F8;
    field[0x34] = 1;

    field = (char*)fn_80056674(meta, first + 2);
    if (lbl_80239A98 == 0)
        lbl_80239A98 = fn_800575B0(lbl_802329D0->_34);
    *(void**)(field + 0x38) = lbl_80239A98;
    field[0x34] = 1;

    fn_8003A1D4(fn_80056674(meta, first + 3), lbl_801E7FF0);

    field = (char*)fn_80056674(meta, first + 5);
    if (lbl_802408C0 == 0)
        lbl_802408C0 = fn_800575B0(lbl_802329D0->_34);
    *(void**)(field + 0x38) = lbl_802408C0;

    fn_80056738(meta, data + 0xAC, data + 0xC8, data + 0xE4, first);
}
