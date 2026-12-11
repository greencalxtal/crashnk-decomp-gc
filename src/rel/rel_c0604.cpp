// REL unit .text 0xC0604..0xC0768 (weapons: effect tick and entry reset, both
// hot census functions; suffix of auto unit tu_0bfe84, the rest stays auto).
//
// fn_1_C0604: adds the frame delta to +0x9C and, when the +0x4 descriptor has
// flag 2, the +0x8B0 id is -1, or +0x98 is set, runs fn_1_BFE84(self),
// fn_1_C009C(self), fn_1_60F44(self+4, bit 10 of the +0x8 descriptor's +0x4),
// the per-entry fn_1_BF104 loop over +0x90 entries at +0x8C (0x30 stride),
// and clears +0x9C.
// fn_1_C06D8: resets every one of the +0x90 0x30-byte entries at +0x8C:
// zeroed words, the rodata float at +0x10/+0x14/+0x18, -1 at +0x1C/+0x20,
// zero at +0x24/+0x28 and the two bytes +0x2C/+0x2D, then the entry id from
// lbl_1_bss_1330C->+0x24 plus the entry index times 0x64.
//
// Names are retail symbols; offsets and call targets are from
// build/GCNE7D/main_rel/asm/auto/tu_0bfe84.s. Every call's arguments were
// traced in the asm.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef signed long s32;
typedef unsigned long u32;
typedef float f32;

struct InnerC06 {
    u8 pad0[0x10];
    u32 f10;  // 0x10
    u8 pad14[0x8B0 - 0x14];
    s32 f8B0;  // 0x8B0
};

struct DescC06 {
    u8 pad0[4];
    u32 f4;  // 0x04
};

struct EntryC06 {
    u32 f0;  // 0x00 id
    u32 f4;
    u32 f8;
    u32 fC;
    f32 x, y, z;  // 0x10
    u32 f1C;      // 0x1C
    u32 f20;      // 0x20
    u32 f24;      // 0x24
    u32 f28;      // 0x28
    u8 b2C;       // 0x2C
    u8 b2D;       // 0x2D
};

struct SelfC06 {
    u8 pad0[4];
    InnerC06* f4;  // 0x04
    DescC06* f8;   // 0x08
    u8 padC[0x8C - 0xC];
    EntryC06* f8C;  // 0x8C
    s32 f90;        // 0x90
    u8 pad94[0x98 - 0x94];
    u8 b98;  // 0x98
    u8 pad99[0x9C - 0x99];
    u32 f9C;  // 0x9C
};

extern "C" {

extern void* lbl_1_bss_84C0;
extern void* lbl_1_bss_1330C;
extern const f32 lbl_1_rodata_152F4;

void fn_1_BFE84(SelfC06* self);
void fn_1_C009C(SelfC06* self);
void fn_1_60F44(void* obj, s32 flag);
void fn_1_BF104(SelfC06* self, EntryC06* e);

void fn_1_C0604(SelfC06* self) {
    int i;

    self->f9C += *(u32*)((char*)*(void**)((char*)lbl_1_bss_84C0 + 4) + 8);
    if ((self->f4->f10 & 2) != 0 || self->f4->f8B0 != -1 || self->b98 != 0) {
        fn_1_BFE84(self);
        fn_1_C009C(self);
        fn_1_60F44(self->f4, (self->f8->f4 >> 10) & 1);
        for (i = 0; i < self->f90; i++) {
            fn_1_BF104(self, (EntryC06*)((char*)self->f8C + i * 0x30));
        }
        self->f9C = 0;
    }
}

void fn_1_C06D8(SelfC06* self) {
    int i;

    for (i = 0; i < self->f90; i++) {
        EntryC06* e = (EntryC06*)((char*)self->f8C + i * 0x30);
        e->f0 = 0;
        e->f4 = 0;
        e->f8 = 0;
        e->fC = 0;
        e->x = lbl_1_rodata_152F4;
        e->y = lbl_1_rodata_152F4;
        e->z = lbl_1_rodata_152F4;
        e->f1C = 0xFFFFFFFF;
        e->f20 = 0xFFFFFFFF;
        e->f24 = 0;
        e->f28 = 0;
        e->b2C = 0;
        e->b2D = 0;
        e->f0 = *(u32*)((char*)*(void**)&lbl_1_bss_1330C + 0x24) + i * 0x64;
    }
}

}  // extern "C"
