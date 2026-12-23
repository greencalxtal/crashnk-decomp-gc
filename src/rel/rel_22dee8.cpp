// REL unit .text 0x22DEE8..0x22DFF8: init of the vvOcclusionAttr meta object
// (retail fn_1_22DEE8, 1 function). Called as the init hook of fn_80057240.
// Reads the meta object at *lbl_1_bss_60ADC, adds the field tables of
// lbl_1_data_337F0 (names +0x18, +0x80, +0xA0, +0xC0), keeps a cached object
// in lbl_802392C8 (from the engine context +0x34) and sets the callback at +0x3C.
// Flags: cflags_rel (GC/2.7), see configure.py.

typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;

extern "C" {
extern void* lbl_1_bss_60ADC;      // meta object (pointer)
extern u8 lbl_1_data_337F0[];      // field description tables
extern void* lbl_802392C8;         // cached object (pointer)
extern void* lbl_802329D0;         // engine context (pointer)
s32 fn_80056B18(void* meta);
void fn_800566BC(void* meta, void* creators, s32 count);
void* fn_80056674(void* meta, s32 index);
void* fn_800575B0(void* arg);
void fn_8003A1D4(void* f, float v);
void fn_80045A94(void* f, s32 a);
void fn_80056738(void* meta, void* names, void* slots, void* values, s32 value);
void fn_1_22DFF8();
}

extern "C" void fn_1_22DEE8() {
    void* o = lbl_1_bss_60ADC;
    u8* d = lbl_1_data_337F0;
    s32 idx = fn_80056B18(o);
    fn_800566BC(o, d + 0x18, 8);
    void* f = fn_80056674(o, idx);
    if (lbl_802392C8 == 0) {
        lbl_802392C8 = fn_800575B0(*(void**)((u8*)lbl_802329D0 + 0x34));
    }
    *(void**)((u8*)f + 0x38) = lbl_802392C8;
    *((u8*)f + 0x34) = 1;
    void* g = fn_80056674(o, idx + 6);
    fn_8003A1D4(g, 1.0f);
    void* h = fn_80056674(o, idx + 7);
    fn_80045A94(h, -1);
    fn_80056738(o, d + 0x80, d + 0xA0, d + 0xC0, idx);
    *(void**)((u8*)o + 0x3C) = (void*)fn_1_22DFF8;
}
