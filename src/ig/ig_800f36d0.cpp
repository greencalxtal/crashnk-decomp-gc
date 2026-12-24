// Engine unit .text 0x800F36D0..0x800F3838 (fn_800F36D0): meta field initialiser with three cached field slots.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_meta_class.h"

extern "C" {
extern igMetaObject* lbl_8023E740;
extern char lbl_80214850[];
extern void* lbl_8023E758;
extern void* lbl_8023E738;
extern void* lbl_8023E710;
void* fn_800575B0(void* p);
}

extern "C" void fn_800F36D0(void) {
    igMetaObject* meta = lbl_8023E740;
    char* const data = lbl_80214850;
    igS32 first = fn_80056B18(meta);
    fn_800566BC(meta, data + 0x30, 3);
    char* field = (char*)fn_80056674(meta, first);
    if (lbl_8023E758 == 0)
        lbl_8023E758 = fn_800575B0(lbl_802329D0->_34);
    *(void**)(field + 0x38) = lbl_8023E758;
    field[0x3C] = 0;
    field = (char*)fn_80056674(meta, first + 1);
    if (lbl_8023E738 == 0)
        lbl_8023E738 = fn_800575B0(lbl_802329D0->_34);
    *(void**)(field + 0x38) = lbl_8023E738;
    field[0x34] = 1;
    field = (char*)fn_80056674(meta, first + 2);
    if (lbl_8023E710 == 0)
        lbl_8023E710 = fn_800575B0(lbl_802329D0->_34);
    *(void**)(field + 0x38) = lbl_8023E710;
    fn_80056738(meta, data + 0x6C, data + 0x78, data + 0x84, first);
}
