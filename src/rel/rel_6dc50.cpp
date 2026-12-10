// REL unit .text 0x6DC50..0x6DCA4: registers two named fields on the object
// argument and returns 1. 2 more copies.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" int fn_1_184068(void* self, void* name, int arg);

extern "C" void* lbl_1_data_DF0C;
extern "C" void* lbl_1_data_DF14;

extern "C" int fn_1_6DC50(void* self, void* arg) {
    fn_1_184068(arg, &lbl_1_data_DF0C, 0);
    fn_1_184068(arg, &lbl_1_data_DF14, 1);
    return 1;
}
