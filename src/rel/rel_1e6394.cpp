// REL unit .text 0x1E6394 (+ fields in tu_1e6394): meta field setup (fn_1_1E6394).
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
void fn_1_1E5778();
void fn_1_1E5B9C();
extern void* lbl_1_bss_5664C;
extern char lbl_1_data_29C18[];
extern char lbl_1_bss_565DC[];
extern void* lbl_80239590;
extern void* lbl_802395D0;
extern void* lbl_802396C8;
extern void* lbl_80239760;
extern void* lbl_80239548;
extern void* lbl_80239410;
extern void* lbl_80239350;
extern void* lbl_80239300;
extern void* lbl_802393E0;
extern void* lbl_80239380;
extern void* lbl_80239390;
extern void* lbl_802393A8;
extern void* lbl_1_bss_566A4;
extern void* lbl_1_bss_5668C;
extern Glob* lbl_802329D0;
}

extern "C" void fn_1_1E6394() {
    void* meta = lbl_1_bss_5664C;
    char* base = lbl_1_data_29C18;
    s32 idx = fn_80056B18(meta, base);
    fn_800566BC(meta, base + 592, 15);
    u8* f0 = (u8*)fn_80056674(meta, idx);
    if (lbl_80239590 == 0)
        lbl_80239590 = fn_800575B0(lbl_802329D0->at34);
    *(void**)(f0 + 56) = lbl_80239590;
    *(u8*)(f0 + 52) = 1;
    *(u8*)(f0 + 38) = 0;
    u8* f1 = (u8*)fn_80056674(meta, idx + 1);
    if (lbl_802395D0 == 0)
        lbl_802395D0 = fn_800575B0(lbl_802329D0->at34);
    *(void**)(f1 + 56) = lbl_802395D0;
    *(u8*)(f1 + 52) = 1;
    *(u8*)(f1 + 38) = 0;
    u8* f2 = (u8*)fn_80056674(meta, idx + 2);
    if (lbl_802396C8 == 0)
        lbl_802396C8 = fn_800575B0(lbl_802329D0->at34);
    *(void**)(f2 + 56) = lbl_802396C8;
    *(u8*)(f2 + 52) = 1;
    *(u8*)(f2 + 38) = 0;
    u8* f3 = (u8*)fn_80056674(meta, idx + 3);
    if (lbl_80239760 == 0)
        lbl_80239760 = fn_800575B0(lbl_802329D0->at34);
    *(void**)(f3 + 56) = lbl_80239760;
    *(u8*)(f3 + 52) = 1;
    *(u8*)(f3 + 38) = 0;
    u8* f4 = (u8*)fn_80056674(meta, idx + 4);
    if (lbl_80239548 == 0)
        lbl_80239548 = fn_800575B0(lbl_802329D0->at34);
    *(void**)(f4 + 56) = lbl_80239548;
    *(u8*)(f4 + 52) = 1;
    *(u8*)(f4 + 38) = 0;
    u8* f5 = (u8*)fn_80056674(meta, idx + 5);
    if (lbl_80239410 == 0)
        lbl_80239410 = fn_800575B0(lbl_802329D0->at34);
    *(void**)(f5 + 56) = lbl_80239410;
    *(u8*)(f5 + 52) = 1;
    *(u8*)(f5 + 38) = 0;
    u8* f6 = (u8*)fn_80056674(meta, idx + 6);
    if (lbl_80239350 == 0)
        lbl_80239350 = fn_800575B0(lbl_802329D0->at34);
    *(void**)(f6 + 56) = lbl_80239350;
    *(u8*)(f6 + 52) = 1;
    *(u8*)(f6 + 38) = 0;
    u8* f7 = (u8*)fn_80056674(meta, idx + 7);
    if (lbl_80239300 == 0)
        lbl_80239300 = fn_800575B0(lbl_802329D0->at34);
    *(void**)(f7 + 56) = lbl_80239300;
    *(u8*)(f7 + 52) = 1;
    *(u8*)(f7 + 38) = 0;
    u8* f8 = (u8*)fn_80056674(meta, idx + 8);
    if (lbl_802393E0 == 0)
        lbl_802393E0 = fn_800575B0(lbl_802329D0->at34);
    *(void**)(f8 + 56) = lbl_802393E0;
    *(u8*)(f8 + 52) = 1;
    *(u8*)(f8 + 38) = 0;
    u8* f9 = (u8*)fn_80056674(meta, idx + 9);
    if (lbl_80239380 == 0)
        lbl_80239380 = fn_800575B0(lbl_802329D0->at34);
    *(void**)(f9 + 56) = lbl_80239380;
    *(u8*)(f9 + 52) = 1;
    *(u8*)(f9 + 38) = 0;
    u8* fA = (u8*)fn_80056674(meta, idx + 10);
    if (lbl_80239390 == 0)
        lbl_80239390 = fn_800575B0(lbl_802329D0->at34);
    *(void**)(fA + 56) = lbl_80239390;
    *(u8*)(fA + 52) = 1;
    *(u8*)(fA + 38) = 0;
    u8* fB = (u8*)fn_80056674(meta, idx + 11);
    if (lbl_802393A8 == 0)
        lbl_802393A8 = fn_800575B0(lbl_802329D0->at34);
    *(void**)(fB + 56) = lbl_802393A8;
    *(u8*)(fB + 52) = 1;
    *(u8*)(fB + 38) = 0;
    u8* fC = (u8*)fn_80056674(meta, idx + 12);
    if (lbl_1_bss_566A4 == 0)
        lbl_1_bss_566A4 = fn_800575B0(lbl_802329D0->at34);
    *(void**)(fC + 56) = lbl_1_bss_566A4;
    *(s32*)(fC + 64) = 4;
    *(u8*)(fC + 52) = 1;
    *(u8*)(fC + 38) = 0;
    u8* fD = (u8*)fn_80056674(meta, idx + 13);
    if (lbl_1_bss_5668C == 0)
        lbl_1_bss_5668C = fn_800575B0(lbl_802329D0->at34);
    *(void**)(fD + 56) = lbl_1_bss_5668C;
    *(u8*)(fD + 52) = 1;
    *(u8*)(fD + 38) = 0;
    u8* fE = (u8*)fn_80056674(meta, idx + 14);
    if (lbl_1_bss_5668C == 0)
        lbl_1_bss_5668C = fn_800575B0(lbl_802329D0->at34);
    *(void**)(fE + 56) = lbl_1_bss_5668C;
    *(u8*)(fE + 52) = 1;
    *(u8*)(fE + 38) = 0;
    fn_80056738(meta, base + 920, base + 980, base + 1040, idx);
    *(void**)((char*)meta + 64) = (void*)fn_1_1E5778;
}
