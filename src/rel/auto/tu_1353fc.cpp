// main_rel unit .text 0x1353FC-0x13542C
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#pragma fp_contract off

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

// Retail returns r3 unchanged (the out pointer); f1..f4 are stored in order.
extern "C" void* fn_1_1353FC(void* out, f32 a, f32 b, f32 c, f32 d) {
    f32* o = (f32*)out;
    o[0] = a;
    o[1] = b;
    o[2] = c;
    o[3] = d;
    return out;
}

extern "C" void fn_1_135410(void* dst, void* src) {
    f32* d = (f32*)dst;
    f32* s = (f32*)src;
    f32 x1 = s[1];
    f32 x0 = s[0];
    d[0] = x0;
    f32 x2 = s[2];
    d[1] = x1;
    d[2] = x2;
}
