// REL unit .text 0x1F3A5C (+ fields in tu_1f3a5c): meta field setup (fn_1_X001F3A5C).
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
void* fn_80056674(void* meta, s32 idx);
void fn_800566BC(void* meta, const char* name, int n);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, s32 idx);
s32 fn_80056B18(void* meta, const char* name);
void* fn_800575B0(void* p);
extern u8 lbl_1_bss_59828[];
extern char lbl_1_data_2B810[];
extern void* lbl_1_bss_59A44;
extern float lbl_1_rodata_17470;
extern Glob* lbl_802329D0;
}

extern "C" void fn_1_X001F3A5C() {
    void* meta = *(void**)(lbl_1_bss_59828 + 500);
    char* base = lbl_1_data_2B810;
    s32 idx = fn_80056B18(meta, base);
    fn_800566BC(meta, base + 668, 9);
    u8* f0 = (u8*)fn_80056674(meta, idx);
    fn_8003A1D4(f0, lbl_1_rodata_17470);
    u8* f1 = (u8*)fn_80056674(meta, idx + 1);
    if (lbl_1_bss_59A44 == 0)
        lbl_1_bss_59A44 = fn_800575B0(lbl_802329D0->at34);
    *(void**)(f1 + 56) = lbl_1_bss_59A44;
    u8* f2 = (u8*)fn_80056674(meta, idx + 2);
    if (*(void**)(lbl_1_bss_59828 + 456) == 0)
        *(void**)(lbl_1_bss_59828 + 456) = fn_800575B0(lbl_802329D0->at34);
    *(void**)(f2 + 56) = *(void**)(lbl_1_bss_59828 + 456);
    *(u8*)(f2 + 60) = 0;
    u8* f3 = (u8*)fn_80056674(meta, idx + 3);
    if (*(void**)(lbl_1_bss_59828 + 400) == 0)
        *(void**)(lbl_1_bss_59828 + 400) = fn_800575B0(lbl_802329D0->at34);
    *(void**)(f3 + 56) = *(void**)(lbl_1_bss_59828 + 400);
    *(u8*)(f3 + 60) = 0;
    u8* f7 = (u8*)fn_80056674(meta, idx + 7);
    fn_8001F2FC(f7, 1);
    u8* f8 = (u8*)fn_80056674(meta, idx + 8);
    *(u16*)(f8 + 20) = 4;
    fn_80056738(meta, base + 820, base + 856, base + 892, idx);
}
