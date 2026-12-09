// REL unit .text 0x1A0134..0x1A0168 (from tu_1a0134).
//
// Calls fn_80058A54 on the object, then clears the word at offset 0xC.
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
void fn_80058A54(void* object);

void fn_1_1A0134(s32* arg0) {
    fn_80058A54(arg0);
    arg0[3] = 0;
}
}
