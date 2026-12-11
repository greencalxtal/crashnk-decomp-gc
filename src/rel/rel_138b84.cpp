// REL unit .text 0x138B84..0x138BA0 (inside auto/tu_138b4c): two vtable
// pointer stores (base table, then derived table).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
extern char lbl_1_data_E930[];
extern char lbl_1_data_18D64[];

void fn_1_138B84(void** self);
}

void fn_1_138B84(void** self) {
    *self = lbl_1_data_E930;
    *self = lbl_1_data_18D64;
}
