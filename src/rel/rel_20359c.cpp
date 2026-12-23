// REL unit .text 0x20359C (fn_1_20359C): meta field setup.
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
extern void* lbl_1_bss_5BD9C;
extern Glob* lbl_802329D0;
extern char lbl_1_data_2D780[];
extern void* lbl_80233B44;
extern void* lbl_1_bss_59E04;
extern void* lbl_802396C8;
extern f32 lbl_1_rodata_17608;
extern f32 lbl_1_rodata_1760C;
extern f32 lbl_1_rodata_17610;
}

extern "C" void fn_1_20359C() {
    void* meta = lbl_1_bss_5BD9C;
    char* base = lbl_1_data_2D780;
    s32 idx = fn_80056B18(meta, base);
    fn_800566BC(meta, base + 0x40, 0x16);
    u8* f2 = (u8*)fn_80056674(meta, idx + 2);
    if (lbl_80233B44 == 0)
        fn_8006D7D4();
    *(void**)(f2 + 0x3C) = lbl_80233B44;
    u8* f3 = (u8*)fn_80056674(meta, idx + 3);
    *(u16*)(f3 + 0x14) = 4;
    *(u8*)(f3 + 0x26) = 0;
    fn_80045A94(fn_80056674(meta, idx + 4), -1);
    u8* f5 = (u8*)fn_80056674(meta, idx + 5);
    if (lbl_1_bss_59E04 == 0)
        lbl_1_bss_59E04 = fn_800575B0(lbl_802329D0->at34);
    *(void**)(f5 + 0x38) = lbl_1_bss_59E04;
    *(u8*)(f5 + 0x3C) = 0;
    u8* f6 = (u8*)fn_80056674(meta, idx + 6);
    *(u16*)(f6 + 0x14) = 8;
    *(u8*)(f6 + 0x26) = 0;
    u8* f7 = (u8*)fn_80056674(meta, idx + 7);
    *(u16*)(f7 + 0x14) = 8;
    *(u8*)(f7 + 0x26) = 0;
    fn_8003A1D4(fn_80056674(meta, idx + 8), lbl_1_rodata_17608);
    u8* fB = (u8*)fn_80056674(meta, idx + 0xB);
    fn_8003A1D4(fB, lbl_1_rodata_1760C);
    *(u8*)(fB + 0x26) = 0;
    u8* fC = (u8*)fn_80056674(meta, idx + 0xC);
    fn_8003A1D4(fC, lbl_1_rodata_1760C);
    *(u8*)(fC + 0x26) = 0;
    u8* fD = (u8*)fn_80056674(meta, idx + 0xD);
    *(u16*)(fD + 0x14) = 0xA4;
    u8* fE = (u8*)fn_80056674(meta, idx + 0xE);
    fn_8003A1D4(fE, lbl_1_rodata_17610);
    *(u8*)(fE + 0x26) = 0;
    fn_80045A94(fn_80056674(meta, idx + 0xF), 1);
    u8* f10 = (u8*)fn_80056674(meta, idx + 0x10);
    if (lbl_802396C8 == 0)
        lbl_802396C8 = fn_800575B0(lbl_802329D0->at34);
    *(void**)(f10 + 0x38) = lbl_802396C8;
    fn_80071A18(fn_80056674(meta, idx + 0x11), 0xFFFFFF);
    u8* f12 = (u8*)fn_80056674(meta, idx + 0x12);
    *(u8*)(f12 + 0x26) = 0;
    u8* f13 = (u8*)fn_80056674(meta, idx + 0x13);
    fn_80045A94(f13, -1);
    *(u8*)(f13 + 0x26) = 0;
    u8* f14 = (u8*)fn_80056674(meta, idx + 0x14);
    fn_80045A94(f14, -1);
    *(u8*)(f14 + 0x26) = 0;
    u8* f15 = (u8*)fn_80056674(meta, idx + 0x15);
    *(u8*)(f15 + 0x26) = 0;
    fn_80056738(meta, base + 0x1A0, base + 0x1F8, base + 0x250, idx);
}
