// Engine unit .text 0x80097DAC..0x800980A8: a fifteen-field meta
// registration with four callbacks and three shared values (1 function,
// equivalent in docs/EQUIVALENT.md).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
extern void* lbl_80239688;
extern void* lbl_8023AB10;
extern void* lbl_80239770;
extern void* lbl_80239680;
extern void* lbl_8023B010;
extern char lbl_80203258[];
int fn_80056B18(void*);
void fn_800566BC(void*, void*, int);
void* fn_80056674(void*, int);
void fn_80056738(void*, void*, void*, void*, int);
void fn_80031D30(void*, void*);
void fn_80045A94(void*, int);
void* fn_800575B0(void*);
void fn_800C7E70();
void fn_800C7ECC();
void fn_800C7F28();
void fn_800C7F84();
}

// Registered meta field.
struct MetaField {
    igU8 _00[0x26];
    igU8 f26; // 0x26
    igU8 f27; // 0x27
    igU8 f28; // 0x28
    igU8 _29[0x03];
    igU8 f2C; // 0x2C
    igU8 _2D[0x07];
    igU8 f34; // 0x34 (a callback pointer or a byte flag)
    igU8 _35[0x03];
    igU32 f38; // 0x38
};

extern "C" void fn_80097DAC() {
    void* meta = lbl_80239688;
    char* table = lbl_80203258;
    int index = fn_80056B18(meta);
    fn_800566BC(meta, table + 0x24, 0x0F);

    MetaField* f1 = (MetaField*)fn_80056674(meta, index + 1);
    fn_80031D30(f1, table + 0x1A4);
    *(void**)((char*)f1 + 0x34) = (void*)fn_800C7E70;
    MetaField* f2 = (MetaField*)fn_80056674(meta, index + 2);
    fn_80031D30(f2, table + 0x1A8);
    *(void**)((char*)f2 + 0x34) = (void*)fn_800C7E70;
    MetaField* f3 = (MetaField*)fn_80056674(meta, index + 3);
    fn_80031D30(f3, table + 0x1AC);
    *(void**)((char*)f3 + 0x34) = (void*)fn_800C7ECC;
    MetaField* f4 = (MetaField*)fn_80056674(meta, index + 4);
    fn_80031D30(f4, table + 0x1B0);
    *(void**)((char*)f4 + 0x34) = (void*)fn_800C7ECC;
    MetaField* f5 = (MetaField*)fn_80056674(meta, index + 5);
    fn_80045A94(f5, -1);
    f5->f26 = 0;
    f5->f28 = 4;
    f5->f27 = 4;
    f5->f2C = 3;
    MetaField* f6 = (MetaField*)fn_80056674(meta, index + 6);
    fn_80031D30(f6, table + 0x1B4);
    *(void**)((char*)f6 + 0x34) = (void*)fn_800C7F84;
    MetaField* f7 = (MetaField*)fn_80056674(meta, index + 7);
    fn_80031D30(f7, table + 0x1B8);
    *(void**)((char*)f7 + 0x34) = (void*)fn_800C7F28;
    MetaField* f8 = (MetaField*)fn_80056674(meta, index + 8);
    if (lbl_8023AB10 == 0)
        lbl_8023AB10 = fn_800575B0(lbl_802329D0->_34);
    f8->f38 = (igU32)lbl_8023AB10;
    MetaField* fA = (MetaField*)fn_80056674(meta, index + 0x0A);
    if (lbl_80239770 == 0)
        lbl_80239770 = fn_800575B0(lbl_802329D0->_34);
    fA->f38 = (igU32)lbl_80239770;
    MetaField* fB = (MetaField*)fn_80056674(meta, index + 0x0B);
    fn_80045A94(fB, 1);
    MetaField* fC = (MetaField*)fn_80056674(meta, index + 0x0C);
    if (lbl_80239680 == 0)
        lbl_80239680 = fn_800575B0(lbl_802329D0->_34);
    fC->f38 = (igU32)lbl_80239680;
    fC->f34 = 1;
    MetaField* fD = (MetaField*)fn_80056674(meta, index + 0x0D);
    if (lbl_8023B010 == 0)
        lbl_8023B010 = fn_800575B0(lbl_802329D0->_34);
    fD->f38 = (igU32)lbl_8023B010;
    fD->f26 = 0;
    fD->f28 = 1;
    fD->f27 = 1;
    fD->f2C = 3;
    MetaField* fE = (MetaField*)fn_80056674(meta, index + 0x0E);
    fE->f26 = 0;
    fn_80056738(meta, table + 0xF0, table + 0x12C, table + 0x168, index);
}
