// Engine unit .text 0x80096278..0x80096338: meta-field registration with a
// lazily initialised shared value (1 function, equivalent in
// docs/EQUIVALENT.md).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
extern void* lbl_802395D8;
extern void* lbl_80239638;
extern char lbl_80202BD0[];
int fn_80056B18(void*);
void fn_800566BC(void*, void*, int);
void* fn_80056674(void*, int);
void fn_80056738(void*, void*, void*, void*, int);
igU32 fn_800575B0(void*);
}

extern "C" void fn_80096278() {
    void* meta = lbl_80239638;
    char* table = lbl_80202BD0;
    int index = fn_80056B18(meta);
    fn_800566BC(meta, table + 0x24, 1);
    void* field = fn_80056674(meta, index);
    if (lbl_802395D8 == 0)
        lbl_802395D8 = (void*)fn_800575B0(lbl_802329D0->_34);
    *(igU32*)((char*)field + 0x38) = (igU32)lbl_802395D8;
    fn_80056738(meta, table + 0x34, table + 0x38, table + 0x3C, index);
}
