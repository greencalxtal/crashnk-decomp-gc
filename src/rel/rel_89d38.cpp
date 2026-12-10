// REL unit .text 0x89D38..0x89D4C (carved from auto/tu_089d38).
//
// Word getter: element `index` of the array at +0xC, shifted back by 0x15
// elements (+0x54 bytes).
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" int fn_1_89D38(void* self, int index) {
    char* base = (char*)*(void**)((char*)self + 0xC);
    int* p = (int*)(base + index * 4);
    return *(int*)((char*)p - 0x54);
}
