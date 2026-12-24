// ig unit .text 0x8002030C-0x80020420
// Retail names unknown; functions keep their fn_ symbols.

#include "ig/ig_meta_class.h"

extern "C" {
extern igMetaObject* lbl_80232A08;
extern char lbl_801F10C8[];
extern void* lbl_80232B20;
extern void* lbl_80232AF8;
void* fn_800575B0(void* p);
}

extern "C" void fn_8002030C() {
    igMetaObject* meta = lbl_80232A08;
    char* const data = lbl_801F10C8;
    igS32 first = fn_80056B18(meta);
    fn_800566BC(meta, data + 0x20, 4);
    char* field = (char*)fn_80056674(meta, first + 2);
    if (lbl_80232B20 == 0)
        lbl_80232B20 = fn_800575B0(lbl_802329D0->_34);
    *(void**)(field + 0x38) = lbl_80232B20;
    field[0x34] = 1;
    field = (char*)fn_80056674(meta, first + 3);
    if (lbl_80232AF8 == 0)
        lbl_80232AF8 = fn_800575B0(lbl_802329D0->_34);
    *(void**)(field + 0x38) = lbl_80232AF8;
    fn_80056738(meta, data + 0x64, data + 0x74, data + 0x84, first);
}
