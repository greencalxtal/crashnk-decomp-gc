// REL unit .text 0x116A24..0x116BF4 (auto/tu_116a24): reset of the post-race
// screen object (the constructor body without the vtable and sub-object
// setup). Returns self unchanged. Equivalent: C field order, not retail
// scheduling.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;
typedef signed int s32;

extern "C" {
extern void* lbl_1_bss_28B0;
extern f32 lbl_1_rodata_16018;
}

extern "C" char* fn_1_116A24(char* self) {
    f32 f = lbl_1_rodata_16018;
    *(u8*)(self + 0x10) = 1;
    *(u8*)(self + 0x5A0) = 0;
    *(u8*)(self + 0x5A1) = 0;
    *(u8*)(self + 0x5A2) = 0;
    *(u32*)(self + 0x724) = *(u32*)((char*)lbl_1_bss_28B0 + 0x4C);
    for (s32 i = 0; i < 4; i++) {
        char* r = self + i * 0x20;
        *(u32*)(r + 0x6A4) = 0;
        *(u32*)(r + 0x6A8) = 0;
        *(u32*)(r + 0x6AC) = 0;
        *(u32*)(r + 0x6B0) = 0;
        *(u8*)(r + 0x6B4) = 0;
        *(u32*)(r + 0x6B8) = 0;
        *(u8*)(r + 0x6BC) = 0;
        *(f32*)(r + 0x6C0) = f;
    }
    *(u32*)(self + 0x728) = 0;
    for (s32 j = 0; j < 8; j++) {
        *(u32*)(self + 0x72C + j * 4) = 0;
    }
    *(u32*)(self + 0x758) = 0;
    *(u32*)(self + 0x75C) = 0;
    *(u32*)(self + 0x764) = 0;
    *(u8*)(self + 0x760) = 0;
    *(u32*)(self + 0x6A0) = 0;
    *(u32*)(self + 0x76C) = 0;
    *(u32*)(self + 0x768) = 0;
    *(u32*)(self + 0x770) = 0;
    *(u32*)(self + 0x774) = 0;
    *(u32*)(self + 0x790) = *(u32*)((char*)lbl_1_bss_28B0 + 0x4C);
    *(u32*)(self + 0x784) = 0;
    *(u32*)(self + 0x788) = 0;
    *(u32*)(self + 0x78C) = 0;
    for (s32 i = 0; i < 4; i++) {
        char* b = self + 0x794 + i * 0x54;
        *(u32*)(b + 0x0) = 0;
        *(u32*)(b + 0x4) = 0;
        *(u32*)(b + 0x8) = 0;
        *(u32*)(b + 0xC) = 0;
        *(u8*)(b + 0x10) = 1;
        *(u32*)(b + 0x14) = 0;
        *(u32*)(b + 0x18) = 0;
        *(u8*)(b + 0x3C) = 0;
        *(u32*)(b + 0x40) = 0;
        for (s32 j = 0; j < 8; j++) {
            *(u32*)(b + 0x1C + j * 4) = 0;
        }
        for (s32 j = 0; j < 4; j++) {
            *(u32*)(b + 0x44 + j * 4) = 0;
        }
    }
    for (s32 j = 0; j < 8; j++) {
        *(u32*)(self + 0x8E4 + j * 4) = 0;
    }
    *(u32*)(self + 0x908) = 0;
    *(u8*)(self + 0x90C) = 0;
    for (s32 j = 0; j < 6; j++) {
        *(u32*)(self + 0x910 + j * 4) = 0;
    }
    *(s32*)(self + 0x928) = -1;
    *(u8*)(self + 0x92C) = 1;
    *(u32*)(self + 0x904) = 0;
    *(u32*)(self + 0x968) = 0;
    *(u32*)(self + 0x96C) = 0;
    *(u32*)(self + 0x54) = 0;
    *(u32*)(self + 0xB94) = 0;
    return self;
}
