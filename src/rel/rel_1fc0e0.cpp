// REL unit .text 0x1FC0E0 (fn_1_1FC0E0): meta field setup.
// Generated from the retail call/store sequence; body shape as in rel_1df384.cpp.
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls and arguments;
// GC/2.7 rematerialises the string-table base where retail holds it in a
// callee-saved register (the fields-init class of rows).

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long u32;
typedef signed long s32;
typedef signed short s16;
typedef float f32;

struct Glob {
    u8 pad00[0x34];
    void* at34;
};

extern "C" {
void* fn_80056674(void* meta, s32 idx);
void fn_800566BC(void* meta, const char* name, int n);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, s32 idx);
s32 fn_80056B18(void* meta, const char* name);
void* fn_800575B0(void* p);
void fn_8006D7D4();
void fn_80045CE0();
void fn_80045A94(void* field, s32 value);
void fn_8003A1D4(void* field, f32 value);
void fn_80071A18(void* field, s32 value);
void fn_8001F2FC(void* field, s32 n);
void fn_80031D30(void* field, const char* name);
void fn_80069550(void* field, const char* name);
void fn_800AD3B4(void* field, f32* vec);
void fn_80056B24(void* callback);
void fn_1_1FC63C();
extern void* lbl_1_bss_5A928;
extern Glob* lbl_802329D0;
extern char lbl_1_data_2C8A0[];
extern f32 lbl_1_rodata_174F0;
extern void* lbl_1_bss_5A9D0;
extern void* lbl_1_bss_5A994;
extern void* lbl_80239760;
extern void* lbl_80239548;
extern void* lbl_80239418;
extern void* lbl_80239350;
extern void* lbl_80239300;
extern void* lbl_80239390;
extern void* lbl_80239438;
}

extern "C" void fn_1_1FC0E0() {
    void* meta = lbl_1_bss_5A928;
    char* base = lbl_1_data_2C8A0;
    s32 idx = fn_80056B18(meta, base);
    fn_800566BC(meta, base + 0x34, 0x1A);
    fn_80045A94(fn_80056674(meta, idx), -1);
    fn_8003A1D4(fn_80056674(meta, idx + 1), lbl_1_rodata_174F0);
    fn_8003A1D4(fn_80056674(meta, idx + 2), lbl_1_rodata_174F0);
    fn_8003A1D4(fn_80056674(meta, idx + 3), lbl_1_rodata_174F0);
    fn_8003A1D4(fn_80056674(meta, idx + 4), lbl_1_rodata_174F0);
    fn_8003A1D4(fn_80056674(meta, idx + 5), lbl_1_rodata_174F0);
    fn_8003A1D4(fn_80056674(meta, idx + 6), lbl_1_rodata_174F0);
    fn_8003A1D4(fn_80056674(meta, idx + 7), lbl_1_rodata_174F0);
    fn_8003A1D4(fn_80056674(meta, idx + 8), lbl_1_rodata_174F0);
    fn_8003A1D4(fn_80056674(meta, idx + 9), lbl_1_rodata_174F0);
    fn_8003A1D4(fn_80056674(meta, idx + 10), lbl_1_rodata_174F0);
    fn_8003A1D4(fn_80056674(meta, idx + 11), lbl_1_rodata_174F0);
    fn_8003A1D4(fn_80056674(meta, idx + 12), lbl_1_rodata_174F0);
    fn_8003A1D4(fn_80056674(meta, idx + 13), lbl_1_rodata_174F0);
    fn_8003A1D4(fn_80056674(meta, idx + 14), lbl_1_rodata_174F0);
    u8* fF = (u8*)fn_80056674(meta, idx + 0xF);
    *(u8*)(fF + 0x24) = 3;
    *(u8*)(fF + 0x26) = 0;
    u8* f10 = (u8*)fn_80056674(meta, idx + 0x10);
    if (lbl_1_bss_5A9D0 == 0)
        lbl_1_bss_5A9D0 = fn_800575B0(lbl_802329D0->at34);
    *(void**)(f10 + 0x38) = lbl_1_bss_5A9D0;
    *(u8*)(f10 + 0x34) = 1;
    *(u8*)(f10 + 0x26) = 0;
    u8* f11 = (u8*)fn_80056674(meta, idx + 0x11);
    if (lbl_1_bss_5A994 == 0)
        lbl_1_bss_5A994 = fn_800575B0(lbl_802329D0->at34);
    *(void**)(f11 + 0x38) = lbl_1_bss_5A994;
    *(u8*)(f11 + 0x34) = 1;
    *(u8*)(f11 + 0x26) = 0;
    u8* f12 = (u8*)fn_80056674(meta, idx + 0x12);
    if (lbl_80239760 == 0)
        lbl_80239760 = fn_800575B0(lbl_802329D0->at34);
    *(void**)(f12 + 0x38) = lbl_80239760;
    *(u8*)(f12 + 0x34) = 1;
    *(u8*)(f12 + 0x26) = 0;
    u8* f13 = (u8*)fn_80056674(meta, idx + 0x13);
    if (lbl_80239548 == 0)
        lbl_80239548 = fn_800575B0(lbl_802329D0->at34);
    *(void**)(f13 + 0x38) = lbl_80239548;
    *(u8*)(f13 + 0x34) = 1;
    *(u8*)(f13 + 0x26) = 0;
    u8* f14 = (u8*)fn_80056674(meta, idx + 0x14);
    if (lbl_80239418 == 0)
        lbl_80239418 = fn_800575B0(lbl_802329D0->at34);
    *(void**)(f14 + 0x38) = lbl_80239418;
    *(u8*)(f14 + 0x34) = 1;
    *(u8*)(f14 + 0x26) = 0;
    u8* f15 = (u8*)fn_80056674(meta, idx + 0x15);
    if (lbl_80239350 == 0)
        lbl_80239350 = fn_800575B0(lbl_802329D0->at34);
    *(void**)(f15 + 0x38) = lbl_80239350;
    *(u8*)(f15 + 0x34) = 1;
    *(u8*)(f15 + 0x26) = 0;
    u8* f16 = (u8*)fn_80056674(meta, idx + 0x16);
    if (lbl_80239300 == 0)
        lbl_80239300 = fn_800575B0(lbl_802329D0->at34);
    *(void**)(f16 + 0x38) = lbl_80239300;
    *(u8*)(f16 + 0x34) = 1;
    *(u8*)(f16 + 0x26) = 0;
    u8* f17 = (u8*)fn_80056674(meta, idx + 0x17);
    if (lbl_80239390 == 0)
        lbl_80239390 = fn_800575B0(lbl_802329D0->at34);
    *(void**)(f17 + 0x38) = lbl_80239390;
    *(u8*)(f17 + 0x34) = 1;
    *(u8*)(f17 + 0x26) = 0;
    u8* f18 = (u8*)fn_80056674(meta, idx + 0x18);
    if (lbl_80239438 == 0)
        lbl_80239438 = fn_800575B0(lbl_802329D0->at34);
    *(void**)(f18 + 0x38) = lbl_80239438;
    *(u8*)(f18 + 0x34) = 1;
    *(u8*)(f18 + 0x26) = 0;
    u8* f19 = (u8*)fn_80056674(meta, idx + 0x19);
    fn_8001F2FC(f19, 1);
    *(u8*)(f19 + 0x26) = 0;
    fn_80056738(meta, base + 0x264, base + 0x2CC, base + 0x334, idx);
    fn_80056B24((void*)fn_1_1FC63C);
}
