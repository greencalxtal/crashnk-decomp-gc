// ig unit .text 0x8013E848-0x8013E8C0 (retail fn_8013E848, 1 function).
// Field initialiser of a class: reads the class meta object from its static
// slot, calls fn_80056B18 with the meta object only (the retail r4 is stale, see
// include/rel/vv_flare.h), then registers the field table at lbl_8021E398.
// shortcut: not byte-matched (retail keeps the table base in r31 and the
// count in r29, frame 0x20); equivalent C, see docs/EQUIVALENT.md.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

extern "C" igMetaObject* lbl_80242550;
extern "C" char lbl_8021E398[];
extern "C" igS32 fn_80056B18(igMetaObject* meta);
extern "C" void fn_800566BC(igMetaObject* meta, void* creators, igS32 count);
extern "C" void fn_80056738(igMetaObject* meta, void* names, void* slots, void* offsets, igS32 first);

extern "C" void fn_8013E848() {
    igMetaObject* meta = lbl_80242550;
    igS32 idx = fn_80056B18(meta);
    fn_800566BC(meta, lbl_8021E398 + 0x10, 1);
    fn_80056738(meta, lbl_8021E398 + 0x18, lbl_8021E398 + 0x1C, lbl_8021E398 + 0x20, idx);
}
