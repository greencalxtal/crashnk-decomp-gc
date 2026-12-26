// REL unit .text 0x23D2FC..0x23D334: fills a 16-byte local through
// fn_80019E8C and copies its first word to the caller's slot. 3 more copies.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned long u32;

extern "C" void fn_80019E8C(void* out, u32 a, u32 b, u32 c, u32 d);

extern "C" void fn_1_23D2FC(u32* self, u32 a, u32 b, u32 c, u32 d) {
    u32 tmp[4];
    fn_80019E8C(tmp, a, b, c, d);
    self[0] = tmp[0];
}
