// REL unit .text 0x172D54..0x172D70 (inside auto/tu_1724e0): append one word
// to the array at +0x40 with the count at +0x44.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" void fn_1_172D54(char* self, int value);

void fn_1_172D54(char* self, int value) {
    int n = *(int*)(self + 0x44);
    int* array = *(int**)(self + 0x40);
    *(int*)(self + 0x44) = n + 1;
    array[n] = value;
}
