// REL unit .text 0x18198C..0x1819A0 (fn_1_18198C): returns whether the
// word at +0x20 is nonzero, as a byte.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef signed long s32;

struct Obj {
    u8 pad00[0x20];
    s32 f20;          // 0x20
};

extern "C" u8 fn_1_18198C(Obj* obj) {
    return obj->f20 != 0;
}
