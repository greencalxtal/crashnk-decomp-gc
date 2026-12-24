// main_rel unit .text 0x4AACC-0x4ABAC
// fn_1_4AACC: boot-check setup, fn_1_4AB08: "mcdobootcheck" once-only pass.
// Callee arguments and the state bytes were read from the retail disassembly.

typedef unsigned char u8;
typedef signed int s32;

extern "C" s32 lbl_1_bss_1106C;
extern "C" s32 lbl_1_bss_11070;
extern "C" u8 lbl_1_data_9EA0;
extern "C" char lbl_1_data_9EBC[];

extern "C" s32 fn_1_44A1C(s32 a);
extern "C" s32 fn_1_44CD0(s32 a);
extern "C" void fn_1_44BE4(s32 a);
extern "C" void fn_1_44EB0(s32 a);
extern "C" u8 fn_1_4BC60(const char* name, u8 flag);

extern "C" void fn_1_4AACC(void) {
    lbl_1_bss_1106C = fn_1_44A1C(1);
    lbl_1_bss_11070 = fn_1_44CD0(1);
}

extern "C" s32 fn_1_4AB08(void) {
    if (lbl_1_data_9EA0 != 0) {
        lbl_1_bss_1106C = fn_1_44A1C(1);
        lbl_1_bss_11070 = fn_1_44CD0(1);
        lbl_1_data_9EA0 = 0;
        fn_1_4BC60(lbl_1_data_9EBC, 1);
    } else {
        fn_1_4BC60(lbl_1_data_9EBC, 0);
    }
    fn_1_44BE4(lbl_1_bss_1106C);
    fn_1_44EB0(lbl_1_bss_11070);
    return 0;
}
