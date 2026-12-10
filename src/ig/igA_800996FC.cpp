// Engine unit .text 0x800996FC..0x80099830: registration of seven meta fields
// on a class (a field setup at 0xCC with callback at 0x34, a callback at 0x30,
// three more callbacks at 0x34, a two-argument call at 0x2, and a field setup
// at 0xD0 with callback at 0x34) plus a three-table group
// (1 function, equivalent in docs/EQUIVALENT.md).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
extern void* lbl_80239708;
extern char lbl_80203990[];
int fn_80056B18(void*);
void fn_800566BC(void*, void*, int);
void* fn_80056674(void*, int);
void fn_80056738(void*, void*, void*, void*, int);
void fn_80031D30(void*, void*);
void fn_8001CBF4();
void fn_80099130();
void fn_800CDF7C();
void fn_800CDF20();
void fn_800710F8(void*, int);
void fn_800CDEC4();
}

// Registered meta field: the two callback words this unit writes.
struct MetaField {
    igU8 _00[0x30];
    void* f30; // 0x30
    igU8 _34[0x04];
    void* f34; // 0x34
};

extern "C" void fn_800996FC() {
    void* meta = lbl_80239708;
    char* table = lbl_80203990;
    int index = fn_80056B18(meta);
    fn_800566BC(meta, table + 0x18, 7);
    MetaField* f = (MetaField*)fn_80056674(meta, index);
    fn_80031D30(f, table + 0xCC);
    f->f34 = (void*)fn_8001CBF4;
    MetaField* g = (MetaField*)fn_80056674(meta, index + 1);
    g->f30 = (void*)fn_80099130;
    MetaField* h = (MetaField*)fn_80056674(meta, index + 2);
    h->f34 = (void*)fn_800CDF7C;
    MetaField* i = (MetaField*)fn_80056674(meta, index + 3);
    i->f34 = (void*)fn_800CDF7C;
    MetaField* j = (MetaField*)fn_80056674(meta, index + 4);
    j->f34 = (void*)fn_800CDF20;
    MetaField* k = (MetaField*)fn_80056674(meta, index + 5);
    fn_800710F8(k, 2);
    MetaField* l = (MetaField*)fn_80056674(meta, index + 6);
    fn_80031D30(l, table + 0xD0);
    l->f34 = (void*)fn_800CDEC4;
    fn_80056738(meta, table + 0x78, table + 0x94, table + 0xB0, index);
}
