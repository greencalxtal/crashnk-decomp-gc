// REL unit .text 0x206F2C (fn_1_206F2C): meta field setup.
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
extern void* lbl_1_bss_5C208;
extern Glob* lbl_802329D0;
extern char lbl_1_data_2DD38[];
extern void* lbl_1_bss_5C1C0;
extern void* lbl_1_bss_5C230;
extern f32 lbl_1_rodata_1765C;
extern f32 lbl_1_rodata_17660;
}

extern "C" void fn_1_206F2C() {
    void* meta = lbl_1_bss_5C208;
    char* base = lbl_1_data_2DD38;
    s32 idx = fn_80056B18(meta, base);
    fn_800566BC(meta, base + 0x200, 9);
    u8* f1 = (u8*)fn_80056674(meta, idx + 1);
    if (lbl_1_bss_5C1C0 == 0)
        lbl_1_bss_5C1C0 = fn_800575B0(lbl_802329D0->at34);
    *(void**)(f1 + 0x38) = lbl_1_bss_5C1C0;
    *(u8*)(f1 + 0x3C) = 0;
    u8* f2 = (u8*)fn_80056674(meta, idx + 2);
    if (lbl_1_bss_5C230 == 0)
        lbl_1_bss_5C230 = fn_800575B0(lbl_802329D0->at34);
    *(void**)(f2 + 0x38) = lbl_1_bss_5C230;
    *(u8*)(f2 + 0x3C) = 0;
    u8* f4 = (u8*)fn_80056674(meta, idx + 4);
    fn_8003A1D4(f4, lbl_1_rodata_1765C);
    *(u8*)(f4 + 0x26) = 0;
    u8* f5 = (u8*)fn_80056674(meta, idx + 5);
    fn_8003A1D4(f5, lbl_1_rodata_1765C);
    *(u8*)(f5 + 0x26) = 0;
    u8* f8 = (u8*)fn_80056674(meta, idx + 8);
    fn_8003A1D4(f8, lbl_1_rodata_17660);
    *(u8*)(f8 + 0x26) = 0;
    fn_80056738(meta, base + 0x274, base + 0x298, base + 0x2BC, idx);
}
