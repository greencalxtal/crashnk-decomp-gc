// REL unit .text 0xEF18..0xEF3C (from tu_00ed04).
//
// Passes the word at +4 of the object to fn_1_EB38.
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
void fn_1_EB38(void* object);

void fn_1_EF18(void* arg0) {
    fn_1_EB38(*(void**)((char*)arg0 + 4));
}
}
