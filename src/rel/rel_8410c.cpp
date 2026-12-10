// REL unit .text 0x8410C..0x84140 (carved from auto/tu_083f34).
//
// Clears the first count/32 + 1 words of the array at +4 (count at +8).
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" void fn_1_8410C(void* self) {
    int n = *(int*)((char*)self + 8) / 32;
    for (int i = n; i >= 0; i--)
        ((int*)*(void**)((char*)self + 4))[i] = 0;
}
