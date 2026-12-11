// REL unit .text 0x23A598..0x23A5EC (inside auto/tu_23a598): install the two
// vtables and construct the embedded object at +8 with two stack out-params.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
extern char lbl_1_data_3CF0[];
extern char lbl_1_data_34268[];
void fn_1_23AD74(void* object, void* out1, void* out2);
}

extern "C" char* fn_1_23A598(char* self) {
    int out2;
    int out1;
    *(void**)self = lbl_1_data_3CF0;
    *(void**)self = lbl_1_data_34268;
    fn_1_23AD74(self + 0x8, &out1, &out2);
    return self;
}
