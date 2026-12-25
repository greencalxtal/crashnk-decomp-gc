// REL unit .text 0xDFDD8..0xDFEE8 (weapons: spawn a pooled object).
//
// When the virtual +0x30 check passes and the second object's +0x7C is empty
// (or its +0x15 byte is clear), resets the object through +0x34, allocates 0x10
// bytes through vtable +0x1C, fills the result's vtable chain and +0xC, hands
// it to fn_1_1698D0, bumps the global counter at +0x1AC and resets +0x10.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0dfdd8.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long u32;

struct Vtbl {
    unsigned char pad0[0x1C];
    void* (*fn1C)(void*, int);  // 0x1C
    unsigned char pad20[0x30 - 0x20];
    u8 (*fn30)(void*, void*);   // 0x30
    void (*fn34)(void*, int);   // 0x34
};

struct Base {
    Vtbl* vt;         // 0x00
};

struct Inner {
    Base* unk0;       // 0x00
    void* unk4;       // 0x04
    u16 unk8;         // 0x08
    unsigned char padA[0xC - 0xA];
    u32 unkC;         // 0x0C
};

struct Sub {
    unsigned char pad0[0x15];
    u8 unk15;         // 0x15
    unsigned char pad16[0x7C - 0x16];
    Sub* unk7C;       // 0x7C
};

struct Obj {
    Base* unk0;       // 0x00
    Vtbl* vt;         // 0x04
    unsigned char pad8[0xD0 - 8];
    u32 unkD0;        // 0xD0
};

struct Global {
    unsigned char pad0[0x1AC];
    u32 unk1AC;       // 0x1AC
};

extern "C" {
extern char lbl_1_bss_48F78;
extern char lbl_1_bss_1ED2C;
extern char lbl_1_data_1D70;
extern char lbl_1_data_1D54;
extern char lbl_1_data_37AC;
void fn_1_1698D0(void* pool, void* p);
void fn_1_27E48(void* p, int n);

void fn_1_DFDD8(Obj* self, Sub* o) {
    Inner* r;
    u32 d;
    Base* m;
    Global* g;

    if (self->vt->fn30(self, o) == 0)
        return;
    self->vt->fn34(self, 0);
    if (o->unk7C != 0 && o->unk7C->unk15 != 0)
        return;
    m = self->unk0;
    d = self->unkD0;
    r = (Inner*)m->vt->fn1C(m, 0x10);
    if (r) {
        r->unk0 = m;
        r->unk4 = &lbl_1_data_1D70;
        r->unk8 = 0x10;
        r->unk4 = &lbl_1_data_1D54;
        r->unk4 = &lbl_1_data_37AC;
        r->unkC = d;
    }
    fn_1_1698D0(*(void**)&lbl_1_bss_48F78, r);
    g = *(Global**)&lbl_1_bss_1ED2C;
    g->unk1AC++;
    fn_1_27E48((char*)self + 0x10, 0xC);
}
}
