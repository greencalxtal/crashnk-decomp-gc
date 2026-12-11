// REL unit .text 0x2325D4..0x232600 (inside auto/tu_23233c): two vtable
// stores and three zero words.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
extern char lbl_1_data_3CF0[];
extern char lbl_1_data_33E84[];

void fn_1_2325D4(char* self);
}

void fn_1_2325D4(char* self) {
    *(void**)self = lbl_1_data_3CF0;
    *(void**)self = lbl_1_data_33E84;
    *(int*)(self + 8) = 0;
    *(int*)(self + 0xC) = 0;
    *(int*)(self + 0x10) = 0;
}
