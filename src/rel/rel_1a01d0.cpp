// REL unit .text 0x1A01D0..0x1A020C (fn_1_1A01D0): passes this to
// fn_80148334, then clears the words at +0x28, +0x2C and +0x30.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;

extern "C" {
void fn_80148334(void* arg);
}

struct Obj {
    u8 pad0[0x28];
    u32 f28;  // 0x28
    u32 f2C;  // 0x2C
    u32 f30;  // 0x30
};

extern "C" void fn_1_1A01D0(Obj* arg0) {
    fn_80148334(arg0);
    arg0->f28 = 0;
    arg0->f2C = 0;
    arg0->f30 = 0;
}
