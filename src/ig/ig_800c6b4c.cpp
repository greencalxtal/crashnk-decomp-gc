// Engine unit .text 0x800C6B4C..0x800C6BF0 (fn_800C6B4C, 1 function).
// Registers the field list of the class whose meta object is at lbl_8023A9F0:
// two creators, a field slot at +0x38 copied from lbl_802337FC, a flag set on
// the next field, and the named field description. Equivalent, not byte-matched.
// Flags: cflags_engine in configure.py (GC/2.7).
#include "ig/ig_twins.h"

extern "C" void fn_8001F2FC(void* field, igS32 n);
extern "C" igS32 fn_80056B18(void* meta);
extern "C" void fn_800566BC(void* meta, void* creators, igS32 count);
extern "C" void* fn_80056674(void* meta, igS32 index);
extern "C" void fn_80056738(void* meta, void* a, void* b, void* c, igS32 idx);
extern "C" void* lbl_8023A9F0;
extern "C" char lbl_8020D3C0[];
extern "C" igU32 lbl_802337FC;

extern "C" void fn_800C6B4C() {
    void* meta = lbl_8023A9F0;
    igU8* base = (igU8*)lbl_8020D3C0;
    igS32 idx = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x14, 2);
    void* field = fn_80056674(meta, idx);
    *(igU32*)((igU8*)field + 0x38) = lbl_802337FC;
    void* next = fn_80056674(meta, idx + 1);
    fn_8001F2FC(next, 1);
    fn_80056738(meta, base + 0x34, base + 0x3C, base + 0x44, idx);
}
