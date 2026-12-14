// REL unit .text 0x264330..0x2643C8: lazy singleton at
// lbl_1_bss_66B44 (guard lbl_1_bss_66B48). Creates a
// 0x70 object, initializes it through fn_1_265FBC when
// non-null, publishes it and registers it through
// fn_1_2372CC. Returns the singleton.

typedef signed char s8;
typedef signed int s32;

extern void* lbl_1_bss_66B44;
extern s8 lbl_1_bss_66B48;

extern "C" {
void* fn_1_264330();
void* fn_1_236D64(int size, int align);
void fn_1_265FBC(void* obj);
void fn_1_2372CC(void* obj);
}

extern "C" void* fn_1_264330() {
    if (lbl_1_bss_66B48 == 0) {
        lbl_1_bss_66B48 = 1;
        lbl_1_bss_66B44 = 0;
    }
    if (lbl_1_bss_66B44 == 0) {
        char* made = (char*)fn_1_236D64(0x70, 0x13);
        *(s32*)(made + 4) = 0x70;
        if (made != 0) {
            fn_1_265FBC(made);
        }
        lbl_1_bss_66B44 = made;
        fn_1_2372CC(made);
    }
    return lbl_1_bss_66B44;
}
