// REL unit .text 0x21CC24..0x21CF48 (fn_1_21CC24): meta field setup.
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
u8* fn_80056674(void* meta, s32 idx);
void fn_800566BC(void* meta, const char* name, int n);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, s32 idx);
s32 fn_80056B18(void* meta, const char* name);
void fn_80056B24(void* callback);
void* fn_800575B0(void* p);
void fn_80071A18(void* field, s32 value);
extern void* lbl_1_bss_5E4E8;
extern u32 lbl_1_bss_5E4A8;
extern u32 lbl_1_bss_5E54C;
extern u32 lbl_802392C8;
extern u32 lbl_80239380;
extern u32 lbl_80239928;
extern u32 lbl_802422E8;
extern float lbl_1_rodata_17888;
extern float lbl_1_rodata_1788C;
extern float lbl_1_rodata_17890;
void fn_1_21CF68();
extern Glob* lbl_802329D0;
extern char lbl_1_data_31308[];

void fn_1_21CC24() {
    void* meta = lbl_1_bss_5E4E8;
    char* base = lbl_1_data_31308;
    s32 idx = fn_80056B18(meta, base);
    fn_800566BC(meta, base + 0x134, 13);
    u8* f1 = fn_80056674(meta, idx);
    fn_8003A1D4(f1, lbl_1_rodata_17888);
    u8* f2 = fn_80056674(meta, idx + 1);
    fn_80071A18(f2, 1);
    u8* f3 = fn_80056674(meta, idx + 2);
    fn_80071A18(f3, 1);
    u8* f4 = fn_80056674(meta, idx + 3);
    fn_8003A1D4(f4, lbl_1_rodata_1788C);
    u8* f5 = fn_80056674(meta, idx + 4);
    fn_8003A1D4(f5, lbl_1_rodata_17890);
    u8* f6 = fn_80056674(meta, idx + 5);
    fn_8003A1D4(f6, lbl_1_rodata_17890);
    u8* f7 = fn_80056674(meta, idx + 6);
    *(u8*)(f7 + 0x26) = 0;
    u8* f8 = fn_80056674(meta, idx + 7);
    if (lbl_80239380 == 0)
        lbl_80239380 = (u32)fn_800575B0(lbl_802329D0->at34);
    *(u32*)(f8 + 0x38) = lbl_80239380;
    *(u8*)(f8 + 0x34) = 1;
    *(u8*)(f8 + 0x26) = 0;
    u8* f9 = fn_80056674(meta, idx + 8);
    if (lbl_802392C8 == 0)
        lbl_802392C8 = (u32)fn_800575B0(lbl_802329D0->at34);
    *(u32*)(f9 + 0x38) = lbl_802392C8;
    *(u8*)(f9 + 0x34) = 1;
    *(u8*)(f9 + 0x26) = 0;
    u8* f10 = fn_80056674(meta, idx + 9);
    if (lbl_802422E8 == 0)
        lbl_802422E8 = (u32)fn_800575B0(lbl_802329D0->at34);
    *(u32*)(f10 + 0x38) = lbl_802422E8;
    *(u8*)(f10 + 0x34) = 1;
    u8* f11 = fn_80056674(meta, idx + 0xA);
    if (lbl_1_bss_5E54C == 0)
        lbl_1_bss_5E54C = (u32)fn_800575B0(lbl_802329D0->at34);
    *(u32*)(f11 + 0x38) = lbl_1_bss_5E54C;
    *(u8*)(f11 + 0x34) = 1;
    u8* f12 = fn_80056674(meta, idx + 0xB);
    if (lbl_1_bss_5E4A8 == 0)
        lbl_1_bss_5E4A8 = (u32)fn_800575B0(lbl_802329D0->at34);
    *(u32*)(f12 + 0x38) = lbl_1_bss_5E4A8;
    *(u8*)(f12 + 0x34) = 1;
    u8* f13 = fn_80056674(meta, idx + 0xC);
    if (lbl_80239928 == 0)
        lbl_80239928 = (u32)fn_800575B0(lbl_802329D0->at34);
    *(u32*)(f13 + 0x38) = lbl_80239928;
    *(u8*)(f13 + 0x34) = 1;
    *(u8*)(f13 + 0x26) = 0;
    fn_80056738(meta, base + 0x1F0, base + 0x224, base + 0x258, idx);
    fn_80056B24((void*)fn_1_21CF68);
}
}
