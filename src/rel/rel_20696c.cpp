// REL unit .text 0x20696C (fn_1_20696C): meta field setup.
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
extern void* lbl_1_bss_5C1C0;
extern Glob* lbl_802329D0;
extern char lbl_1_data_2DD38[];
extern void* lbl_1_bss_59E04;
extern void* lbl_80233B44;
extern f32 lbl_1_rodata_17658;
extern f32 lbl_1_rodata_1765C;
extern f32 lbl_1_rodata_17660;
}

extern "C" void fn_1_20696C() {
    void* meta = lbl_1_bss_5C1C0;
    char* base = lbl_1_data_2DD38;
    s32 idx = fn_80056B18(meta, base);
    fn_800566BC(meta, base + 0x18, 0x11);
    u8* f1 = (u8*)fn_80056674(meta, idx + 1);
    if (lbl_1_bss_59E04 == 0)
        lbl_1_bss_59E04 = fn_800575B0(lbl_802329D0->at34);
    *(void**)(f1 + 0x38) = lbl_1_bss_59E04;
    *(u8*)(f1 + 0x3C) = 0;
    u8* f2 = (u8*)fn_80056674(meta, idx + 2);
    *(u16*)(f2 + 0x14) = 8;
    *(u8*)(f2 + 0x26) = 0;
    u8* f3 = (u8*)fn_80056674(meta, idx + 3);
    *(u16*)(f3 + 0x14) = 8;
    *(u8*)(f3 + 0x26) = 0;
    u8* f5 = (u8*)fn_80056674(meta, idx + 5);
    *(u16*)(f5 + 0x14) = 0x48;
    u8* f6 = (u8*)fn_80056674(meta, idx + 6);
    if (lbl_80233B44 == 0)
        fn_8006D7D4();
    *(void**)(f6 + 0x3C) = lbl_80233B44;
    fn_80045A94(fn_80056674(meta, idx + 7), -1);
    u8* f9 = (u8*)fn_80056674(meta, idx + 9);
    *(u16*)(f9 + 0x14) = 4;
    *(u8*)(f9 + 0x26) = 0;
    *(u8*)(f9 + 0x28) = 4;
    u8* fB = (u8*)fn_80056674(meta, idx + 0xB);
    if (lbl_80233B44 == 0)
        fn_8006D7D4();
    *(void**)(fB + 0x3C) = lbl_80233B44;
    fn_8003A1D4(fn_80056674(meta, idx + 0xC), lbl_1_rodata_17658);
    u8* fF = (u8*)fn_80056674(meta, idx + 0xF);
    fn_8003A1D4(fF, lbl_1_rodata_1765C);
    *(u8*)(fF + 0x26) = 0;
    u8* f10 = (u8*)fn_80056674(meta, idx + 0x10);
    fn_8003A1D4(f10, lbl_1_rodata_17660);
    *(u8*)(f10 + 0x26) = 0;
    fn_80056738(meta, base + 0x11C, base + 0x160, base + 0x1A4, idx);
}
