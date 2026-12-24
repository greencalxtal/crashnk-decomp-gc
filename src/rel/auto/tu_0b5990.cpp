// REL unit .text 0xB5990..0xB5C74: two 8-bit reads from a bit stream into out+4 and out+8.
// Bit order is LSB-first within each byte; a read past the limit yields 0 and does not advance.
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

extern "C" void fn_1_B5990(char* out, char* rd) {
    *(u32*)(out + 4) = rdn(rd, 8);
    *(u32*)(out + 8) = rdn(rd, 8);
}
