// REL unit .text 0x25FDAC..0x25FDF0: calls a helper with (0x30, 0xA) on the
// object when it is non-null and the count (a short) is positive, then returns
// the object. 1 more copy (src/rel/twins/release_with_flags.tpl).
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

extern "C" {
void fn_1_236F64(void* object, s32 a, s32 b);

void* fn_1_25FDAC(void* arg0, s32 arg1) {
    if (arg0 != 0 && (s16)arg1 > 0) {
        fn_1_236F64(arg0, 0x30, 0xA);
    }
    return arg0;
}
}
