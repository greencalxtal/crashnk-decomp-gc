// main_rel unit .text 0x6D7A0-0x6DB14
//
// fn_1_6D7A0 (172 bytes): registers seven named fields of the table at
// lbl_1_data_DE80 through fn_1_184068, in retail order, then returns 1.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" int fn_1_184068(void* self, void* name, int arg);

extern "C" char lbl_1_data_DE80[];

extern "C" int fn_1_6D7A0(int unused, void* self) {
    fn_1_184068(self, lbl_1_data_DE80 + 0xC, 0);
    fn_1_184068(self, lbl_1_data_DE80 + 0x14, 1);
    fn_1_184068(self, lbl_1_data_DE80 + 0x1C, 2);
    fn_1_184068(self, lbl_1_data_DE80 + 0x24, 3);
    fn_1_184068(self, lbl_1_data_DE80 + 0x2C, 4);
    fn_1_184068(self, lbl_1_data_DE80 + 0x34, 5);
    fn_1_184068(self, lbl_1_data_DE80 + 0x3C, 6);
    return 1;
}
