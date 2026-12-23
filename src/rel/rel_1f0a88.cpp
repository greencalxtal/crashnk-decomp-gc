// REL unit .text 0x1F0A88 (+ fields in tu_1f0a88): meta field setup (fn_1_1F0A88).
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
void fn_80071A18(void* field, s32 value);
extern void* lbl_1_bss_59324;
extern char lbl_1_data_2B528[];
extern void* lbl_1_bss_592F8;
extern float lbl_1_rodata_17410;
extern Glob* lbl_802329D0;
}

extern "C" void fn_1_1F0A88() {
    void* meta = lbl_1_bss_59324;
    char* base = lbl_1_data_2B528;
    s32 idx = fn_80056B18(meta, base);
    fn_800566BC(meta, base + 244, 5);
    u8* f1 = (u8*)fn_80056674(meta, idx + 1);
    if (lbl_1_bss_592F8 == 0)
        lbl_1_bss_592F8 = fn_800575B0(lbl_802329D0->at34);
    *(void**)(f1 + 56) = lbl_1_bss_592F8;
    *(s32*)(f1 + 64) = 2;
    *(u8*)(f1 + 60) = 0;
    u8* f2 = (u8*)fn_80056674(meta, idx + 2);
    fn_8003A1D4(f2, lbl_1_rodata_17410);
    *(u8*)(f2 + 38) = 0;
    u8* f3 = (u8*)fn_80056674(meta, idx + 3);
    fn_80071A18(f3, 1);
    *(u8*)(f3 + 38) = 0;
    u8* f4 = (u8*)fn_80056674(meta, idx + 4);
    *(u16*)(f4 + 20) = 160;
    *(u8*)(f4 + 38) = 0;
    fn_80056738(meta, base + 316, base + 336, base + 356, idx);
}
