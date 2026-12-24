// cri unit .text 0x8019E67C-0x8019E700
// One-time start of the CRI modules; lbl_80261850 records the step reached.

extern "C" {
void fn_8019D7E8(void);
void fn_8019D7C8(void);
void fn_801A1660(void);
void fn_801A749C(void);
void fn_801A6970(void);
extern int lbl_80261850;

void fn_8019E67C(void) {
    fn_8019D7E8();
    if (lbl_80261850 != 0) {
        fn_8019D7C8();
    } else {
        lbl_80261850 = 1;
        fn_8019D7C8();
        fn_801A1660();
        lbl_80261850 = 2;
        fn_801A749C();
        lbl_80261850 = 5;
        fn_801A1660();
        lbl_80261850 = 6;
        fn_801A6970();
        lbl_80261850 = 0;
    }
}
}
