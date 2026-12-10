// REL unit .text 0x12FA68..0x12FA98 (carved from auto/tu_12cd18).
//
// Registers the callback fn_1_1169C0 with the table lbl_1_data_176E8
// (fn_1_1A0970 is the registration helper).
//
// Flags (cflags_rel, GC/2.7).

typedef unsigned char u8;

extern "C" void fn_1_1169C0();
extern "C" u8 lbl_1_data_176E8[];
extern "C" void fn_1_1A0970(void (*callback)(), void* table);

extern "C" void fn_1_12FA68() {
    fn_1_1A0970(fn_1_1169C0, lbl_1_data_176E8);
}
