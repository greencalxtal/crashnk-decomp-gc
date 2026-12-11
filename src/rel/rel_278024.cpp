// REL unit .text 0x278024..0x2780B0 (inside auto/tu_277a28): destroy the
// 0x34-byte elements of the array at +8 back to front and clear the count.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" void fn_1_2759A4(void* object, int arg);

extern "C" void fn_1_278024(char* self) {
    char* begin = *(char**)(self + 0x8);
    char* end = begin + *(int*)(self + 0x4) * 0x34;
    while (end > begin) {
        end -= 0x34;
        fn_1_2759A4(end + 0x24, 0);
    }
    *(int*)(self + 0x4) = 0;
}
