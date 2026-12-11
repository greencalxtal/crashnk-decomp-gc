// REL unit .text 0x1B1AB0..0x1B1AC4 (inside auto/tu_1b1ab0): stores the two
// byte arguments into the two boot globals.

extern "C" {
extern unsigned char lbl_1_bss_4D104;
extern unsigned char lbl_1_bss_4D105;

void fn_1_1B1AB0(unsigned char a, unsigned char b) {
    lbl_1_bss_4D104 = a;
    lbl_1_bss_4D105 = b;
}
}
