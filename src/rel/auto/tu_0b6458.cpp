// REL unit .text 0xB6458..0xB64C8: object setup that forwards to fn_1_B5CA4, then sets float fields.
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#include "global.h"

extern char lbl_1_data_10F60;
extern f32 lbl_1_rodata_150F8;
extern f32 lbl_1_rodata_150FC;
extern "C" void fn_1_B5CA4(char* self, void* p0, u32 p1, u32 p2, u8 p3);

extern "C" void fn_1_B6458(char* self, void* p0, u32 p1, u32 p2, u8 p3) {
    fn_1_B5CA4(self, p0, p1, p2, p3);
    *(void**)(self + 4) = (void*)&lbl_1_data_10F60;
    f32 c = lbl_1_rodata_150F8;
    *(f32*)(self + 0x1C) = c;
    *(f32*)(self + 0x20) = c;
    *(f32*)(self + 0x24) = c;
    *(f32*)(self + 0x28) = c;
    *(f32*)(self + 0x2C) = c;
    *(f32*)(self + 0x30) = lbl_1_rodata_150FC;
    *(f32*)(self + 0x34) = c;
    *(u8*)(self + 0x38) = 1;
}
