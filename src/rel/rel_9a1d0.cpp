// REL unit .text 0x9A1D0..0x9A224 (was auto/tu_09a1d0.cpp).
//
// Factory: allocates a 0x68-byte object with (0x68, 0x11), stores 0x68 at +4
// unconditionally (before the null test, as retail does), and returns the
// object when the allocation failed. Otherwise it hands the object (r3) and
// arg0 (r4) to fn_1_9A25C and returns that result.
//
// The field store at +4 happens before the null test in retail (the word is
// written even when the allocation returned 0), so it is kept in that order.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned int u32;
typedef int s32;

extern "C" {
void* fn_1_236D64(u32 size, s32 align);
void* fn_1_9A25C(void* obj, s32 arg);
}

struct R9A1D0Obj {
    u32 f0;  // 0x00
    u32 f4;  // 0x04
};

extern "C" void* fn_1_9A1D0(s32 arg0) {
    R9A1D0Obj* o = (R9A1D0Obj*)fn_1_236D64(0x68, 0x11);
    o->f4 = 0x68;
    if (o != 0) {
        o = (R9A1D0Obj*)fn_1_9A25C(o, arg0);
    }
    return o;
}
