// REL unit .text 0x23D6B0..0x23D718: fn_1_23D6B0/fn_1_23D6E4
// bump the byte at lbl_80233418 up/down and forward
// (arg0, oldValue, &lbl_80233418) to fn_8004E108/fn_8004E128
// per the retail registers.

typedef unsigned char u8;

extern u8 lbl_80233418;

extern "C" {
void fn_1_23D6B0(void* arg0);
void fn_1_23D6E4(void* arg0);
void fn_8004E108(void* arg0, u8 old, u8* ptr);
void fn_8004E128(void* arg0, u8 old, u8* ptr);
}

extern "C" void fn_1_23D6B0(void* arg0) {
    u8 old = lbl_80233418;
    lbl_80233418 = old + 1;
    fn_8004E108(arg0, old, &lbl_80233418);
}

extern "C" void fn_1_23D6E4(void* arg0) {
    u8 old = lbl_80233418;
    lbl_80233418 = old - 1;
    fn_8004E128(arg0, old, &lbl_80233418);
}
