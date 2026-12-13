// REL unit .text 0x22166C..0x2218F0 (fn_1_22166C): meta field setup.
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
void fn_8001F2FC(void* field, s32 n);
void fn_8003A1D4(void* field, float value);
void fn_80045A94(void* field, s32 value);
u8* fn_80056674(void* meta, s32 idx);
void fn_800566BC(void* meta, const char* name, int n);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, s32 idx);
s32 fn_80056B18(void* meta, const char* name);
void fn_80056B24(void* callback);
void* fn_800575B0(void* p);
void fn_800AEF1C(void* field, f32* vec);
extern void* lbl_1_bss_5F018;
extern u32 lbl_80239380;
extern u32 lbl_80239928;
extern u32 lbl_8023F728;
extern float lbl_1_rodata_178B8;
extern float lbl_1_rodata_178BC;
extern float lbl_1_rodata_178C0;
extern float lbl_1_rodata_178C4;
extern float lbl_1_rodata_178C8;
void fn_1_221910();
extern Glob* lbl_802329D0;
extern char lbl_1_data_31EB0[];

void fn_1_22166C() {
    void* meta = lbl_1_bss_5F018;
    char* base = lbl_1_data_31EB0;
    s32 idx = fn_80056B18(meta, base);
    fn_800566BC(meta, base + 0x1C, 14);
    u8* f1 = fn_80056674(meta, idx);
    fn_8001F2FC(f1, 1);
    u8* f2 = fn_80056674(meta, idx + 1);
    fn_80045A94(f2, 50);
    u8* f3 = fn_80056674(meta, idx + 2);
    fn_8003A1D4(f3, lbl_1_rodata_178B8);
    u8* f4 = fn_80056674(meta, idx + 3);
    fn_8003A1D4(f4, lbl_1_rodata_178BC);
    u8* f5 = fn_80056674(meta, idx + 5);
    f32 vec1[3];
    vec1[0] = lbl_1_rodata_178C0;
    vec1[1] = lbl_1_rodata_178C0;
    vec1[2] = lbl_1_rodata_178C0;
    fn_800AEF1C(f5, vec1);
    u8* f6 = fn_80056674(meta, idx + 6);
    fn_8003A1D4(f6, lbl_1_rodata_178C4);
    u8* f7 = fn_80056674(meta, idx + 7);
    fn_8003A1D4(f7, lbl_1_rodata_178C8);
    u8* f8 = fn_80056674(meta, idx + 8);
    if (lbl_8023F728 == 0)
        lbl_8023F728 = (u32)fn_800575B0(lbl_802329D0->at34);
    *(u32*)(f8 + 0x38) = lbl_8023F728;
    *(u8*)(f8 + 0x26) = 0;
    u8* f9 = fn_80056674(meta, idx + 9);
    *(u8*)(f9 + 0x26) = 0;
    u8* f10 = fn_80056674(meta, idx + 0xA);
    *(u8*)(f10 + 0x26) = 0;
    u8* f11 = fn_80056674(meta, idx + 0xB);
    if (lbl_80239380 == 0)
        lbl_80239380 = (u32)fn_800575B0(lbl_802329D0->at34);
    *(u32*)(f11 + 0x38) = lbl_80239380;
    *(u8*)(f11 + 0x34) = 1;
    *(u8*)(f11 + 0x26) = 0;
    u8* f12 = fn_80056674(meta, idx + 0xC);
    if (lbl_80239928 == 0)
        lbl_80239928 = (u32)fn_800575B0(lbl_802329D0->at34);
    *(u32*)(f12 + 0x38) = lbl_80239928;
    *(u8*)(f12 + 0x34) = 1;
    *(u8*)(f12 + 0x26) = 0;
    u8* f13 = fn_80056674(meta, idx + 0xD);
    fn_8001F2FC(f13, 1);
    *(u8*)(f13 + 0x26) = 0;
    fn_80056738(meta, base + 0xE8, base + 0x120, base + 0x158, idx);
    fn_80056B24((void*)fn_1_221910);
}
}
