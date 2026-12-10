// REL unit .text 0x208F0..0x20900: element store of a fixed array
// (fn_1_208F0, 0x10 bytes). `self` holds eight pointers from +0x728.
//
// Carved from auto/tu_0208f0.cpp. Reconstructed from the retail disassembly
// (build/GCNE7D/main_rel/asm/auto/tu_0208f0.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef signed long s32;

struct S {
    char _00[0x728];
    void* arr[8];
};

extern "C" void fn_1_208F0(void* self, s32 index, void* value) {
    ((S*)self)->arr[index] = value;
}
