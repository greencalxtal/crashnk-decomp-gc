// REL unit .text 0x1CD418..0x1CD450: calls fn_80151E38 on the object with a
// zero argument, then clears the word at offset 0xC. Near variant of
// rel/rel_1a0134.cpp (which calls fn_80058A54 with one argument); 3 identical
// copies elsewhere in the REL.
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
void fn_80151E38(void* object, s32 arg);

void fn_1_1CD418(s32* arg0) {
    fn_80151E38(arg0, 0);
    arg0[3] = 0;
}
}
