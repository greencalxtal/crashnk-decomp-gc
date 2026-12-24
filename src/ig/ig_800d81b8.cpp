// ig unit .text 0x800D81B8..0x800D8314 (fn_800D81B8): meta field initialiser that caches
// one shared field object for the first three fields and binds the four field tables.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_meta_class.h"

extern "C" {
extern igMetaObject* lbl_8023ACE0;
extern char lbl_80211000[];
extern void* lbl_80232F98;
extern void* lbl_80233D1C;
void* fn_800575B0(void* p);
void fn_80071258(void);
}

extern "C" void fn_800D81B8(void) {
    igMetaObject* meta = lbl_8023ACE0;
    char* const data = lbl_80211000;
    igS32 first = fn_80056B18(meta);
    fn_800566BC(meta, data + 0x14, 10);

    char* field = (char*)fn_80056674(meta, first);
    if (lbl_80232F98 == 0)
        lbl_80232F98 = fn_800575B0(*(void**)((char*)lbl_802329D0 + 0x34));
    *(void**)(field + 0x38) = lbl_80232F98;

    field = (char*)fn_80056674(meta, first + 1);
    if (lbl_80233D1C == 0)
        fn_80071258();
    *(void**)(field + 0x3C) = lbl_80233D1C;

    field = (char*)fn_80056674(meta, first + 2);
    if (lbl_80233D1C == 0)
        fn_80071258();
    *(void**)(field + 0x3C) = lbl_80233D1C;

    field = (char*)fn_80056674(meta, first + 3);
    if (lbl_80233D1C == 0)
        fn_80071258();
    *(void**)(field + 0x3C) = lbl_80233D1C;

    fn_80056738(meta, data + 0xA0, data + 0xC8, data + 0xF0, first);
}
