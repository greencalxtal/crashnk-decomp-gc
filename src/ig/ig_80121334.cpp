// ig unit .text 0x80121334-0x80121440
// fn_80121334: meta field initialiser for two fields.

#include "ig/ig_meta_class.h"

extern "C" {
extern igMetaObject* lbl_80241390;
extern char lbl_8021A370[];
extern void* lbl_80241388;
extern void* lbl_802413A8;
void* fn_800575B0(void* p);
}

extern "C" void fn_80121334(void) {
    igMetaObject* meta = lbl_80241390;
    char* const data = lbl_8021A370;
    igS32 first = fn_80056B18(meta);
    fn_800566BC(meta, data + 0x18, 2);

    char* field = (char*)fn_80056674(meta, first);
    if (lbl_80241388 == 0)
        lbl_80241388 = fn_800575B0(lbl_802329D0->_34);
    *(void**)(field + 0x38) = lbl_80241388;

    field = (char*)fn_80056674(meta, first + 1);
    if (lbl_802413A8 == 0)
        lbl_802413A8 = fn_800575B0(lbl_802329D0->_34);
    *(void**)(field + 0x38) = lbl_802413A8;

    fn_80056738(meta, data + 0x30, data + 0x38, data + 0x40, first);
}
