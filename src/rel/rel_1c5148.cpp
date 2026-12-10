// REL unit .text 0x1C5148..0x1C517C (from tu_1c5148).
//
// Calls fn_80148334 on the object, then clears the word at offset 0x24.
// The same shape as rel_1a0134, which clears offset 0xC.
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
void fn_80148334(void* object);

void fn_1_1C5148(s32* arg0) {
    fn_80148334(arg0);
    arg0[9] = 0;
}
}
