// REL unit .text 0x13BC70..0x13BC80 (from tu_13bc3c).
//
// Stores 7 at +0x390 of the object and returns 0: one of the flag resets that
// this TU repeats (26 copies of the shape in the same unit).
//
// Names are local placeholders: only offsets are verified from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
int fn_1_13BC70(void* self) {
    *(int*)((char*)self + 0x390) = 7;
    return 0;
}
}
