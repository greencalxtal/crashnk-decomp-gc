// REL unit .text 0x2112BC..0x2113DC (fn_1_2112BC): meta field setup.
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
void fn_80031D30(void* field, const char* name);
void fn_8003A1D4(void* field, float value);
u8* fn_80056674(void* meta, s32 idx);
void fn_800566BC(void* meta, const char* name, int n);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, s32 idx);
s32 fn_80056B18(void* meta, const char* name);
void fn_800ADC60(void* field, f32* vec);
extern void* lbl_1_bss_5D478;
extern float lbl_1_rodata_176E0;
extern float lbl_1_rodata_176E4;
void fn_1_2110A0();
void fn_1_2113DC();
extern Glob* lbl_802329D0;
extern char lbl_1_data_2F010[];

void fn_1_2112BC() {
    void* meta = lbl_1_bss_5D478;
    char* base = lbl_1_data_2F010;
    s32 idx = fn_80056B18(meta, base);
    fn_800566BC(meta, base + 0x8F0, 6);
    u8* f1 = fn_80056674(meta, idx);
    *(u16*)(f1 + 0x14) = 4;
    u8* f2 = fn_80056674(meta, idx + 2);
    f32 vec1[3];
    vec1[0] = lbl_1_rodata_176E4;
    vec1[1] = lbl_1_rodata_176E4;
    vec1[2] = lbl_1_rodata_176E4;
    fn_800ADC60(f2, vec1);
    u8* f3 = fn_80056674(meta, idx + 3);
    fn_8003A1D4(f3, lbl_1_rodata_176E0);
    u8* f4 = fn_80056674(meta, idx + 4);
    fn_8003A1D4(f4, lbl_1_rodata_176E0);
    u8* f5 = fn_80056674(meta, idx + 5);
    fn_80031D30(f5, base + 0x98C);
    *(void**)(f5 + 0x34) = (void*)fn_1_2110A0;
    fn_80056738(meta, base + 0x944, base + 0x95C, base + 0x974, idx);
    *(void**)((char*)meta + 0x3C) = (void*)fn_1_2113DC;
}
}
