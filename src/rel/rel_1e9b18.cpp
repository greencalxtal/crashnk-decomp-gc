// REL unit .text 0x1E9B18 (+ fields in tu_1e9b18): meta field setup (fn_1_1E9B18).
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
void* fn_80056674(void* meta, s32 idx);
void fn_800566BC(void* meta, const char* name, int n);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, s32 idx);
s32 fn_80056B18(void* meta, const char* name);
void* fn_800575B0(void* p);
extern void* lbl_1_bss_58E70;
extern char lbl_1_data_2A5F0[];
extern void* lbl_1_bss_58E94;
extern void* lbl_1_bss_58F1C;
extern void* lbl_1_bss_58F88;
extern Glob* lbl_802329D0;
}

extern "C" void fn_1_1E9B18() {
    void* meta = lbl_1_bss_58E70;
    char* base = lbl_1_data_2A5F0;
    s32 idx = fn_80056B18(meta, base);
    fn_800566BC(meta, base + 32, 3);
    u8* f0 = (u8*)fn_80056674(meta, idx);
    if (lbl_1_bss_58E94 == 0)
        lbl_1_bss_58E94 = fn_800575B0(lbl_802329D0->at34);
    *(void**)(f0 + 56) = lbl_1_bss_58E94;
    *(u8*)(f0 + 52) = 1;
    u8* f1 = (u8*)fn_80056674(meta, idx + 1);
    if (lbl_1_bss_58F1C == 0)
        lbl_1_bss_58F1C = fn_800575B0(lbl_802329D0->at34);
    *(void**)(f1 + 56) = lbl_1_bss_58F1C;
    *(u8*)(f1 + 52) = 1;
    u8* f2 = (u8*)fn_80056674(meta, idx + 2);
    if (lbl_1_bss_58F88 == 0)
        lbl_1_bss_58F88 = fn_800575B0(lbl_802329D0->at34);
    *(void**)(f2 + 56) = lbl_1_bss_58F88;
    *(u8*)(f2 + 52) = 1;
    fn_80056738(meta, base + 108, base + 120, base + 132, idx);
}
