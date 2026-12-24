// Engine unit .text 0x800F3130..0x800F31F0 (fn_800F3130): meta field initialiser; the second field takes the cached slot lbl_8023E710.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_meta_class.h"

extern "C" {
extern igMetaObject* lbl_8023E728;
extern char lbl_802146C0[];
extern void* lbl_8023E710;
void* fn_800575B0(void* p);
}

extern "C" void fn_800F3130(void) {
    igMetaObject* meta = lbl_8023E728;
    char* const data = lbl_802146C0;
    igS32 first = fn_80056B18(meta);
    fn_800566BC(meta, data + 0x24, 2);
    char* field = (char*)fn_80056674(meta, first + 1);
    if (lbl_8023E710 == 0)
        lbl_8023E710 = fn_800575B0(lbl_802329D0->_34);
    *(void**)(field + 0x38) = lbl_8023E710;
    fn_80056738(meta, data + 0x50, data + 0x58, data + 0x60, first);
}
