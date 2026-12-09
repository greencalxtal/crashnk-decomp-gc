// Engine unit .text 0x80063BB8..0x80063CEC: field initialiser of a class
// (1 function): three creators, one int field forced to -1 and two extra
// fields configured from one shared global.
#include "ig/ig_meta_class.h"

extern "C" {
extern igMetaObject* lbl_80233958;
extern char lbl_801FB848[];
extern void* lbl_80233AF0;
igMetaField* fn_800575B0(void* arg);
void fn_80045A94(igMetaField* field, igS32 value);
}

extern "C" void fn_80063BB8() {
    igMetaObject* meta = lbl_80233958;
    char* base = lbl_801FB848;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x18, 3);
    fn_80045A94(fn_80056674(meta, n), -1);
    igMetaField* field = fn_80056674(meta, n + 1);
    if (!lbl_80233AF0)
        lbl_80233AF0 = fn_800575B0(lbl_802329D0->_34);
    fn_80056738(meta, base + 0x44, base + 0x50, base + 0x5C, n);
    *(void**)((char*)field + 0x38) = lbl_80233AF0;
    *(igU8*)((char*)field + 0x34) = 1;
    field = fn_80056674(meta, n + 2);
    if (!lbl_80233AF0)
        lbl_80233AF0 = fn_800575B0(lbl_802329D0->_34);
    *(void**)((char*)field + 0x38) = lbl_80233AF0;
    *(igU8*)((char*)field + 0x34) = 1;
}
