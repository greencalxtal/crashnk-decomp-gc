// REL unit .text 0x1819E0..0x1819F4 (fn_1_1819E0): returns whether the
// word at +0xC is nonzero, as a byte.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef signed long s32;

struct Obj {
    u8 pad00[0x0C];
    s32 f0C;          // 0x0C
};

extern "C" u8 fn_1_1819E0(Obj* obj) {
    return obj->f0C != 0;
}
