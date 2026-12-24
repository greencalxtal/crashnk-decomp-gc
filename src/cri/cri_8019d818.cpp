// cri unit .text 0x8019D818-0x8019D8B4: rounds a size up to a multiple of arg3.
// The "(c)CRI" string is the retail lbl_801E9020 (asm loads it with lis/addi).

extern "C" {
unsigned long strlen(const char*);
extern char lbl_801E9020[];

unsigned int fn_8019D818(int arg0, int arg1, int arg2, unsigned int arg3) {
    unsigned int t;
    if (arg0 == 0) {
        t = arg1 + strlen(lbl_801E9020) + arg2 + arg3 + 0x1B;
    } else {
        t = arg1 + strlen(lbl_801E9020) + arg2 + arg3 + 0x33;
    }
    return arg3 * (t / arg3) - arg2;
}
}
