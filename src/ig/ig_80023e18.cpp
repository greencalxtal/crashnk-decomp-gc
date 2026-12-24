// Engine unit .text 0x80023E18..0x80023F30: field initialiser of the class
// whose meta object is lbl_80232A80 (1 function). Retail names of the helpers
// are unknown, so the function keeps its fn_ symbol. Every call's arguments
// were traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

// Out-of-line calls: the small helpers must not be inlined into each other.
#pragma auto_inline off

extern "C" {
extern igMetaObject* lbl_80232A80;
extern void* lbl_80232A70;  // cached default value, filled on first use
extern void* lbl_80232A78;  // second cached default value
extern char lbl_801F19A8[];
igS32 fn_80056B18(igMetaObject* meta);
igMetaField* fn_80056674(igMetaObject* meta, igS32 index);
void fn_800566BC(igMetaObject* meta, void* creators, igS32 count);
void fn_80056738(igMetaObject* meta, void* names, void* slots, void* offsets, igS32 first);
void* fn_800575B0(void* p);
}

extern "C" void fn_80023E18() {
    igMetaObject* meta = lbl_80232A80;
    char* const base = lbl_801F19A8;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x18, 3);

    igMetaField* field = fn_80056674(meta, n);
    if (lbl_80232A70 == 0) {
        lbl_80232A70 = fn_800575B0(lbl_802329D0->_34);
    }
    *(void**)((igU8*)field + 0x38) = lbl_80232A70;

    field = fn_80056674(meta, n + 2);
    if (lbl_80232A78 == 0) {
        lbl_80232A78 = fn_800575B0(lbl_802329D0->_34);
    }
    *(void**)((igU8*)field + 0x38) = lbl_80232A78;
    // stb in retail: only the flag byte is written, not the whole word.
    *((igU8*)field + 0x34) = 1;

    fn_80056738(meta, base + 0x4C, base + 0x58, base + 0x64, n);
}
