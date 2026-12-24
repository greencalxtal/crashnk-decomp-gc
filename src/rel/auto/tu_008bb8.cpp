// main_rel unit .text 0x8BB8-0x8C04
// Boot loop entry: runs boot manager action 1 once, then action 2 forever.
// The mode is 1 when the argument is 0, else 2. Never returns.

extern "C" void fn_1_86EC(int a, int b, int c, int d);

extern "C" void fn_1_8BB8(int a) {
    int mode = 2;
    if (a == 0)
        mode = 1;
    fn_1_86EC(mode, 1, 0, 0);
    for (;;) {
        fn_1_86EC(mode, 2, 0, 0);
    }
}
