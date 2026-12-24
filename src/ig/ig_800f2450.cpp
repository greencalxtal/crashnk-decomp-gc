// Engine unit .text 0x800F2450..0x800F250C (fn_800F2450): meta field
// initialiser for one field (first): the cached value lbl_80239B54 (created
// by fn_800ADDB8 when empty) goes to +0x3C, three enable bytes at +0x35,
// +0x40 and +0x41, and the class tables go through fn_80056738.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_meta_class.h"

extern "C" {
extern igMetaObject* lbl_8023E6E8;
extern char lbl_80214390[];
extern void* lbl_80239B54;
void fn_800ADDB8(void);
}

extern "C" void fn_800F2450(void) {
    igMetaObject* meta = lbl_8023E6E8;
    char* data = lbl_80214390;
    igS32 first = fn_80056B18(meta);
    fn_800566BC(meta, data + 0x18, 1);
    char* field = (char*)fn_80056674(meta, first);
    if (lbl_80239B54 == 0)
        fn_800ADDB8();
    *(void**)(field + 0x3C) = lbl_80239B54;
    *(igU8*)(field + 0x35) = 1;
    *(igU8*)(field + 0x40) = 1;
    *(igU8*)(field + 0x41) = 1;
    fn_80056738(meta, data + 0x34, data + 0x38, data + 0x3C, first);
}
