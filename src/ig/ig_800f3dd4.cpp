// Engine unit .text 0x800F3DD4..0x800F3F90 (fn_800F3DD4): meta field initialiser with cached field slots.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_meta_class.h"

extern "C" {
extern igMetaObject* lbl_8023E758;
extern char lbl_80214A10[];
extern void* lbl_8023E220;
extern void* lbl_8023E708;
extern void* lbl_8023E750;
extern void* lbl_8023ECA0;
void* fn_800575B0(void* p);
}

extern "C" void fn_800F3DD4(void) {
    igMetaObject* meta = lbl_8023E758;
    char* const data = lbl_80214A10;
    igS32 first = fn_80056B18(meta);
    fn_800566BC(meta, data + 0x20, 8);
    char* field = (char*)fn_80056674(meta, first + 1);
    if (lbl_8023E220 == 0)
        lbl_8023E220 = fn_800575B0(lbl_802329D0->_34);
    *(void**)(field + 0x38) = lbl_8023E220;
    field[0x34] = 1;
    field = (char*)fn_80056674(meta, first + 2);
    if (lbl_8023E708 == 0)
        lbl_8023E708 = fn_800575B0(lbl_802329D0->_34);
    *(void**)(field + 0x38) = lbl_8023E708;
    field[0x34] = 1;
    field = (char*)fn_80056674(meta, first + 3);
    if (lbl_8023E750 == 0)
        lbl_8023E750 = fn_800575B0(lbl_802329D0->_34);
    *(void**)(field + 0x38) = lbl_8023E750;
    field[0x34] = 1;
    field = (char*)fn_80056674(meta, first + 7);
    if (lbl_8023ECA0 == 0)
        lbl_8023ECA0 = fn_800575B0(lbl_802329D0->_34);
    *(void**)(field + 0x38) = lbl_8023ECA0;
    fn_80056738(meta, data + 0xC0, data + 0xE0, data + 0x100, first);
}
