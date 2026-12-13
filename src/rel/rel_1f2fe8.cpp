// REL unit .text 0x1F2FE8 (+ fields in tu_1f2fe8): meta field setup (fn_1_X001F2FE8).
// Generated from the retail call sequence (fn_80056B18/fn_80056674 setters, lazy pooled
// values through fn_800575B0, fn_80056738 naming); body shape as in rel_1df384.cpp.
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls and arguments;
// GC/2.7 rematerialises the string-table base where retail holds it in a
// callee-saved register (the fields-init class of rows).

typedef unsigned char u8;
typedef unsigned short u16;
typedef signed long s32;

struct Glob {
    u8 pad00[0x34];
    void* at34;
};

extern "C" {
void fn_8001F2FC(void* field, s32 n);
void fn_8003A1D4(void* field, float value);
void fn_8003A334();
void* fn_80056674(void* meta, s32 idx);
void fn_800566BC(void* meta, const char* name, int n);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, s32 idx);
s32 fn_80056B18(void* meta, const char* name);
void fn_80071C74();
extern void* lbl_1_bss_599B8;
extern char lbl_1_data_2B810[];
extern void* lbl_80233D34;
extern void* lbl_80232FE4;
extern float lbl_1_rodata_17470;
extern float lbl_1_rodata_17474;
extern Glob* lbl_802329D0;
}

extern "C" void fn_1_X001F2FE8() {
    void* meta = lbl_1_bss_599B8;
    char* base = lbl_1_data_2B810;
    s32 idx = fn_80056B18(meta, base);
    fn_800566BC(meta, base + 32, 10);
    u8* f1 = (u8*)fn_80056674(meta, idx + 1);
    if (lbl_80233D34 == 0)
        fn_80071C74();
    *(void**)(f1 + 60) = lbl_80233D34;
    u8* f2 = (u8*)fn_80056674(meta, idx + 2);
    if (lbl_80232FE4 == 0)
        fn_8003A334();
    *(void**)(f2 + 60) = lbl_80232FE4;
    u8* f4 = (u8*)fn_80056674(meta, idx + 4);
    fn_8003A1D4(f4, lbl_1_rodata_17470);
    u8* f5 = (u8*)fn_80056674(meta, idx + 5);
    fn_8003A1D4(f5, lbl_1_rodata_17474);
    u8* f6 = (u8*)fn_80056674(meta, idx + 6);
    fn_8003A1D4(f6, lbl_1_rodata_17470);
    u8* f7 = (u8*)fn_80056674(meta, idx + 7);
    fn_8003A1D4(f7, lbl_1_rodata_17470);
    *(u8*)(f7 + 38) = 0;
    u8* f8 = (u8*)fn_80056674(meta, idx + 8);
    *(u16*)(f8 + 20) = 128;
    *(u8*)(f8 + 38) = 0;
    u8* f9 = (u8*)fn_80056674(meta, idx + 9);
    fn_8001F2FC(f9, 1);
    fn_80056738(meta, base + 208, base + 248, base + 288, idx);
}
