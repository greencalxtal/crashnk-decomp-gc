// REL unit .text 0xB6908..0xB6BB8: per-frame update. Returns 1 when the object is done
// (flags, countdown), otherwise either copies the pose from fn_1_2913B0 or integrates the
// velocity into the matrix rows and recomputes the cos/sin block.
// shortcut: retail reads two uninitialised stack words (sp+0x3C into self+0x6C); copied from an unwritten local.
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#include "global.h"

extern "C" void* lbl_1_bss_84C0;
extern f32 lbl_1_rodata_15108;
extern f32 lbl_1_rodata_1510C;
extern f32 lbl_1_rodata_15118;
extern f32 lbl_1_rodata_1511C;
extern f32 lbl_1_rodata_15120;
extern "C" s32 fn_1_B5F94(char* self);
extern "C" void fn_1_2913B0(void* obj, f32* out3, f32* outMat);
extern "C" double cos(double x);
extern "C" double sin(double x);

extern "C" s32 fn_1_B6908(char* self) {
    fn_1_B5F94(self);
    if (*(u8*)(self + 0x94) != 0 || *(u8*)(self + 0x45) != 0) {
        return 1;
    }
    if (*(s32*)(self + 0x78) != 0) {
        char* p = *(char**)((char*)lbl_1_bss_84C0 + 4);
        s32 left = *(s32*)(self + 0x78) - *(s32*)(p + 8);
        *(s32*)(self + 0x78) = left;
        if (left <= 0) {
            return 1;
        }
    }
    if (*(void**)(self + 0x70) != 0) {
        char* q = *(char**)(*(char**)(self + 0x70) + 0x2C);
        void* obj = *(void**)(*(char**)q + 0x94);
        f32 out3[3];
        fn_1_2913B0(obj, out3, (f32*)(self + 0x50));
        *(f32*)(self + 0x10) = out3[0];
        *(f32*)(self + 0x14) = out3[1];
        *(f32*)(self + 0x18) = out3[2];
        return 0;
    }
    char* p = *(char**)((char*)lbl_1_bss_84C0 + 4);
    u32 t = *(u32*)(p + 8);
    f32 tn = (f32)(f64)t / lbl_1_rodata_1511C;
    f32 k = *(f32*)(self + 0x90) * tn;
    f32 v0 = *(f32*)(self + 0x80) * k;
    f32 v1 = *(f32*)(self + 0x84) * k;
    f32 v2 = *(f32*)(self + 0x88) * k;
    *(f32*)(self + 0x10) = *(f32*)(self + 0x10) + v0;
    *(f32*)(self + 0x14) = *(f32*)(self + 0x14) + v1;
    *(f32*)(self + 0x18) = *(f32*)(self + 0x18) + v2;
    f32 a = *(f32*)(self + 0x84) * lbl_1_rodata_15108;
    a = *(f32*)(self + 0x80) * lbl_1_rodata_1510C + a;
    a = *(f32*)(self + 0x88) * lbl_1_rodata_15108 + a;
    f32 angle = lbl_1_rodata_15120 * a;
    f32 sp3C;  // never written in retail: its stack word is read back as-is
    f32 c = (f32)cos((f64)angle);
    f32 s = (f32)sin((f64)angle);
    *(f32*)(self + 0x50) = c;
    *(f32*)(self + 0x60) = lbl_1_rodata_15108 * s;
    *(f32*)(self + 0x64) = lbl_1_rodata_15108 * s;
    *(f32*)(self + 0x68) = lbl_1_rodata_1510C * s;
    *(f32*)(self + 0x6C) = sp3C;
    return 0;
}
