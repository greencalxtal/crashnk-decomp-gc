// REL unit .text 0xE0E70..0xE0F84 (weapons: explosion effect setup).
//
// fn_1_E0E70 runs the base setup, picks the manager float at +0xE4 or +0xE8
// from the byte at self+0x2C, creates the "sfx/expl" sound stream, feeds it
// the two vectors at self+0x10 and self+0x1C, applies the same float to the
// three components of a position vector through fn_800A70F4, starts the
// stream, and registers the "weapon:explosion:bomb" event at self+0x10.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0e0e70.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef signed long s32;
typedef float f32;

extern "C" {
void fn_1_E08C0(void* self, void*);
void* fn_1_68E30(void* pool, char* name, s32 a, void* d);
void fn_1_6C33C(void* stream, void* vec);
void fn_1_6C3A8(void* stream, void* vec);
void* fn_1_6C4B4(void* stream);
void fn_1_6C4C0(void* stream);
void fn_1_6C160(void* stream, s32 a, s32 b);
void fn_1_1031B8(void* mgr, char* event, void* pos, s32 a, s32 b,
                 void* mgr2, f32 c, f32 d);
void fn_800A70F4(void* a, f32* vec);

extern void* lbl_1_bss_16CB0;
extern void* lbl_1_bss_3ECE4;
extern void* lbl_1_bss_43CDC;
extern f32 lbl_1_rodata_15828;
extern f32 lbl_1_rodata_1582C;
extern char lbl_1_data_12618[];
extern char lbl_1_data_12624[];

void fn_1_E0E70(void* self, void* a2) {
    f32 pos[3];
    f32 level;
    void* stream;
    void* ret;

    fn_1_E08C0(self, a2);
    if (*(u8*)((char*)self + 0x2C) == 0) {
        level = *(f32*)((char*)lbl_1_bss_3ECE4 + 0xE4);
    } else {
        level = *(f32*)((char*)lbl_1_bss_3ECE4 + 0xE8);
    }
    stream = fn_1_68E30(lbl_1_bss_16CB0, lbl_1_data_12618, 0,
                        (void*)&lbl_1_bss_16CB0);
    *(void**)((char*)self + 0x30) = stream;
    fn_1_6C33C(stream, (char*)self + 0x10);
    fn_1_6C3A8(stream, (char*)self + 0x1C);
    pos[0] = level;
    pos[1] = level;
    pos[2] = level;
    ret = fn_1_6C4B4(stream);
    fn_800A70F4(ret, pos);
    fn_1_6C4C0(stream);
    fn_1_6C160(stream, 0, 0);
    fn_1_1031B8(lbl_1_bss_43CDC, lbl_1_data_12624, (char*)self + 0x10, 0, 0,
                 &lbl_1_bss_43CDC, lbl_1_rodata_15828, lbl_1_rodata_1582C);
}
}
