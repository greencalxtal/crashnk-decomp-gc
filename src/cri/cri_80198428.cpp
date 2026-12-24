// cri unit .text 0x80198428-0x80198454: run the ADX servers once.

extern "C" {
void fn_801A2F44(void);
void fn_8019E67C(void);
void fn_801A95D0(void);

int fn_80198428(void) {
    fn_801A2F44();
    fn_8019E67C();
    fn_801A95D0();
    return 0;
}
}
