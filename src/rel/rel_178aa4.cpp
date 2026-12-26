// REL unit .text 0x178AA4..0x178AB8 (carved from auto/tu_178aa4).
//
// Two-word constructor: stores the owner and clears the pair of fields at
// 0x204/0x208.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned long u32;

extern "C" {
void* fn_1_178AA4(u8* self, u32 owner) {
    *(u32*)self = owner;
    *(u32*)(self + 0x204) = 0;
    *(u32*)(self + 0x208) = 0;
    return self;
}
}
