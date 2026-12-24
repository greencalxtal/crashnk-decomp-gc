// REL unit .text 0x46DF4-0x46F9C (auto/tu_046df4): menu-state reset (fn_1_46DF4)
// and the 15-entry callback registration table (fn_1_46E80, same shape as the
// solved fn_1_49848). Offsets and data symbols read from the retail disassembly.
// EQUIVALENT, not matching: same calls and data references; the register
// allocation differs.

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;

#define W(p, o) (*(u32*)((u8*)(p) + (o)))
#define B(p, o) (*(u8*)((u8*)(p) + (o)))

extern "C" {
    extern void* lbl_1_bss_730;
    extern void* lbl_1_bss_28B0;
    extern u8 lbl_1_bss_F130[];
    extern u8 lbl_1_data_92D0[];
    extern u8 lbl_1_data_92D4[];
    extern u8 lbl_1_data_9210[];

    void fn_1_4B8D4(void* msg, s32 a);
    void fn_1_480F8(void* a);
    void fn_1_1A0970(void*, void*);

    void fn_1_46F9C(void);
    void fn_1_486D8(void);
    void fn_1_47E5C(void);
    void fn_1_486E0(void);
    void fn_1_486E8(void);
    void fn_1_477E4(void);
    void fn_1_488CC(void);
    void fn_1_488E4(void);
    void fn_1_47A88(void);
    void fn_1_47D48(void);
    void fn_1_47C04(void);
    void fn_1_4816C(void);
    void fn_1_486F0(void);
    void fn_1_47DEC(void);
}

extern "C" void fn_1_46DF4(void)
{
    u8* r31 = lbl_1_bss_F130;
    u8* r5 = (u8*)lbl_1_bss_730;
    u8 old = B(r5, 0xA6C);
    B(r5, 0xA6C) = 0;
    fn_1_4B8D4(lbl_1_data_92D4, old != 0);
    W(r31, 0x670) = (u32)-1;
    u8 v = lbl_1_data_92D0[0];
    W(r31, 0x674) = (u32)-1;
    u8* p = (u8*)lbl_1_bss_28B0;
    W(r31, 0x948) = 0;
    B(p, 0x260) = v;
    fn_1_480F8(0);
}

extern "C" void fn_1_46E80(void)
{
    u8* r31 = lbl_1_data_9210;
    fn_1_1A0970((void*)fn_1_46F9C, r31 + 0xD0);
    fn_1_1A0970((void*)fn_1_480F8, r31 + 0xE0);
    fn_1_1A0970((void*)fn_1_486D8, r31 + 0xEC);
    fn_1_1A0970((void*)fn_1_47E5C, r31 + 0xF8);
    fn_1_1A0970((void*)fn_1_486E0, r31 + 0x108);
    fn_1_1A0970((void*)fn_1_486E8, r31 + 0x118);
    fn_1_1A0970((void*)fn_1_477E4, r31 + 0x128);
    fn_1_1A0970((void*)fn_1_488CC, r31 + 0x134);
    fn_1_1A0970((void*)fn_1_488E4, r31 + 0x144);
    fn_1_1A0970((void*)fn_1_47A88, r31 + 0x154);
    fn_1_1A0970((void*)fn_1_47D48, r31 + 0x164);
    fn_1_1A0970((void*)fn_1_47C04, r31 + 0x174);
    fn_1_1A0970((void*)fn_1_4816C, r31 + 0x184);
    fn_1_1A0970((void*)fn_1_486F0, r31 + 0x190);
    fn_1_1A0970((void*)fn_1_47DEC, r31 + 0x19C);
}
