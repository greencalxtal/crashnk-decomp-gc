// Engine unit .text 0x800966F8..0x80096828: a seven-field meta registration
// with three callback installs (1 function, equivalent in
// docs/EQUIVALENT.md).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
extern void* lbl_80239648;
extern char lbl_80202D18[];
int fn_80056B18(void*);
void fn_800566BC(void*, void*, int);
void* fn_80056674(void*, int);
void fn_80056738(void*, void*, void*, void*, int);
void fn_80031D30(void*, void*);
void fn_80071A18(void*, int);
void fn_800C831C();
void fn_800C8378();
}

// Registered meta field: callback at +34.
struct MetaField {
    igU8 _00[0x34];
    void* f34; // 0x34
};

extern "C" void fn_800966F8() {
    void* meta = lbl_80239648;
    char* table = lbl_80202D18;
    int index = fn_80056B18(meta);
    fn_800566BC(meta, table + 0x18, 7);
    MetaField* f1 = (MetaField*)fn_80056674(meta, index + 1);
    fn_80031D30(f1, table + 0xE4);
    f1->f34 = (void*)fn_800C831C;
    MetaField* f2 = (MetaField*)fn_80056674(meta, index + 2);
    fn_80071A18(f2, -1);
    MetaField* f3 = (MetaField*)fn_80056674(meta, index + 3);
    fn_80071A18(f3, -1);
    MetaField* f4 = (MetaField*)fn_80056674(meta, index + 4);
    fn_80031D30(f4, table + 0xE8);
    f4->f34 = (void*)fn_800C8378;
    MetaField* f5 = (MetaField*)fn_80056674(meta, index + 5);
    fn_80031D30(f5, table + 0xEC);
    f5->f34 = (void*)fn_800C8378;
    MetaField* f6 = (MetaField*)fn_80056674(meta, index + 6);
    fn_80031D30(f6, table + 0xF0);
    f6->f34 = (void*)fn_800C8378;
    fn_80056738(meta, table + 0x90, table + 0xAC, table + 0xC8, index);
}
