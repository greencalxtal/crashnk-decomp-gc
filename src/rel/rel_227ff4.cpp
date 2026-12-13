// REL unit .text 0x227FF4..0x22826C (fn_1_227FF4): meta field setup.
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
void fn_80056B24(void* callback);
void* fn_800575B0(void* p);
extern void* lbl_1_bss_5F8C8;
extern u32 lbl_802392E8;
extern u32 lbl_80239670;
extern u32 lbl_802396C8;
extern u32 lbl_80239738;
extern u32 lbl_80239750;
extern float lbl_1_rodata_179A0;
void fn_1_22828C();
extern Glob* lbl_802329D0;
extern char lbl_1_data_32830[];

void fn_1_227FF4() {
    void* meta = lbl_1_bss_5F8C8;
    char* base = lbl_1_data_32830;
    s32 idx = fn_80056B18(meta, base);
    fn_800566BC(meta, base + 0x2C, 9);
    u8* f1 = fn_80056674(meta, idx);
    fn_80045A94(f1, 1);
    u8* f2 = fn_80056674(meta, idx + 1);
    fn_80045A94(f2, 1);
    u8* f3 = fn_80056674(meta, idx + 2);
    fn_8003A1D4(f3, lbl_1_rodata_179A0);
    u8* f4 = fn_80056674(meta, idx + 3);
    if (lbl_802392E8 == 0)
        lbl_802392E8 = (u32)fn_800575B0(lbl_802329D0->at34);
    *(u32*)(f4 + 0x38) = lbl_802392E8;
    *(u8*)(f4 + 0x34) = 1;
    u8* f5 = fn_80056674(meta, idx + 5);
    if (lbl_802396C8 == 0)
        lbl_802396C8 = (u32)fn_800575B0(lbl_802329D0->at34);
    *(u32*)(f5 + 0x38) = lbl_802396C8;
    *(u8*)(f5 + 0x34) = 1;
    *(u8*)(f5 + 0x26) = 0;
    u8* f6 = fn_80056674(meta, idx + 6);
    if (lbl_80239738 == 0)
        lbl_80239738 = (u32)fn_800575B0(lbl_802329D0->at34);
    *(u32*)(f6 + 0x38) = lbl_80239738;
    *(u8*)(f6 + 0x34) = 1;
    *(u8*)(f6 + 0x26) = 0;
    u8* f7 = fn_80056674(meta, idx + 7);
    if (lbl_80239670 == 0)
        lbl_80239670 = (u32)fn_800575B0(lbl_802329D0->at34);
    *(u32*)(f7 + 0x38) = lbl_80239670;
    *(u8*)(f7 + 0x34) = 1;
    *(u8*)(f7 + 0x26) = 0;
    u8* f8 = fn_80056674(meta, idx + 8);
    if (lbl_80239750 == 0)
        lbl_80239750 = (u32)fn_800575B0(lbl_802329D0->at34);
    *(u32*)(f8 + 0x38) = lbl_80239750;
    *(u8*)(f8 + 0x34) = 1;
    *(u8*)(f8 + 0x26) = 0;
    fn_80056738(meta, base + 0xB8, base + 0xDC, base + 0x100, idx);
    fn_80056B24((void*)fn_1_22828C);
}
}
