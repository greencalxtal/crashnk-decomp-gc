// REL unit .text 0x46A7C-0x46D68 (auto/tu_046a7c): the 0x1C-byte menu-entry
// record (flag at +0x15, float channels at +0x4/+0x8/+0xC of the 1E11C
// block). Offsets, calls and constants read from the retail disassembly.
// EQUIVALENT, not matching: same calls, offsets and data references; the
// register allocation and the float-to-int truncation scheduling differ.
// The uninitialised r4 of fn_1_46AA0/fn_1_46B98 is passed through from the
// caller (retail never sets it before the call to fn_1_80094/fn_1_800B8).

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;

#define W(p, o) (*(u32*)((u8*)(p) + (o)))
#define S(p, o) (*(s32*)((u8*)(p) + (o)))
#define P(p, o) (*(void**)((u8*)(p) + (o)))
#define B(p, o) (*(u8*)((u8*)(p) + (o)))
#define F(p, o) (*(float*)((u8*)(p) + (o)))

extern "C" {
    extern void* lbl_1_bss_1ED2C;
    extern void* lbl_1_bss_1E11C;
    extern const float lbl_1_rodata_143C0;
    extern u8 lbl_1_data_6138[];

    u8 fn_1_80094(void* a, void* b, void* c, void* d);
    u8 fn_1_800B8(void* a, void* b, void* c, void* d);
    void fn_1_7D0D4(void* s);
    void* fn_1_4C084(void* msg);
    void fn_1_14CEA4(void* self, void* name);
    void fn_1_14CEDC(void* self, s32 a, s32 b, void* c);
    void fn_1_14CF20(void* self, s32 a, void* b, s32 c, s32 d);
    void fn_1_14CECC(void* self, void* a, void* b);
}

extern "C" s32 fn_1_46A7C(void* self)
{
    B(self, 0x15) = 0;
    return 1;
}

extern "C" s32 fn_1_46A8C(void* self, s32 a, u8 v)
{
    (void)a;
    B(self, 0x14) = v;
    B(self, 0x15) = 0;
    return 1;
}

extern "C" s32 fn_1_46AA0(void* self, void* a2, void* a3, void* a4, void* a5)
{
    (void)a3;
    if (B(self, 0x15) != 0) {
        return 0;
    }
    if (fn_1_80094(lbl_1_bss_1ED2C, a2, a4, a5) != 0) {
        return 1;
    }
    void* r7 = lbl_1_bss_1E11C;
    float k = lbl_1_rodata_143C0;
    // fctiwz: truncate toward zero, then keep the low byte (stb)
    B(self, 0x16) = (u8)(s32)(k * F(r7, 4));
    B(self, 0x17) = (u8)(s32)(k * F(r7, 8));
    B(self, 0x18) = (u8)(s32)(k * F(r7, 0xC));
    B(self, 0x19) = (u8)W(r7, 0x14);
    B(self, 0x1A) = B(r7, 0x10);
    *(unsigned short*)((u8*)self + 0x1C) = 0;
    *(void**)a4 = (u8*)self + 0x16;
    *(u32*)a5 = 8;
    B(self, 0x15) = 1;
    return 1;
}

extern "C" s32 fn_1_46B98(void* self, void* a2, void* a3, void* a4, void* a5)
{
    (void)a3;
    if (B(self, 0x15) != 0) {
        if (B(self, 0x14) != 0) {
            return 0;
        }
        float k = lbl_1_rodata_143C0;
        void* r3 = lbl_1_bss_1E11C;
        // int -> float through the magic double, then fdivs by the constant
        F(r3, 4) = (float)(s32)B(self, 0x16) / k;
        B(r3, 0x68) = 1;
        F(r3, 8) = (float)(s32)B(self, 0x17) / k;
        B(r3, 0x68) = 1;
        F(r3, 0xC) = (float)(s32)B(self, 0x18) / k;
        B(r3, 0x68) = 1;
        W(r3, 0x14) = B(self, 0x19);
        B(r3, 0x68) = 1;
        B(r3, 0x10) = (B(self, 0x1A) != 0) ? 1 : 0;
        B(r3, 0x68) = 1;
        fn_1_7D0D4(r3);
        return 0;
    }
    if (fn_1_800B8(lbl_1_bss_1ED2C, a2, a4, a5) != 0) {
        return 1;
    }
    *(void**)a4 = (u8*)self + 0x16;
    *(u32*)a5 = 8;
    B(self, 0x15) = 1;
    return 1;
}

extern "C" void fn_1_46CE0(void* a, void* self)
{
    u8* r31 = lbl_1_data_6138;
    (void)a;
    fn_1_14CEA4(self, fn_1_4C084(r31 + 0x2EA8));
    fn_1_14CEDC(self, 1, 0, r31 + 0x19C8);
    fn_1_14CF20(self, 0, r31 + 0x1BC8, 1, 2);
    fn_1_14CECC(self, r31 + 0x21C8, r31 + 0x1FC8);
}
