// REL unit .text 0xB5CA4..0xB5CE0: constructor-like setup of a 0x1C-byte object.
// The vtable store to lbl_1_data_CC9C is overwritten by lbl_1_data_10F00 before return.
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#include "global.h"

extern char lbl_1_data_CC9C;
extern char lbl_1_data_10F00;

extern "C" void fn_1_B5CA4(char* self, void* p0, u32 p1, u32 p2, u8 p3) {
    *(void**)(self + 0) = p0;
    *(u32*)(self + 8) = p1;
    *(u8*)(self + 0xC) = p3;
    *(u32*)(self + 0x10) = 8;
    *(void**)(self + 4) = (void*)&lbl_1_data_CC9C;
    *(void**)(self + 4) = (void*)&lbl_1_data_10F00;
    *(u32*)(self + 0x14) = p2;
    *(u8*)(self + 0x18) = 0;
}
