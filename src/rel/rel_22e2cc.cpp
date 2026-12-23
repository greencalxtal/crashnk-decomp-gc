// REL unit .text 0x22E2CC..0x22E344: init of the vvOcclusionGamecubeEndAttr meta
// object (retail fn_1_22E2CC, 1 function). Field tables of lbl_1_data_337F0
// at +0xFC (one entry) and +0x108/+0x10C/+0x110 (names, slots, values).
// Flags: cflags_rel (GC/2.7), see configure.py.

typedef unsigned char u8;
typedef int s32;

extern "C" {
extern void* lbl_1_bss_60B04;      // meta object (pointer)
extern u8 lbl_1_data_337F0[];
s32 fn_80056B18(void* meta);
void fn_800566BC(void* meta, void* creators, s32 count);
void fn_80056738(void* meta, void* names, void* slots, void* values, s32 value);
}

extern "C" void fn_1_22E2CC() {
    void* o = lbl_1_bss_60B04;
    u8* d = lbl_1_data_337F0;
    s32 idx = fn_80056B18(o);
    fn_800566BC(o, d + 0xFC, 1);
    fn_80056738(o, d + 0x108, d + 0x10C, d + 0x110, idx);
}
