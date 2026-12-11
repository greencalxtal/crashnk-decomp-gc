// REL unit .text 0xDD378..0xDD4C8 (power-ups: crate base constructors).
//
// Both functions are the same constructor shape: fn_1_CFD30 runs with the
// incoming argument registers, a 3-float vector of 1.5f as the fifth
// argument (0x1E, 1 follow), the vtable pair at lbl_1_data_123D0 and
// lbl_1_data_123D0+0x10 is stored at +4/+0x30, the fields +0xD0..+0xEB are
// cleared, the last argument goes to +0xEC and +0x84/+0x88 are set to
// 0x2EE/-1.
// fn_1_DD378 takes five arguments (the fifth lands at +0xEC); fn_1_DD434
// takes six (the sixth lands at +0xEC) and forwards its fifth to
// fn_1_CFD30.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0dd378.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef signed long s32;
typedef float f32;

extern "C" {
void fn_1_CFD30(void* self, void* a2, void* a3, void* a4, void* a5, s32 a6,
                s32 a7);
extern char lbl_1_data_123D0[];

void* fn_1_DD378(void* self, void* a2, void* a3, void* a4, void* a5) {
    f32 vec[3];
    vec[0] = 1.5f;
    vec[1] = 1.5f;
    vec[2] = 1.5f;
    fn_1_CFD30(self, a2, a3, a4, vec, 0x1E, 1);
    *(void**)((char*)self + 0x04) = lbl_1_data_123D0;
    *(void**)((char*)self + 0x30) = lbl_1_data_123D0 + 0x10;
    *(s32*)((char*)self + 0xD0) = 0;
    *(u8*)((char*)self + 0xD8) = 0;
    *(s32*)((char*)self + 0xDC) = 0;
    *(s32*)((char*)self + 0xE0) = 0;
    *(s32*)((char*)self + 0xE4) = 0;
    *(u8*)((char*)self + 0xE8) = 0;
    *(u8*)((char*)self + 0xE9) = 0;
    *(u8*)((char*)self + 0xEA) = 0;
    *(u8*)((char*)self + 0xEB) = 0;
    *(void**)((char*)self + 0xEC) = a5;
    *(s32*)((char*)self + 0x88) = -1;
    *(s32*)((char*)self + 0x84) = 0x2EE;
    return self;
}

void* fn_1_DD434(void* self, void* a2, void* a3, void* a4, void* a5, void* a6) {
    fn_1_CFD30(self, a2, a3, a4, a5, 0x1E, 1);
    *(void**)((char*)self + 0x04) = lbl_1_data_123D0;
    *(void**)((char*)self + 0x30) = lbl_1_data_123D0 + 0x10;
    *(s32*)((char*)self + 0xD0) = 0;
    *(u8*)((char*)self + 0xD8) = 0;
    *(s32*)((char*)self + 0xDC) = 0;
    *(s32*)((char*)self + 0xE0) = 0;
    *(s32*)((char*)self + 0xE4) = 0;
    *(u8*)((char*)self + 0xE8) = 0;
    *(u8*)((char*)self + 0xE9) = 0;
    *(u8*)((char*)self + 0xEA) = 0;
    *(u8*)((char*)self + 0xEB) = 0;
    *(void**)((char*)self + 0xEC) = a6;
    *(s32*)((char*)self + 0x88) = -1;
    *(s32*)((char*)self + 0x84) = 0x2EE;
    return self;
}
}
