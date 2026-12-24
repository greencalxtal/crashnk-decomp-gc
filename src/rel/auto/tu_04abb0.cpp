// main_rel unit .text 0x4ABB0-0x4ABD0
// fn_1_4ABB0: sets the one-shot flag at lbl_1_data_9EA1 (no-op unless it is nonzero).

typedef unsigned char u8;
typedef signed int s32;

extern "C" u8 lbl_1_data_9EA1;

extern "C" s32 fn_1_4ABB0(void) {
    if (lbl_1_data_9EA1 != 0) {
        lbl_1_data_9EA1 = 1;
    }
    return 0;
}
