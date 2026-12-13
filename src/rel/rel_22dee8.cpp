// REL unit .text 0x22DEE8..0x22DFF8 (fn_1_22DEE8): meta field setup.
// Generated from the retail instruction stream (call arguments and stores
// in retail order; lazy pooled values via fn_800575B0).
// EQUIVALENT, not matching (docs/EQUIVALENT.md): GC/2.7 rematerialises
// the string-table base vs retail (fields-init class); same calls,
// arguments and stores.

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long u32;
typedef signed long s32;
typedef float f32;


struct Glob {
    u8 pad00[0x34];
    void* at34;  // 0x34
};

extern "C" {
void fn_8003A1D4(void* field, float value);
void fn_80045A94(void* field, s32 value);
u8* fn_80056674(void* meta, s32 idx);
void fn_800566BC(void* meta, const char* name, int n);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, s32 idx);
s32 fn_80056B18(void* meta, const char* name);
void* fn_800575B0(void* p);
extern void* lbl_1_bss_60ADC;
extern u32 lbl_802392C8;
extern float lbl_1_rodata_17A20;
void fn_1_22DFF8();
extern Glob* lbl_802329D0;
extern char lbl_1_data_337F0[];

void fn_1_22DEE8() {
    void* meta = lbl_1_bss_60ADC;
    char* base = lbl_1_data_337F0;
    s32 idx = fn_80056B18(meta, base);
    fn_800566BC(meta, base + 0x18, 8);
    u8* f1 = fn_80056674(meta, idx);
    if (lbl_802392C8 == 0)
        lbl_802392C8 = (u32)fn_800575B0(lbl_802329D0->at34);
    *(u32*)(f1 + 0x38) = lbl_802392C8;
    *(u8*)(f1 + 0x34) = 1;
    u8* f2 = fn_80056674(meta, idx + 6);
    fn_8003A1D4(f2, lbl_1_rodata_17A20);
    u8* f3 = fn_80056674(meta, idx + 7);
    fn_80045A94(f3, -1);
    fn_80056738(meta, base + 0x80, base + 0xA0, base + 0xC0, idx);
    *(void**)((char*)meta + 0x3C) = (void*)fn_1_22DFF8;
}
}
