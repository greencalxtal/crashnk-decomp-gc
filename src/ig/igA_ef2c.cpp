// Engine unit .text 0x8005EF2C..0x8005EFBC: field initialiser of a class
// (1 function): registers two creators, then installs fn_8005EFCC as the
// +0x34 hook of the extra field.
#include "ig/ig_meta_class.h"

extern "C" {
extern igMetaObject* lbl_802338D0;
extern char lbl_801FAD30[];
void fn_8005EFCC();
}

extern "C" void fn_8005EF2C() {
    igMetaObject* meta = lbl_802338D0;
    char* base = lbl_801FAD30;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x14, 2);
    igMetaField* field = fn_80056674(meta, n + 1);
    *(void**)((char*)field + 0x34) = (void*)fn_8005EFCC;
    fn_80056738(meta, base + 0x38, base + 0x40, base + 0x48, n);
}
