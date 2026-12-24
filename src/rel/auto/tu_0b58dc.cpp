// REL unit .text 0xB58DC..0xB5910: fn_1_B58DC zeroes three words at +8..+0x10;
// fn_1_B58F0 copies the 3 floats at obj->vec(+0x10) into out.
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#include "global.h"

extern "C" void fn_1_B58DC(char* self) {
    *(u32*)(self + 8) = 0;
    *(u32*)(self + 0xC) = 0;
    *(u32*)(self + 0x10) = 0;
}

extern "C" void fn_1_B58F0(f32* out, char* src) {
    char* v = *(char**)(src + 4);
    out[0] = *(f32*)(v + 0x10);
    out[1] = *(f32*)(v + 0x14);
    out[2] = *(f32*)(v + 0x18);
}
