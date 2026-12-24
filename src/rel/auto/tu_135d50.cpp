// main_rel unit .text 0x135D50-0x135D90
//
// Unregisters the fragment set up by fn_1_135D08 and resets the state word to -2.

typedef signed int s32;

extern "C" s32 lbl_1_data_18898;
extern "C" void __unregister_fragment(int fragmentID);

extern "C" void fn_1_135D50(void) {
    if (lbl_1_data_18898 != -2) {
        __unregister_fragment(lbl_1_data_18898);
        lbl_1_data_18898 = -2;
    }
}
