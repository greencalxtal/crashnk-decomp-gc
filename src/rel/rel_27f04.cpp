// REL unit .text 0x27F04..0x27F64 (inside auto/tu_027f04): initialise a
// descriptor: vtable, two floats from the source vector, a scale constant and
// the payload pointer.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
extern char lbl_1_data_1D70[];
extern char lbl_1_data_1E1B0[];
extern char lbl_1_data_3580[];
extern float lbl_1_rodata_14108[];
}

extern "C" void* fn_1_27F04(char* self, void* arg1, float* vector, void* arg2) {
    *(void**)self = arg1;
    *(void**)(self + 0x4) = lbl_1_data_1D70;
    *(unsigned short*)(self + 0x8) = 0x14;
    *(void**)(self + 0x4) = lbl_1_data_1E1B0;
    float x = vector[0];
    float y = vector[1];
    float z = vector[2];
    *(float*)(self + 0xC) = x;
    *(float*)(self + 0x10) = y;
    *(float*)(self + 0x14) = z;
    *(float*)(self + 0x18) = lbl_1_rodata_14108[0];
    *(void**)(self + 0x4) = lbl_1_data_3580;
    *(void**)(self + 0x1C) = arg2;
    return self;
}
