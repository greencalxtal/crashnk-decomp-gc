// REL unit .text 0xD3788..0xD3908 (power-ups: crate pickup base).
//
// fn_1_D3788 is the constructor: base ctor fn_1_CF99C(this, a2, a3, 0x29),
// the vtable at lbl_1_data_12074 goes to +4 and +0x14 is cleared.
// fn_1_D37D0 lazily creates the crate stream at +0x14 ("..."+4 or "..."
// +0x20 from lbl_1_data_12028, chosen by self+8->0xB0), registers the
// event at lbl_1_data_12028+0x34 with the object position, then starts the
// stream (mode 2 or 0 from self+8->0x40) and runs the base update. Retail
// leaves r8 (the sixth integer argument of fn_1_1031B8) undefined here.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0d3788.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef signed long s32;
typedef float f32;

extern "C" {
void fn_1_CF99C(void* self, void* a2, void* a3, s32 a4);
void* fn_1_68E30(void* pool, void* name, s32 a);
void fn_1_1031B8(void* mgr, void* event, f32* pos, s32 a, s32 b, f32 c, f32 d);
void fn_1_6C160(void* stream, s32 a, s32 b);
void fn_1_CFA64(void* self);

extern void* lbl_1_bss_16CB0;
extern void* lbl_1_bss_43CDC;
extern char lbl_1_data_12028[];
extern char lbl_1_data_12074[];
extern f32 lbl_1_rodata_15668;
extern f32 lbl_1_rodata_1566C;

void* fn_1_D3788(void* self, void* a2, void* a3) {
    fn_1_CF99C(self, a2, a3, 0x29);
    *(void**)((char*)self + 0x04) = lbl_1_data_12074;
    *(void**)((char*)self + 0x14) = 0;
    return self;
}

void fn_1_D37D0(void* self) {
    void* obj = *(void**)((char*)self + 8);
    if (*(void**)((char*)self + 0x14) == 0) {
        void* stream;
        if (*(u8*)((char*)obj + 0xB0) != 0) {
            stream = fn_1_68E30(lbl_1_bss_16CB0, lbl_1_data_12028 + 4, 0);
        } else {
            stream = fn_1_68E30(lbl_1_bss_16CB0, lbl_1_data_12028 + 0x20, 0);
        }
        *(void**)((char*)self + 0x14) = stream;
        f32 x = *(f32*)((char*)obj + 0x0C);
        f32 y = *(f32*)((char*)obj + 0x10);
        f32 z = *(f32*)((char*)obj + 0x14);
        f32 pos[3];
        pos[0] = (f32)x;
        pos[1] = (f32)y;
        pos[2] = (f32)z;
        fn_1_1031B8(lbl_1_bss_43CDC, lbl_1_data_12028 + 0x34, pos, 0, 0,
                    lbl_1_rodata_15668, lbl_1_rodata_1566C);
    }
    if (*(u8*)((char*)obj + 0x40) == 0) {
        fn_1_6C160(*(void**)((char*)self + 0x14), 2, 0);
    } else {
        fn_1_6C160(*(void**)((char*)self + 0x14), 0, 0);
    }
    fn_1_CFA64(self);
}
}
