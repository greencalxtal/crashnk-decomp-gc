// REL unit .text 0x23D1B8..0x23D1F4: runs fn_8001B5E0, then fn_1_23D1F4
// with self and the address of lbl_1_data_343A0.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#pragma force_active on

extern "C" {
extern char lbl_1_data_343A0;
void fn_8001B5E0(void* self);
void fn_1_23D1F4(void* self, void* data);

void fn_1_23D1B8(void* self) {
    fn_8001B5E0(self);
    fn_1_23D1F4(self, &lbl_1_data_343A0);
}
} // extern "C"
