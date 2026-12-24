// Engine unit .text 0x800F2944..0x800F2A04 (fn_800F2944): meta field
// initialiser. Field first takes the cached slot lbl_802422C0 at +0x38 and the
// class tables go through fn_80056738.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_meta_class.h"

extern "C" {
extern igMetaObject* lbl_8023E6F8;
extern char lbl_802143E8[];
extern void* lbl_802422C0;
void* fn_800575B0(void* p);
}

extern "C" void fn_800F2944(void) {
    igMetaObject* meta = lbl_8023E6F8;
    char* data = lbl_802143E8;
    igS32 first = fn_80056B18(meta);
    fn_800566BC(meta, data + 0x1C, 3);
    char* field = (char*)fn_80056674(meta, first);
    if (lbl_802422C0 == 0)
        lbl_802422C0 = fn_800575B0(lbl_802329D0->_34);
    *(void**)(field + 0x38) = lbl_802422C0;
    fn_80056738(meta, data + 0x5C, data + 0x68, data + 0x74, first);
}
