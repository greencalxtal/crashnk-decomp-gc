// REL unit .text 0x26CAB8..0x26CAFC: calls a helper with (0x30, 0x12) on the
// object when it is non-null and the count (a short) is positive, then returns
// the object (the fn_1_25FDAC shape with other arguments). Nothing references
// it, so the link needs force_active (config.yml).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef int s32;
typedef short s16;

extern "C" {
void fn_1_236F64(void* object, s32 a, s32 b);

void* fn_1_26CAB8(void* arg0, s32 arg1) {
    if (arg0 != 0 && (s16)arg1 > 0) {
        fn_1_236F64(arg0, 0x30, 0x12);
    }
    return arg0;
}
}
