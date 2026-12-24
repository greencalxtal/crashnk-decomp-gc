// ig unit .text 0x801308DC-0x80130954: registers the fields of the meta object lbl_80242140
// from the table lbl_8021D208 (count from fn_80056B18).
#include "ig/ig_twins.h"

extern "C" {
extern igMetaObject* lbl_80242140;
extern char lbl_8021D208[];
igS32 fn_80056B18(igMetaObject* meta);
void fn_800566BC(void* meta, const char* name, int n);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, igS32 idx);
}

extern "C" void fn_801308DC() {
    igMetaObject* meta = lbl_80242140;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, lbl_8021D208 + 0x14, 2);
    fn_80056738(meta, lbl_8021D208 + 0x28, lbl_8021D208 + 0x30, lbl_8021D208 + 0x38, n);
}
