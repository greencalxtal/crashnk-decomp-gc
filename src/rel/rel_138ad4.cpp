// REL unit .text 0x138AD4..0x138AF0 (inside auto/tu_138ad4): two vtable
// pointer stores (base table, then derived table).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
extern char lbl_1_data_E930[];
extern char lbl_1_data_18D74[];

void fn_1_138AD4(void** self);
}

void fn_1_138AD4(void** self) {
    *self = lbl_1_data_E930;
    *self = lbl_1_data_18D74;
}
