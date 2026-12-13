// REL unit .text 0x236124..0x23623C: fn_1_236124 lazily builds
// the descriptor table at lbl_1_data_33F98 through five
// fn_1_2380DC registrations (the second with extra key words),
// guarded by the lbl_1_bss_60EE0 byte; fn_1_2361F0 tears it down
// when the byte is set. Both return 0.

typedef unsigned char u8;
typedef signed long s32;

extern u8 lbl_1_bss_60EE0;
extern char lbl_1_data_33F98[];

extern "C" {
void* fn_1_23624C();
void fn_1_236B04();
void fn_1_2371B8();
void fn_1_2383D4();
void fn_1_237388();
void fn_1_23738C();
void fn_1_2384FC();
void fn_1_237200();
void fn_1_236C2C();
void fn_1_2380DC(void* a, void* b, ...);
}

extern "C" s32 fn_1_236124() {
    if (lbl_1_bss_60EE0 == 0) {
        fn_1_236B04();
        fn_1_2371B8();
        fn_1_2383D4();
        fn_1_237388();
        lbl_1_bss_60EE0 = 1;
        fn_1_2380DC((char*)fn_1_23624C() + 8, lbl_1_data_33F98);
        fn_1_2380DC((char*)fn_1_23624C() + 8, lbl_1_data_33F98 + 0x28, 0x11C1, 0x01317F17);
        fn_1_2380DC((char*)fn_1_23624C() + 8, lbl_1_data_33F98 + 0x54);
        fn_1_2380DC((char*)fn_1_23624C() + 8, lbl_1_data_33F98 + 0x68);
        fn_1_2380DC((char*)fn_1_23624C() + 8, lbl_1_data_33F98 + 0x90);
    }
    return 0;
}

extern "C" s32 fn_1_2361F0() {
    if (lbl_1_bss_60EE0 == 1) {
        fn_1_23738C();
        fn_1_2384FC();
        fn_1_237200();
        fn_1_236C2C();
        lbl_1_bss_60EE0 = 0;
    }
    return 0;
}
