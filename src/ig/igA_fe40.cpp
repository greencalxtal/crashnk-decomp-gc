// Engine unit .text 0x8005FE40..0x8005FF30: field initialiser of a class
// (1 function): four creators, one field configured from a lazily built
// global and two flags cleared.
#include "ig/ig_meta_class.h"

extern "C" {
extern igMetaObject* lbl_80233908;
extern char lbl_801FB0F0[];
extern void* lbl_80232F98;
igMetaField* fn_800575B0(void* arg);
}

extern "C" void fn_8005FE40() {
    igMetaObject* meta = lbl_80233908;
    *(igU8*)((char*)meta + 0x19) = 0;
    meta = lbl_80233908;
    char* base = lbl_801FB0F0;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x18, 2);
    igMetaField* field = fn_80056674(meta, n);
    *(igU8*)((char*)field + 0x26) = 0;
    field = fn_80056674(meta, n + 1);
    if (!lbl_80232F98)
        lbl_80232F98 = fn_800575B0(lbl_802329D0->_34);
    fn_80056738(meta, base + 0x34, base + 0x3C, base + 0x44, n);
    *(void**)((char*)field + 0x38) = lbl_80232F98;
    *(igU8*)((char*)field + 0x34) = 0;
    *(igU8*)((char*)field + 0x26) = 0;
}
