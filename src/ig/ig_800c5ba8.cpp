// Engine unit .text 0x800C5BA8..0x800C5C3C (fn_800C5BA8, 1 function).
// Registers the field list of the class whose meta object is at lbl_8023A9C0:
// two creators, one field slot at +0x38 copied from lbl_802335F8, then the
// named field description. Equivalent, not byte-matched.
// Flags: cflags_engine in configure.py (GC/2.7).
#include "ig/ig_twins.h"

extern "C" igS32 fn_80056B18(void* meta);
extern "C" void fn_800566BC(void* meta, void* creators, igS32 count);
extern "C" void* fn_80056674(void* meta, igS32 index);
extern "C" void fn_80056738(void* meta, void* a, void* b, void* c, igS32 idx);
extern "C" void* lbl_8023A9C0;
extern "C" char lbl_8020CD60[];
extern "C" igU32 lbl_802335F8;

extern "C" void fn_800C5BA8() {
    void* meta = lbl_8023A9C0;
    igU8* base = (igU8*)lbl_8020CD60;
    igS32 idx = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x14, 2);
    void* field = fn_80056674(meta, idx + 1);
    *(igU32*)((igU8*)field + 0x38) = lbl_802335F8;
    fn_80056738(meta, base + 0x40, base + 0x48, base + 0x50, idx);
}
