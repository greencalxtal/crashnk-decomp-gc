// REL unit .text 0x1AD9E0..0x1AD9F8 (from tu_1ad9e0).
//
// Returns whether the two words at arg1 and arg2 are equal.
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
bool fn_1_1AD9E0(void* arg0, s32* arg1, s32* arg2) {
    return *arg1 == *arg2;
}
}
