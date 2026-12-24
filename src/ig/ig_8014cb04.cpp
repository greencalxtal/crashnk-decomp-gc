// ig unit .text 0x8014CB04..0x8014CC5C (fn_8014CB04): meta field initialiser that caches
// one shared field object for three fields.

#include "ig/ig_meta_class.h"

extern "C" {
extern igMetaObject* lbl_802427D0;
extern char lbl_80220690[];
extern void* lbl_80242738;
void* fn_800575B0(void* p);
}

extern "C" void fn_8014CB04(void) {
    igMetaObject* meta = lbl_802427D0;
    char* const data = lbl_80220690;
    igS32 first = fn_80056B18(meta);
    fn_800566BC(meta, data + 0x24, 3);

    char* field = (char*)fn_80056674(meta, first);
    if (lbl_80242738 == 0)
        lbl_80242738 = fn_800575B0(lbl_802329D0->_34);
    *(void**)(field + 0x38) = lbl_80242738;

    field = (char*)fn_80056674(meta, first + 1);
    if (lbl_80242738 == 0)
        lbl_80242738 = fn_800575B0(lbl_802329D0->_34);
    *(void**)(field + 0x38) = lbl_80242738;

    field = (char*)fn_80056674(meta, first + 2);
    if (lbl_80242738 == 0)
        lbl_80242738 = fn_800575B0(lbl_802329D0->_34);
    *(void**)(field + 0x38) = lbl_80242738;

    fn_80056738(meta, data + 0x74, data + 0x80, data + 0x8C, first);
}
