// REL unit .text 0x25FD64..0x25FDA8: calls a helper with (0x40, 0xA) on the
// object when it is non-null and the count (a short) is positive, then returns
// the object (the fn_1_25FDAC shape with other arguments).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef int s32;
typedef short s16;

extern "C" {
void fn_1_236F64(void* object, s32 a, s32 b);

void* fn_1_25FD64(void* arg0, s32 arg1) {
    if (arg0 != 0 && (s16)arg1 > 0) {
        fn_1_236F64(arg0, 0x40, 0xA);
    }
    return arg0;
}
}
