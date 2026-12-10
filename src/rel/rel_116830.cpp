// REL unit .text 0x116830..0x116884: releases the object at +4 and frees the
// owner when the count is positive. Near variant of fn_1_212E0.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef int s32;
typedef short s16;

struct Obj {
    char pad0[4];
    void* f4;
};

extern "C" void fn_1_116884(void* p);
extern "C" void fn_80006E00(void* p);

extern "C" void* fn_1_116830(Obj* arg0, s32 arg1) {
    if (arg0 != 0) {
        fn_1_116884(arg0->f4);
        if ((s16)arg1 > 0) {
            fn_80006E00(arg0);
        }
    }
    return arg0;
}
