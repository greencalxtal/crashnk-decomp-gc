// REL unit .text 0x1D8054..0x1D8070 (VV rendering: global slot set/clear).
//
// The rest of the original TU stays in auto/tu_1d80b0.cpp. Types and names
// are local placeholders: only offsets and call targets are verified from
// retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef float f32;

extern "C" {
extern void* lbl_1_data_28090;

void fn_1_1D8054(void* p) {
    lbl_1_data_28090 = p;
}

void fn_1_1D8060(void) {
    lbl_1_data_28090 = (void*)-1;
}

}
