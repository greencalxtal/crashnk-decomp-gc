// Engine unit .text 0x800F2E54..0x800F2ECC (fn_800F2E54): meta field initialiser.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_meta_class.h"

extern "C" {
extern igMetaObject* lbl_8023E710;
extern char lbl_802145D8[];
}

extern "C" void fn_800F2E54(void) {
    igMetaObject* meta = lbl_8023E710;
    char* const data = lbl_802145D8;
    igS32 first = fn_80056B18(meta);
    fn_800566BC(meta, data + 0x1C, 4);
    fn_80056738(meta, data + 0x64, data + 0x74, data + 0x84, first);
}
