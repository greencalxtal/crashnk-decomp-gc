// REL unit .text 0xDF67C..0xDF798 (weapons: per-slot dispatch and event).
//
// fn_1_DF67C, when the virtual +0x30 check passes, walks the +0xD4 slot array
// up to +0xD0 entries and hands each live one to fn_1_A3778 with a
// {1, source+0x78, self} block, then calls vtable +0x34 with +0xE4.
// fn_1_DF730 clears the 0xB8/0xB9 pair for kind 0xE and forwards +0x40 to
// vtable +0x40 for kinds 0xE, 3 and 4.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0df67c.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned long u32;

struct Vtbl {
    unsigned char pad0[0x30];
    u8 (*fn30)(void*, void*);   // 0x30
    void (*fn34)(void*, u32);   // 0x34
    unsigned char pad38[0x40 - 0x38];
    void (*fn40)(void*, void*); // 0x40
};

struct Obj {
    unsigned char pad0[4];
    Vtbl* vt;         // 0x04
    unsigned char pad8[0xD0 - 8];
    u32 unkD0;        // 0xD0
    void* unkD4;      // 0xD4 (slot array)
    unsigned char padD8[0xE4 - 0xD8];
    u32 unkE4;        // 0xE4
};

struct Sub {
    unsigned char pad0[0x3C];
    int unk3C;        // 0x3C
    void* unk40;      // 0x40
    unsigned char pad44[0x78 - 0x44];
    u32 unk78;        // 0x78
    unsigned char pad7C[0xB8 - 0x7C];
    u8 unkB8;         // 0xB8
    u8 unkB9;         // 0xB9
};

struct Args {
    u8 unk0;          // 0x00
    unsigned char pad1[3];
    u32 unk4;         // 0x04
    void* unk8;       // 0x08
};

extern "C" {
void fn_1_A3778(void* p, Args* a, int b);

void fn_1_DF67C(Obj* self, Sub* o) {
    int i;

    if (self->vt->fn30(self, o) == 0)
        return;
    for (i = 0; i < (int)self->unkD0; i++) {
        void* p = ((void**)&self->unkD4)[i];
        if (p) {
            Args a;
            a.unk0 = 1;
            a.unk4 = o->unk78;
            a.unk8 = self;
            fn_1_A3778(p, &a, 0);
        }
    }
    self->vt->fn34(self, self->unkE4);
}

void fn_1_DF730(Obj* self, Sub* o) {
    switch (o->unk3C) {
    case 0xE:
        o->unkB8 = 0;
        o->unkB9 = 0;
        /* fall through */
    case 3:
    case 4:
        if (o->unk40 != 0)
            self->vt->fn40(self, o->unk40);
        break;
    }
}
}
