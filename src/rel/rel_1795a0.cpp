// REL unit .text 0x1795A0..0x1795AC (carved from auto/tu_178af4).
//
// Two-word setter: stores the two arguments at 0x0 and 0x4.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned long u32;

extern "C" {
void* fn_1_1795A0(u8* self, u32 a, u32 b) {
    *(u32*)self = a;
    *(u32*)(self + 4) = b;
    return self;
}
}
