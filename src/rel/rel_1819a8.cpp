// REL unit .text 0x1819A8..0x1819B8 (fn_1_1819A8): returns the pointer
// stored at +0x34 offset by index * 0x40 (64-byte element stride).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef signed long s32;

struct Obj {
    u8 pad00[0x34];
    void* f34;        // 0x34
};

extern "C" void* fn_1_1819A8(Obj* obj, s32 idx) {
    return (char*)obj->f34 + (idx << 6);
}
