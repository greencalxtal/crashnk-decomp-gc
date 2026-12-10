// Engine unit .text 0x80098538..0x80098614: registration of two meta fields
// on a class: a lazily created shared value at 0x38 and a callback at 0x30,
// then a three-table field group (1 function, equivalent in
// docs/EQUIVALENT.md).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
extern void* lbl_802396C8;
extern void* lbl_80239688;
extern char lbl_80203508[];
int fn_80056B18(void*);
void fn_800566BC(void*, void*, int);
void* fn_80056674(void*, int);
void fn_80056738(void*, void*, void*, void*, int);
void* fn_800575B0(void*);
void fn_80098200();
}

// Registered meta field: the two words this unit writes.
struct MetaField {
    igU8 _00[0x30];
    void* f30; // 0x30
    igU8 _34[0x04];
    void* f38; // 0x38
};

extern "C" void fn_80098538() {
    void* meta = lbl_802396C8;
    char* table = lbl_80203508;
    int index = fn_80056B18(meta);
    fn_800566BC(meta, table + 0x1C, 2);
    MetaField* f = (MetaField*)fn_80056674(meta, index);
    if (lbl_80239688 == 0)
        lbl_80239688 = fn_800575B0(lbl_802329D0->_34);
    f->f38 = lbl_80239688;
    MetaField* g = (MetaField*)fn_80056674(meta, index + 1);
    g->f30 = (void*)fn_80098200;
    fn_80056738(meta, table + 0x38, table + 0x40, table + 0x48, index);
}
