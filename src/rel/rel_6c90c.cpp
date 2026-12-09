// REL unit .text 0x6C90C..0x6C918 (from tu_06c90c).
//
// Returns the address of a data label.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
extern char lbl_1_data_DD38;

void* fn_1_6C90C() {
    return &lbl_1_data_DD38;
}
}
