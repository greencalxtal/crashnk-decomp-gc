// REL unit .text 0x10484..0x10494 (auto/tu_010484): stores three floats
// through the first argument. Retail: stfs f1,0(r3); stfs f2,4(r3);
// stfs f3,8(r3); blr.
//
// Names are local placeholders: only offsets and the store order are
// verified from retail. The card lists this function at 0x10580, which is the
// second address column of the disassembly (the runtime-style column); the
// symbol table and unit range place it at 0x10484.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

struct Vec3f {
    float x;  // 0x00
    float y;  // 0x04
    float z;  // 0x08
};

extern "C" void fn_1_10484(Vec3f* dst, float x, float y, float z) {
    dst->x = x;
    dst->y = y;
    dst->z = z;
}
