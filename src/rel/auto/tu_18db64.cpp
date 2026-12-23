// REL unit .text 0x18DB64..0x18DC84 (Level data and scene object classes):
// field initialiser fn_1_18DB64 (no argument). Reads the metadata of the
// class at lbl_4A12C, creates two field descriptors through fn_80056674 and
// stores the shared slot values in their +0x38 (lbl_4A148 / lbl_4A138, filled
// once from the engine globals at lbl_802329D0 +0x34). EQUIVALENT, not matching:
// the order of the calls and stores is retail; register allocation differs.
//
// Names are local placeholders: only offsets and call targets are verified.

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;

extern "C" {
extern u8 lbl_1_data_20160[];
extern void* lbl_1_bss_4A12C;
extern void* lbl_1_bss_4A148;
extern void* lbl_1_bss_4A138;
extern void* lbl_802329D0;
extern s32 fn_80056B18(void* meta);
extern void fn_800566BC(void* meta, void* names, s32 count);
extern void* fn_80056674(void* meta, s32 index);
extern void* fn_800575B0(void* arg);
extern void fn_80056738(void* meta, void* names, void* slots, void* offsets, s32 first);
}

extern "C" void fn_1_18DB64(void) {
    void* m = lbl_1_bss_4A12C;
    u8* base = lbl_1_data_20160;
    s32 n = fn_80056B18(m);
    fn_800566BC(m, base + 0x82C, 2);

    void* f1 = fn_80056674(m, n);
    if (lbl_1_bss_4A148 == 0) {
        lbl_1_bss_4A148 = fn_800575B0(*(void**)((u8*)lbl_802329D0 + 0x34));
    }
    *(void**)((u8*)f1 + 0x38) = lbl_1_bss_4A148;
    *((u8*)f1 + 0x34) = 1;

    void* f2 = fn_80056674(m, n + 1);
    if (lbl_1_bss_4A138 == 0) {
        lbl_1_bss_4A138 = fn_800575B0(*(void**)((u8*)lbl_802329D0 + 0x34));
    }
    *(void**)((u8*)f2 + 0x38) = lbl_1_bss_4A138;
    *((u8*)f2 + 0x34) = 1;

    fn_80056738(m, base + 0x858, base + 0x860, base + 0x868, n);
}
