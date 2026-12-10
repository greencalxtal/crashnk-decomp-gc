// REL unit .text 0x27608C..0x2760F4: releases a pointer in four nested null
// checks (one call) and then its short flags; returns the pointer. 1 more copy
// with another call target (src/rel/twins/release_pair_4.tpl).
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef int s32;

extern "C" {
void* fn_1_275A64(void* p, short flags);
void fn_1_236F64(void* p, int a, int b);

s32 fn_1_27608C(s32 arg0, short arg1) {
    if (arg0 != 0) {
        if (arg0 != 0) {
            if (arg0 != 0) {
                if (arg0 != 0) {
                    fn_1_275A64((void*)arg0, 0);
                }
            }
        }
        if (arg1 > 0) {
            fn_1_236F64((void*)arg0, 0xC, 0xE);
        }
    }
    return arg0;
}
}
