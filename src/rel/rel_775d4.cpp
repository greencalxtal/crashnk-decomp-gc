// REL unit .text 0x775D4..0x775E8: unsigned compare of the word at +0x14
// against the argument, returned as 0/1. 7 more copies.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned long u32;

struct Obj {
    u8 pad[0x14];
    u32 f14;            // 0x14
};

extern "C" bool fn_1_775D4(Obj* self, u32 arg) {
    return arg >= self->f14;
}
