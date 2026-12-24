// REL unit .text 0xB5D3C..0xB5E0C: fn_1_B5D3C runs fn_1_B5D7C once (flag at +0x18);
// fn_1_B5D7C sends a 3-float position from obj (+0xC..+0x14) to the sound manager.
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#include "global.h"

extern "C" void* lbl_1_bss_43CDC;
extern "C" s32 fn_1_59A10(s32 id);
extern "C" s32 fn_1_1035B0(void* mgr, void* pos, s32 voice, s32 cat);
extern "C" void fn_1_B5D7C(char* self);

extern "C" void fn_1_B5D7C(char* self) {
    char* obj = *(char**)(self + 8);
    u8 id = *(u8*)(obj + 0x21);
    if (id == 0) {
        return;
    }
    f32 pos[3] = {*(f32*)(obj + 0xC), *(f32*)(obj + 0x10), *(f32*)(obj + 0x14)};
    void* mgr = lbl_1_bss_43CDC;
    s32 voice = fn_1_59A10(id);
    fn_1_1035B0(mgr, pos, voice, 10);
}

extern "C" void fn_1_B5D3C(char* self) {
    if (*(u8*)(self + 0x18) == 0) {
        fn_1_B5D7C(self);
        *(u8*)(self + 0x18) = 1;
    }
}
