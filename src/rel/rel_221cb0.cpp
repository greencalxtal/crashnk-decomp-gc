// REL unit .text 0x221CB0..0x221ED0 (fn_1_221CB0): meta field setup.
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
void* fn_800575B0(void* p);
void fn_80071A18(void* field, s32 value);
extern void* lbl_1_bss_5F05C;
extern u32 lbl_80239928;
extern u32 lbl_80239990;
extern float lbl_1_rodata_178B8;
extern float lbl_1_rodata_178BC;
extern float lbl_1_rodata_178CC;
extern float lbl_1_rodata_178D0;
extern float lbl_1_rodata_178D4;
extern Glob* lbl_802329D0;
extern char lbl_1_data_31EB0[];

void fn_1_221CB0() {
    void* meta = lbl_1_bss_5F05C;
    char* base = lbl_1_data_31EB0;
    s32 idx = fn_80056B18(meta, base);
    fn_800566BC(meta, base + 0x1AC, 15);
    u8* f1 = fn_80056674(meta, idx);
    fn_8003A1D4(f1, lbl_1_rodata_178CC);
    u8* f2 = fn_80056674(meta, idx + 1);
    fn_8003A1D4(f2, lbl_1_rodata_178B8);
    u8* f3 = fn_80056674(meta, idx + 2);
    fn_8001F2FC(f3, 1);
    u8* f4 = fn_80056674(meta, idx + 3);
    fn_8003A1D4(f4, lbl_1_rodata_178B8);
    u8* f5 = fn_80056674(meta, idx + 4);
    fn_8003A1D4(f5, lbl_1_rodata_178B8);
    u8* f6 = fn_80056674(meta, idx + 5);
    fn_8003A1D4(f6, lbl_1_rodata_178BC);
    u8* f7 = fn_80056674(meta, idx + 7);
    fn_80071A18(f7, 16777215);
    u8* f8 = fn_80056674(meta, idx + 8);
    fn_8003A1D4(f8, lbl_1_rodata_178D0);
    u8* f9 = fn_80056674(meta, idx + 9);
    fn_8003A1D4(f9, lbl_1_rodata_178D4);
    u8* f10 = fn_80056674(meta, idx + 0xB);
    if (lbl_80239990 == 0)
        lbl_80239990 = (u32)fn_800575B0(lbl_802329D0->at34);
    *(u32*)(f10 + 0x38) = lbl_80239990;
    *(u8*)(f10 + 0x34) = 1;
    u8* f11 = fn_80056674(meta, idx + 0xC);
    *(u8*)(f11 + 0x26) = 0;
    u8* f12 = fn_80056674(meta, idx + 0xD);
    fn_80045A94(f12, -1);
    u8* f13 = fn_80056674(meta, idx + 0xE);
    if (lbl_80239928 == 0)
        lbl_80239928 = (u32)fn_800575B0(lbl_802329D0->at34);
    *(u32*)(f13 + 0x38) = lbl_80239928;
    *(u8*)(f13 + 0x34) = 1;
    *(u8*)(f13 + 0x26) = 0;
    fn_80056738(meta, base + 0x238, base + 0x274, base + 0x2B0, idx);
}
}
