// Engine unit .text 0x80095558..0x80095918: a fourteen-field meta
// registration, two lazy string-mode getters and a small id forwarder (4
// functions, equivalent in docs/EQUIVALENT.md).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
extern void* lbl_802395D8;
extern igU32 lbl_80239618;
extern igU32 lbl_80239620;
extern igU32 lbl_80239688;
extern igU32 lbl_8023B010;
extern char lbl_80202690[];
extern char lbl_802028C8[];
extern char lbl_80202980[];
int fn_80056B18(void*);
void fn_800566BC(void*, void*, int);
void* fn_80056674(void*, int);
void fn_80056738(void*, void*, void*, void*, int);
void fn_80031D30(void*, void*);
void fn_80045A94(void*, int);
igU32 fn_800575B0(void*);
void fn_800B3740(igS32, igS32);
void fn_800C8430();
igU32 fn_80054328(void*, void*, void*, int);
}

// Registered meta field: byte flags at +26..+2C, callback at +34, shared
// value at +38.
struct MetaField {
    igU8 _00[0x26];
    igU8 f26;  // 0x26
    igU8 f27;  // 0x27
    igU8 f28;  // 0x28
    igU8 _29[0x03];
    igU8 f2C;  // 0x2C
    igU8 _2D[0x07];
    void* f34; // 0x34
    igU32 f38; // 0x38
};

extern "C" igU32 fn_8009582C();
extern "C" igU32 fn_80095888();

extern "C" void fn_80095558() {
    void* meta = lbl_802395D8;
    char* table = lbl_80202690;
    int index = fn_80056B18(meta);
    fn_800566BC(meta, table + 0x24, 0x0E);
    MetaField* f0 = (MetaField*)fn_80056674(meta, index);
    fn_80031D30(f0, table + 0x1B4);
    f0->f26 = 0;
    f0->f34 = (void*)fn_8009582C;
    MetaField* f1 = (MetaField*)fn_80056674(meta, index + 1);
    fn_80031D30(f1, table + 0x1B8);
    f1->f26 = 0;
    f1->f34 = (void*)fn_80095888;
    MetaField* f2 = (MetaField*)fn_80056674(meta, index + 2);
    fn_80045A94(f2, -1);
    f2->f26 = 0;
    f2->f28 = 4;
    f2->f27 = 4;
    f2->f2C = 3;
    MetaField* f3 = (MetaField*)fn_80056674(meta, index + 3);
    f3->f26 = 0;
    MetaField* f4 = (MetaField*)fn_80056674(meta, index + 4);
    fn_80045A94(f4, -1);
    f4->f26 = 0;
    MetaField* f5 = (MetaField*)fn_80056674(meta, index + 5);
    if (lbl_80239688 == 0)
        lbl_80239688 = fn_800575B0(lbl_802329D0->_34);
    f5->f38 = lbl_80239688;
    f5->f26 = 0;
    MetaField* f6 = (MetaField*)fn_80056674(meta, index + 6);
    fn_80031D30(f6, table + 0x1BC);
    f6->f34 = (void*)fn_800C8430;
    MetaField* f7 = (MetaField*)fn_80056674(meta, index + 7);
    fn_80045A94(f7, -1);
    f7->f26 = 0;
    MetaField* f8 = (MetaField*)fn_80056674(meta, index + 8);
    fn_80045A94(f8, -1);
    f8->f26 = 0;
    MetaField* f9 = (MetaField*)fn_80056674(meta, index + 9);
    fn_80045A94(f9, -1);
    f9->f26 = 0;
    MetaField* fA = (MetaField*)fn_80056674(meta, index + 0x0A);
    fn_80045A94(fA, -1);
    fA->f26 = 0;
    MetaField* fB = (MetaField*)fn_80056674(meta, index + 0x0B);
    fn_80045A94(fB, -1);
    fB->f26 = 0;
    MetaField* fC = (MetaField*)fn_80056674(meta, index + 0x0C);
    fn_80045A94(fC, -1);
    fC->f26 = 0;
    MetaField* fD = (MetaField*)fn_80056674(meta, index + 0x0D);
    if (lbl_8023B010 == 0)
        lbl_8023B010 = fn_800575B0(lbl_802329D0->_34);
    fD->f38 = lbl_8023B010;
    fD->f26 = 0;
    fD->f28 = 1;
    fD->f27 = 1;
    fD->f2C = 3;
    fn_80056738(meta, table + 0x10C, table + 0x144, table + 0x17C, index);
}

extern "C" igU32 fn_8009582C() {
    if (lbl_80239618 == 0)
        lbl_80239618 = fn_80054328(lbl_802028C8 + 0x98, lbl_802028C8 + 0x80,
                                   lbl_802028C8 + 0x8C, 3);
    return lbl_80239618;
}

extern "C" igU32 fn_80095888() {
    if (lbl_80239620 == 0)
        lbl_80239620 = fn_80054328(lbl_80202980 + 0x78, lbl_80202980 + 0x68,
                                   lbl_80202980 + 0x70, 2);
    return lbl_80239620;
}

extern "C" void fn_800958E4(void* self, igS32 arg) {
    igS32 id = *(igS32*)((char*)self + 0x0C);
    if (id >= 0)
        fn_800B3740(arg, id);
}
