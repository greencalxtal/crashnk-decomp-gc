// ig unit .text 0x80121C58-0x80121E4C
// fn_80121C58: meta field initialiser for seven fields.

#include "ig/ig_meta_class.h"

extern "C" {
extern igMetaObject* lbl_802413B0;
extern char lbl_8021A538[];
extern void* lbl_80240A60;
extern void* lbl_802392E8;
extern void* lbl_802408D0;
extern void* lbl_80240A78;
void* fn_800575B0(void* p);
void fn_800ADC60(void* field, const igF32* v);
}

extern "C" void fn_80121C58(void) {
    igMetaObject* meta = lbl_802413B0;
    char* const data = lbl_8021A538;
    igS32 first = fn_80056B18(meta);
    fn_800566BC(meta, data + 0x20, 7);

    char* field = (char*)fn_80056674(meta, first);
    if (lbl_80240A60 == 0)
        lbl_80240A60 = fn_800575B0(lbl_802329D0->_34);
    *(void**)(field + 0x38) = lbl_80240A60;

    field = (char*)fn_80056674(meta, first + 1);
    if (lbl_802392E8 == 0)
        lbl_802392E8 = fn_800575B0(lbl_802329D0->_34);
    *(void**)(field + 0x38) = lbl_802392E8;
    *(igU8*)(field + 0x34) = 1;

    field = (char*)fn_80056674(meta, first + 2);
    if (lbl_802408D0 == 0)
        lbl_802408D0 = fn_800575B0(lbl_802329D0->_34);
    *(void**)(field + 0x38) = lbl_802408D0;
    *(igU8*)(field + 0x34) = 1;

    field = (char*)fn_80056674(meta, first + 5);
    igF32 value[3];
    value[0] = 0.0f;
    value[1] = 1.0f;
    value[2] = 0.0f;
    fn_800ADC60(field, value);

    field = (char*)fn_80056674(meta, first + 6);
    if (lbl_80240A78 == 0)
        lbl_80240A78 = fn_800575B0(lbl_802329D0->_34);
    *(void**)(field + 0x38) = lbl_80240A78;
    *(igU8*)(field + 0x34) = 1;

    fn_80056738(meta, data + 0x9C, data + 0xB8, data + 0xD4, first);
}
