// REL unit .text 0x16BEF0..0x16BF0C (carved from auto/tu_16a794).
//
// Append: stores `value` at arr[count] of the array at +0x30 and increments
// the count at +0x34.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" void fn_1_16BEF0(void* self, int value) {
    int count = *(int*)((char*)self + 0x34);
    int* arr = *(int**)((char*)self + 0x30);
    *(int*)((char*)self + 0x34) = count + 1;
    arr[count] = value;
}
