// REL unit .text 0x9474..0x94B0 (from tu_008d54).
//
// Calls fn_80006E00 on the object when it is non-null and the count (a short)
// is positive, then returns the object.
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
void fn_80006E00(void* object, s32 count);

void* fn_1_9474(void* arg0, s32 arg1) {
    if (arg0 != 0 && (s16)arg1 > 0) {
        fn_80006E00(arg0, arg1);
    }
    return arg0;
}
}
