// REL unit .text 0xB6774..0xB68A0: forwards to fn_1_B5E3C, then sets the 0x10F70 vtables and
// the cos/sin pose from the rodata constants.
// shortcut: retail stores an uninitialised stack word into self+0x6c; this copies a never-written local.
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#include "global.h"

extern char lbl_1_data_10F70;
extern f32 lbl_1_rodata_15108;
extern f32 lbl_1_rodata_1510C;
extern f32 lbl_1_rodata_15118;
extern f64 lbl_1_rodata_15110;
extern "C" double cos(double x);
extern "C" double sin(double x);
extern "C" void fn_1_B5E3C(char* self, void* a, void* b, f32* v, void* r7, s32 r8, void* r9);

extern "C" void fn_1_B6774(char* self, void* a, void* b, f32* v, void* r7, s32 r8, void* r9) {
    fn_1_B5E3C(self, a, b, v, r7, r8, r9);
    *(void**)(self + 4) = (void*)&lbl_1_data_10F70;
    *(void**)(self + 0x30) = (char*)&lbl_1_data_10F70 + 0x10;
    f32 vec[4];
    vec[0] = lbl_1_rodata_15108;
    vec[1] = lbl_1_rodata_15108;
    vec[2] = lbl_1_rodata_1510C;
    *(f32*)(self + 0x50) = (f32)cos(lbl_1_rodata_15110);
    f32 sn = (f32)sin(lbl_1_rodata_15110);
    *(f32*)(self + 0x60) = vec[0] * sn;
    *(f32*)(self + 0x64) = vec[1] * sn;
    *(f32*)(self + 0x68) = vec[2] * sn;
    *(f32*)(self + 0x6C) = vec[3];
    *(s32*)(self + 0x70) = 0;
    *(s32*)(self + 0x74) = 0;
    *(s32*)(self + 0x78) = 0xEA60;
    *(f32*)(self + 0x80) = lbl_1_rodata_15108;
    *(f32*)(self + 0x84) = lbl_1_rodata_1510C;
    *(f32*)(self + 0x88) = lbl_1_rodata_15108;
    *(f32*)(self + 0x90) = lbl_1_rodata_15118;
    *(u8*)(self + 0x94) = 0;
}
