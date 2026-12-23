// REL unit .text 0x1F6EE4..0x1F6F18: restarts the sprite group's phases.
extern "C" int fn_1_1F6D4C(void* group, unsigned char state);
extern void* lbl_1_bss_59A78[];

extern "C" int fn_1_1F6EE4(unsigned char state) {
    fn_1_1F6D4C(lbl_1_bss_59A78[0], state);
    return 1;
}
