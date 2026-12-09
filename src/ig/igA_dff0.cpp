// Engine unit .text 0x8005DFF0..0x8005E0A8: field initialiser of a class
// (1 function): two creators, one extra field configured from a global and
// one nested field initialised.
#include "ig/ig_meta_class.h"

extern "C" {
extern igMetaObject* lbl_80233850;
extern char lbl_801FAC40[];
extern void* lbl_80233650;
void fn_8001F2FC(igMetaField* field, igS32 value);
}

extern "C" void fn_8005DFF0() {
    igMetaObject* meta = lbl_80233850;
    char* base = lbl_801FAC40;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x20, 2);
    igMetaField* field = fn_80056674(meta, n);
    *(void**)((char*)field + 0x38) = lbl_80233650;
    *(igU8*)((char*)field + 0x3C) = 0;
    *(igU8*)((char*)field + 0x28) = 1;
    *(igU8*)((char*)field + 0x27) = 1;
    fn_8001F2FC(fn_80056674(meta, n + 1), 1);
    fn_80056738(meta, base + 0x40, base + 0x48, base + 0x50, n);
}
