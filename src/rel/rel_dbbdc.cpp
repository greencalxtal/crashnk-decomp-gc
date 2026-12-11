// REL unit .text 0xDBBDC..0xDBD68 (power-ups: nitro crate).
//
// fn_1_DBBDC is the destructor thunk: it tail-calls fn_1_D8034(this - 4).
// fn_1_DBBE4 is the constructor: base ctor fn_1_CF99C(this, a2, a3, 0x1D),
// vtable lbl_1_data_1220C at +4, +0x14 cleared.
// fn_1_DBC2C lazily creates the "powerups/crate_nitro" stream at +0x14 and,
// unless lbl_1_bss_28B0->0x180 is 6, registers "weapon:crate:drop" with the
// object position. It then starts the stream (mode 2 or 0 from self+8->0x40),
// storing 5.0f at stream->0x114 in the first case, and runs the base update.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0dbbdc.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef signed long s32;
typedef float f32;

extern "C" {
void fn_1_D8034(void* self);
void fn_1_CF99C(void* self, void* a2, void* a3, s32 a4);
void* fn_1_68E30(void* pool, void* name, s32 a, void* d);
void fn_1_1031B8(void* mgr, void* event, f32* pos, s32 a, s32 b, void* c,
                 f32 d, f32 e);
void fn_1_6C160(void* stream, s32 a, s32 b);
void fn_1_CFA64(void* self);

extern void* lbl_1_bss_16CB0;
extern void* lbl_1_bss_28B0;
extern void* lbl_1_bss_43CDC;
extern char lbl_1_data_121E0[];
extern char lbl_1_data_121F8[];
extern char lbl_1_data_1220C[];
extern f32 lbl_1_rodata_15770;
extern f32 lbl_1_rodata_15774;
extern f32 lbl_1_rodata_15778;

void fn_1_DBBDC(void* self) {
    fn_1_D8034((char*)self - 4);
}

void* fn_1_DBBE4(void* self, void* a2, void* a3) {
    fn_1_CF99C(self, a2, a3, 0x1D);
    *(void**)((char*)self + 0x04) = lbl_1_data_1220C;
    *(void**)((char*)self + 0x14) = 0;
    return self;
}

void fn_1_DBC2C(void* self) {
    void* obj = *(void**)((char*)self + 8);
    if (*(void**)((char*)self + 0x14) == 0) {
        *(void**)((char*)self + 0x14) = fn_1_68E30(
            lbl_1_bss_16CB0, lbl_1_data_121E0, 0, (void*)&lbl_1_bss_16CB0);
        if (*(s32*)((char*)lbl_1_bss_28B0 + 0x180) != 6) {
            f32 x = *(f32*)((char*)obj + 0x0C);
            f32 y = *(f32*)((char*)obj + 0x10);
            f32 z = *(f32*)((char*)obj + 0x14);
            f32 pos[3];
            pos[0] = (f32)x;
            pos[1] = (f32)y;
            pos[2] = (f32)z;
            fn_1_1031B8(lbl_1_bss_43CDC, lbl_1_data_121F8, pos, 0, 0,
                        (void*)&lbl_1_rodata_15774, lbl_1_rodata_15770,
                        lbl_1_rodata_15774);
        }
    }
    if (*(u8*)((char*)obj + 0x40) == 0) {
        void* stream = *(void**)((char*)self + 0x14);
        fn_1_6C160(stream, 2, 0);
        *(f32*)((char*)*(void**)stream + 0x114) = lbl_1_rodata_15778;
    } else {
        fn_1_6C160(*(void**)((char*)self + 0x14), 0, 0);
    }
    fn_1_CFA64(self);
}
}
