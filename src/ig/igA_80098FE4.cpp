// Engine unit .text 0x80098FE4..0x80099130: registration of two meta fields
// (a lazily created shared value at 0x38 plus a constant 6 at 0x40, and a
// field setup at 0x6C with callback at 0x34) and a three-table group; the
// second function is the singleton getter of the shared value
// (2 functions, equivalent in docs/EQUIVALENT.md).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
extern void* lbl_802396E8;
extern void* lbl_8023AB10;
extern void* lbl_802396F8;
extern char lbl_802037C8[];
extern char lbl_802038B0[];
int fn_80056B18(void*);
void fn_800566BC(void*, void*, int);
void* fn_80056674(void*, int);
void fn_80056738(void*, void*, void*, void*, int);
void fn_80031D30(void*, void*);
void* fn_800575B0(void*);
void* fn_800990D4();
void* fn_80054328(void*, void*, void*, int);
}

// Registered meta field: the three words this unit writes.
struct MetaField {
    igU8 _00[0x34];
    void* f34; // 0x34
    void* f38; // 0x38
    igU8 _3C[0x04];
    igU32 f40; // 0x40
};

extern "C" void fn_80098FE4() {
    void* meta = lbl_802396E8;
    char* table = lbl_802037C8;
    int index = fn_80056B18(meta);
    fn_800566BC(meta, table + 0x1C, 3);
    MetaField* f = (MetaField*)fn_80056674(meta, index);
    if (lbl_8023AB10 == 0)
        lbl_8023AB10 = fn_800575B0(lbl_802329D0->_34);
    f->f38 = lbl_8023AB10;
    f->f40 = 6;
    MetaField* g = (MetaField*)fn_80056674(meta, index + 1);
    fn_80031D30(g, table + 0x6C);
    g->f34 = (void*)fn_800990D4;
    fn_80056738(meta, table + 0x48, table + 0x54, table + 0x60, index);
}

extern "C" void* fn_800990D4() {
    if (lbl_802396F8 == 0)
        lbl_802396F8 = fn_80054328(lbl_802038B0 + 0x38, lbl_802038B0 + 0x20, lbl_802038B0 + 0x2C, 3);
    return lbl_802396F8;
}
