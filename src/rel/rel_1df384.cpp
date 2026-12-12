// REL unit .text 0x1DF384..0x1DF634 (fn_1_1DF384): meta field setup.
// Registers twelve fields from the string table at lbl_1_data_28900
// (+0x23C), sets the float default on n, pooled values (flag byte 1) on
// n+1/n+2, a pooled value on n+4, names n+5 through fn_80031D30 (+0x378)
// and stores the fn_1_1DEE88 handler, flag 1 on n+6 and n+0xB, -1 defaults
// on n+7..n+9, names fields from +0x2E8/+0x318/+0x348 and registers
// fn_1_1DF654 with fn_80056B24. Type and member names are placeholders.

typedef unsigned char u8;
typedef signed long s32;

struct Glob {
    u8 pad00[0x34];
    void* at34;  // 0x34
};

extern "C" {
s32 fn_80056B18(void* meta, const char* name);
void fn_800566BC(void* meta, const char* name, int n);
void* fn_80056674(void* meta, s32 idx);
void fn_8003A1D4(void* field, float value);
void fn_80031D30(void* field, const char* name);
void fn_80048270(void* field, s32 unused, s32 a, s32 b);
void fn_80045A94(void* field, s32 value);
void fn_8001F2FC(void* field, s32 n);
void* fn_800575B0(void* p);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, s32 idx);
void fn_80056B24(void* callback);
void fn_1_1DEE88();
void fn_1_1DF654();
extern void* lbl_1_bss_55130;
extern void* lbl_1_bss_55164;
extern void* lbl_1_bss_55168;
extern void* lbl_1_bss_55174;
extern void* lbl_80239380;
extern Glob* lbl_802329D0;
extern float lbl_1_rodata_17328;
extern char lbl_1_data_28900[];

void fn_1_1DF384() {
    void* meta = lbl_1_bss_55130;
    char* base = lbl_1_data_28900;
    s32 idx = fn_80056B18(meta, base);
    fn_800566BC(meta, base + 0x23C, 0xC);
    fn_8003A1D4(fn_80056674(meta, idx), lbl_1_rodata_17328);
    u8* f1 = (u8*)fn_80056674(meta, idx + 1);
    if (lbl_1_bss_55164 == 0)
        lbl_1_bss_55164 = fn_800575B0(lbl_802329D0->at34);
    *(void**)(f1 + 0x38) = lbl_1_bss_55164;
    *(u8*)(f1 + 0x34) = 1;
    u8* f2 = (u8*)fn_80056674(meta, idx + 2);
    if (lbl_1_bss_55168 == 0)
        lbl_1_bss_55168 = fn_800575B0(lbl_802329D0->at34);
    *(void**)(f2 + 0x38) = lbl_1_bss_55168;
    *(u8*)(f2 + 0x34) = 1;
    u8* f4 = (u8*)fn_80056674(meta, idx + 4);
    if (lbl_1_bss_55174 == 0)
        lbl_1_bss_55174 = fn_800575B0(lbl_802329D0->at34);
    *(void**)(f4 + 0x38) = lbl_1_bss_55174;
    u8* f5 = (u8*)fn_80056674(meta, idx + 5);
    fn_80031D30(f5, base + 0x378);
    *(void**)(f5 + 0x34) = (void*)fn_1_1DEE88;
    u8* f6 = (u8*)fn_80056674(meta, idx + 6);
    fn_8001F2FC(f6, 1);
    *(u8*)(f6 + 0x26) = 0;
    u8* f7 = (u8*)fn_80056674(meta, idx + 7);
    fn_80048270(f7, 0, -1, -1);
    *(u8*)(f7 + 0x26) = 0;
    u8* f8 = (u8*)fn_80056674(meta, idx + 8);
    fn_80045A94(f8, -1);
    *(u8*)(f8 + 0x26) = 0;
    u8* f9 = (u8*)fn_80056674(meta, idx + 9);
    fn_80045A94(f9, -1);
    *(u8*)(f9 + 0x26) = 0;
    u8* fA = (u8*)fn_80056674(meta, idx + 0xA);
    if (lbl_80239380 == 0)
        lbl_80239380 = fn_800575B0(lbl_802329D0->at34);
    *(void**)(fA + 0x38) = lbl_80239380;
    *(u8*)(fA + 0x34) = 1;
    *(u8*)(fA + 0x26) = 0;
    u8* fB = (u8*)fn_80056674(meta, idx + 0xB);
    fn_8001F2FC(fB, 1);
    *(u8*)(fB + 0x26) = 0;
    fn_80056738(meta, base + 0x2E8, base + 0x318, base + 0x348, idx);
    fn_80056B24((void*)fn_1_1DF654);
}
}
