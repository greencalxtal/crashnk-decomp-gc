// REL unit .text 0x2348C8..0x234938 (inside auto/tu_234758): construct this
// effect: base call, vtable, then ceil of a constant drives +0x14 and a
// fractional part drives +0x18.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
extern char lbl_1_data_33EE0[];
extern double lbl_1_rodata_17AA8;
extern float lbl_1_rodata_17AB0;

void fn_1_2349E8(char* self);
double ceil(double x);

char* fn_1_2348C8(char* self);
}

char* fn_1_2348C8(char* self) {
    fn_1_2349E8(self);
    *(char**)(self + 0) = lbl_1_data_33EE0;
    float f = (float)ceil(lbl_1_rodata_17AA8);
    *(float*)(self + 0x18) = lbl_1_rodata_17AB0 - f;
    *(int*)(self + 0x14) = (int)f;
    return self;
}
