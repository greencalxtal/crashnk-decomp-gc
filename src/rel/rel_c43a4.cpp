// REL unit .text 0xC43A4..0xC44A8 (weapons: two constructors).
//
// Both run a base constructor with the float lbl_1_rodata_153F0 and the
// constant 46, install lbl_1_data_11698 at +4 (and +16 at +0x30), save an
// argument at +0x100 and finish with the derived vtable. fn_1_C43A4 releases
// the handle at +0x3C; fn_1_C4420 copies two floats out of the global at
// lbl_1_bss_1ED2C into +0x74/+0x7C.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0c43a4.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned long u32;
typedef float f32;

struct Obj {
    unsigned char pad0[4];
    void* unk4;       // 0x04
    unsigned char pad8[0x30 - 8];
    void* unk30;      // 0x30
    unsigned char pad34[0x3C - 0x34];
    void* unk3C;      // 0x3C
    unsigned char pad40[0x74 - 0x40];
    f32 unk74;        // 0x74
    unsigned char pad78[0x7C - 0x78];
    f32 unk7C;        // 0x7C
    unsigned char pad80[0x100 - 0x80];
    u32 unk100;       // 0x100
};

extern "C" {
extern f32 lbl_1_rodata_153F0;
extern char lbl_1_data_11698[];
extern void* lbl_1_bss_36DB4;
extern void* lbl_1_bss_1ED2C;
void fn_1_C3828(void* self, int a, int b, int c, int d, f32 f);
void fn_1_C3974(void* self, int a, int b, int c, int d, int e, float h);
void fn_1_DB0B8(void* a, void* b);

Obj* fn_1_C43A4(Obj* self, int a2, int a3, int a4, int a5) {
    fn_1_C3828(self, a2, a3, a4, 46, lbl_1_rodata_153F0);
    self->unk4 = lbl_1_data_11698;
    self->unk30 = lbl_1_data_11698 + 16;
    self->unk100 = a5;
    fn_1_DB0B8(lbl_1_bss_36DB4, self->unk3C);
    self->unk3C = 0;
    return self;
}

Obj* fn_1_C4420(Obj* self, int a2, int a3, int a4, int a5, int a6) {
    fn_1_C3974(self, a2, a3, a4, a5, 46, lbl_1_rodata_153F0);
    self->unk4 = lbl_1_data_11698;
    self->unk30 = lbl_1_data_11698 + 16;
    self->unk100 = a6;
    self->unk74 = *(f32*)((char*)*(void**)((char*)lbl_1_bss_1ED2C + 40) + 20);
    self->unk7C = *(f32*)((char*)*(void**)((char*)lbl_1_bss_1ED2C + 40) + 24);
    return self;
}
}
