// cri unit .text 0x801DF448-0x801DF48C: clears the words at
// lbl_80294758+0x100..0x10C (the three cached words above) after fn_801AB568.
#define I32AT(base, off) (*(int*)((char*)(base) + (off)))

extern "C" void fn_801AB568(void);
extern char lbl_80294758[];

extern "C" void fn_801DF448(void) {
    fn_801AB568();
    I32AT(lbl_80294758, 0x10c) = 0;
    I32AT(lbl_80294758, 0x108) = 0;
    I32AT(lbl_80294758, 0x104) = 0;
    I32AT(lbl_80294758, 0x100) = 0;
}
