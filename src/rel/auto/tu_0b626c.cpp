// REL unit .text 0xB626C..0xB6428: reads 1 bit into out+0x20 and 6 bits into out+0x21
// from a bit stream (LSB-first). Past the limit the value is 0 and the cursor stays put.
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#include "global.h"

static u32 rdn(char* rd, u32 n) {
    u32 pos = *(u32*)(rd + 0xC);
    if (pos + n > *(u32*)(rd + 0x10)) {
        return 0;
    }
    u8* buf = *(u8**)(rd + 4);
    u32 v = 0;
    for (u32 i = 0; i < n; i++) {
        u32 p = pos + i;
        v |= (u32)((buf[p >> 3] >> (p & 7)) & 1) << i;
    }
    *(u32*)(rd + 0xC) = pos + n;
    return v;
}

extern "C" void fn_1_B626C(char* out, char* rd) {
    *(u8*)(out + 0x20) = (u8)rdn(rd, 1);
    *(u8*)(out + 0x21) = (u8)rdn(rd, 6);
}

extern "C" void fn_1_B6400(char* self, char* src) {
    char* p = *(char**)(src + 0x40);
    *(u8*)(self + 0x20) = *(u8*)(src + 0x44);
    *(u8*)(self + 0x21) = p ? *(u8*)(p + 8) : 0;
}
