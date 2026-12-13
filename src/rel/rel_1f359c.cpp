// REL unit .text 0x1F359C (+ fields in tu_1f359c): meta field setup (fn_1_X001F359C).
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
void fn_8003A1D4(void* field, float value);
void* fn_80056674(void* meta, s32 idx);
void fn_800566BC(void* meta, const char* name, int n);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, s32 idx);
s32 fn_80056B18(void* meta, const char* name);
void* fn_800575B0(void* p);
void fn_8005DE90();
void fn_800AF074();
extern void* lbl_1_bss_599F0;
extern char lbl_1_data_2B810[];
extern void* lbl_80233854;
extern void* lbl_80239BEC;
extern void* lbl_1_bss_599B8;
extern float lbl_1_rodata_17478;
extern float lbl_1_rodata_17470;
extern Glob* lbl_802329D0;
}

extern "C" void fn_1_X001F359C() {
    void* meta = lbl_1_bss_599F0;
    char* base = lbl_1_data_2B810;
    s32 idx = fn_80056B18(meta, base);
    fn_800566BC(meta, base + 356, 10);
    u8* f0 = (u8*)fn_80056674(meta, idx);
    fn_8003A1D4(f0, lbl_1_rodata_17478);
    u8* f2 = (u8*)fn_80056674(meta, idx + 2);
    fn_8003A1D4(f2, lbl_1_rodata_17470);
    u8* f3 = (u8*)fn_80056674(meta, idx + 3);
    if (lbl_80233854 == 0)
        fn_8005DE90();
    *(void**)(f3 + 60) = lbl_80233854;
    u8* f5 = (u8*)fn_80056674(meta, idx + 5);
    if (lbl_80239BEC == 0)
        fn_800AF074();
    *(void**)(f5 + 60) = lbl_80239BEC;
    u8* f6 = (u8*)fn_80056674(meta, idx + 6);
    *(u16*)(f6 + 20) = 60;
    u8* f7 = (u8*)fn_80056674(meta, idx + 7);
    if (lbl_1_bss_599B8 == 0)
        lbl_1_bss_599B8 = fn_800575B0(lbl_802329D0->at34);
    *(void**)(f7 + 56) = lbl_1_bss_599B8;
    u8* f8 = (u8*)fn_80056674(meta, idx + 8);
    *(u16*)(f8 + 20) = 28;
    u8* f9 = (u8*)fn_80056674(meta, idx + 9);
    if (lbl_1_bss_599B8 == 0)
        lbl_1_bss_599B8 = fn_800575B0(lbl_802329D0->at34);
    *(void**)(f9 + 56) = lbl_1_bss_599B8;
    fn_80056738(meta, base + 520, base + 560, base + 600, idx);
}
