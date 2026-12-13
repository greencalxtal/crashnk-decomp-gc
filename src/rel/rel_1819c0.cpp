// REL unit .text 0x1819C0..0x1819D0 (fn_1_1819C0): returns the pointer
// stored at +0x38 offset by index * 0x40 (64-byte element stride).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef signed long s32;

struct Obj {
    u8 pad00[0x38];
    void* f38;        // 0x38
};

extern "C" void* fn_1_1819C0(Obj* obj, s32 idx) {
    return (char*)obj->f38 + (idx << 6);
}
