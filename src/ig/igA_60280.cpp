// Engine unit .text 0x80060280..0x80060364: field initialiser of a class
// (1 function): one creator, one lazily built global field and a +0x3C hook.
#include "ig/ig_meta_class.h"

extern "C" {
extern igMetaObject* lbl_80233918;
extern char lbl_801FB1C0[];
extern void* lbl_80233C98;
igMetaField* fn_800575B0(void* arg);
void fn_80060364();
}

extern "C" void fn_80060280() {
    igMetaObject* meta = lbl_80233918;
    char* base = lbl_801FB1C0;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x10, 1);
    igMetaField* field = fn_80056674(meta, n);
    if (!lbl_80233C98)
        lbl_80233C98 = fn_800575B0(lbl_802329D0->_34);
    fn_80056738(meta, base + 0x24, base + 0x28, base + 0x2C, n);
    *(void**)((char*)field + 0x38) = lbl_80233C98;
    *(igU8*)((char*)field + 0x34) = 1;
    *(void**)((char*)meta + 0x3C) = (void*)fn_80060364;
}
