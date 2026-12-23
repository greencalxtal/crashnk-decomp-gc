// REL unit .text 0x18F0D0..0x18F260 (Level data and scene object classes):
// field initialiser fn_1_18F0D0 (no argument). Same shape as fn_1_18DB64 for
// the class at lbl_4A158: count the fields, register two more and wire the
// field table. EQUIVALENT, not matching: call order is retail; register
// allocation differs.
//
// Names are local placeholders: only offsets and call targets are verified.

typedef unsigned char u8;
typedef signed long s32;

extern "C" {
extern u8 lbl_1_data_20160[];
extern void* lbl_1_bss_4A158;
extern s32 fn_80056B18(void* meta);
extern void fn_800566BC(void* meta, void* names, s32 count);
extern void fn_80056738(void* meta, void* names, void* slots, void* offsets, s32 first);
}

extern "C" void fn_1_18F0D0(void) {
    void* m = lbl_1_bss_4A158;
    u8* base = lbl_1_data_20160;
    s32 n = fn_80056B18(m);
    fn_800566BC(m, base + 0x8F0, 2);
    fn_80056738(m, base + 0x8F8, base + 0x900, base + 0x908, n);
}
