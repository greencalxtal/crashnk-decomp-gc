// REL unit .text 0x7D48C..0x7D494: accessor of the word at +0x34.
// 11 more copies.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned long u32;

struct Obj {
    u8 pad[0x34];
    u32 f34;            // 0x34
};

extern "C" u32 fn_1_7D48C(Obj* self) {
    return self->f34;
}
