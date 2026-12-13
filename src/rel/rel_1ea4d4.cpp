// REL unit .text 0x1EA4D4 (+ fields in tu_1ea4d4): meta field setup (fn_1_1EA4D4).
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
void fn_80069550(void* field, const char* name);
extern void* lbl_1_bss_58E94;
extern char lbl_1_data_2A5F0[];
extern void* lbl_802397F0;
extern void* lbl_802392C8;
extern Glob* lbl_802329D0;
}

extern "C" void fn_1_1EA4D4() {
    void* meta = lbl_1_bss_58E94;
    char* base = lbl_1_data_2A5F0;
    s32 idx = fn_80056B18(meta, base);
    fn_800566BC(meta, base + 196, 12);
    u8* f1 = (u8*)fn_80056674(meta, idx + 1);
    if (lbl_802397F0 == 0)
        lbl_802397F0 = fn_800575B0(lbl_802329D0->at34);
    *(void**)(f1 + 56) = lbl_802397F0;
    *(s32*)(f1 + 64) = 4;
    u8* f2 = (u8*)fn_80056674(meta, idx + 2);
    *(s32*)(f2 + 52) = 4;
    u8* f3 = (u8*)fn_80056674(meta, idx + 3);
    *(s32*)(f3 + 52) = 4;
    u8* f4 = (u8*)fn_80056674(meta, idx + 4);
    if (lbl_802392C8 == 0)
        lbl_802392C8 = fn_800575B0(lbl_802329D0->at34);
    *(void**)(f4 + 56) = lbl_802392C8;
    *(s32*)(f4 + 64) = 4;
    u8* f5 = (u8*)fn_80056674(meta, idx + 5);
    if (lbl_802392C8 == 0)
        lbl_802392C8 = fn_800575B0(lbl_802329D0->at34);
    *(void**)(f5 + 56) = lbl_802392C8;
    *(s32*)(f5 + 64) = 4;
    u8* f7 = (u8*)fn_80056674(meta, idx + 7);
    fn_80069550(f7, base + 604);
    u8* f8 = (u8*)fn_80056674(meta, idx + 8);
    fn_80069550(f8, base + 612);
    u8* f9 = (u8*)fn_80056674(meta, idx + 9);
    fn_80069550(f9, base + 620);
    u8* fA = (u8*)fn_80056674(meta, idx + 10);
    fn_80069550(fA, base + 632);
    u8* fB = (u8*)fn_80056674(meta, idx + 11);
    *(u8*)(fB + 38) = 0;
    fn_80056738(meta, base + 460, base + 508, base + 556, idx);
}
