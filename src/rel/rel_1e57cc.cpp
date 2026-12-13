// REL unit .text 0x1E57CC (+ fields in tu_1e57cc): meta field setup (fn_1_1E57CC).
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
void* fn_80056674(void* meta, s32 idx);
void fn_800566BC(void* meta, const char* name, int n);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, s32 idx);
s32 fn_80056B18(void* meta, const char* name);
void* fn_800575B0(void* p);
void fn_1_1E5B9C();
extern void* lbl_1_bss_565DC;
extern char lbl_1_data_29C18[];
extern void* lbl_802408A8;
extern void* lbl_80239490;
extern void* lbl_8023ADA8;
extern void* lbl_80239358;
extern void* lbl_80239598;
extern void* lbl_80240A88;
extern void* lbl_8023ECA0;
extern Glob* lbl_802329D0;
}

extern "C" void fn_1_1E57CC() {
    void* meta = lbl_1_bss_565DC;
    char* base = lbl_1_data_29C18;
    s32 idx = fn_80056B18(meta, base);
    fn_800566BC(meta, base + 52, 15);
    u8* f0 = (u8*)fn_80056674(meta, idx);
    fn_8001F2FC(f0, 1);
    *(u8*)(f0 + 38) = 0;
    u8* f1 = (u8*)fn_80056674(meta, idx + 1);
    *(u8*)(f1 + 38) = 0;
    u8* f2 = (u8*)fn_80056674(meta, idx + 2);
    *(u8*)(f2 + 38) = 0;
    u8* f3 = (u8*)fn_80056674(meta, idx + 3);
    *(s32*)(f3 + 52) = 4;
    *(u8*)(f3 + 38) = 0;
    u8* f4 = (u8*)fn_80056674(meta, idx + 4);
    if (lbl_802408A8 == 0)
        lbl_802408A8 = fn_800575B0(lbl_802329D0->at34);
    *(void**)(f4 + 56) = lbl_802408A8;
    *(s32*)(f4 + 64) = 4;
    *(u8*)(f4 + 52) = 1;
    *(u8*)(f4 + 38) = 0;
    u8* f5 = (u8*)fn_80056674(meta, idx + 5);
    if (lbl_80239490 == 0)
        lbl_80239490 = fn_800575B0(lbl_802329D0->at34);
    *(void**)(f5 + 56) = lbl_80239490;
    *(s32*)(f5 + 64) = 4;
    *(u8*)(f5 + 52) = 1;
    *(u8*)(f5 + 38) = 0;
    u8* f6 = (u8*)fn_80056674(meta, idx + 6);
    if (lbl_8023ADA8 == 0)
        lbl_8023ADA8 = fn_800575B0(lbl_802329D0->at34);
    *(void**)(f6 + 56) = lbl_8023ADA8;
    *(s32*)(f6 + 64) = 4;
    *(u8*)(f6 + 52) = 1;
    *(u8*)(f6 + 38) = 0;
    u8* f7 = (u8*)fn_80056674(meta, idx + 7);
    if (lbl_80239358 == 0)
        lbl_80239358 = fn_800575B0(lbl_802329D0->at34);
    *(void**)(f7 + 56) = lbl_80239358;
    *(u8*)(f7 + 52) = 1;
    *(u8*)(f7 + 38) = 0;
    u8* f8 = (u8*)fn_80056674(meta, idx + 8);
    *(u8*)(f8 + 38) = 0;
    u8* f9 = (u8*)fn_80056674(meta, idx + 9);
    if (lbl_80239598 == 0)
        lbl_80239598 = fn_800575B0(lbl_802329D0->at34);
    *(void**)(f9 + 56) = lbl_80239598;
    *(u8*)(f9 + 52) = 1;
    *(u8*)(f9 + 38) = 0;
    u8* fA = (u8*)fn_80056674(meta, idx + 10);
    if (lbl_80240A88 == 0)
        lbl_80240A88 = fn_800575B0(lbl_802329D0->at34);
    *(void**)(fA + 56) = lbl_80240A88;
    *(u8*)(fA + 52) = 1;
    *(u8*)(fA + 38) = 0;
    u8* fB = (u8*)fn_80056674(meta, idx + 11);
    if (lbl_8023ECA0 == 0)
        lbl_8023ECA0 = fn_800575B0(lbl_802329D0->at34);
    *(void**)(fB + 56) = lbl_8023ECA0;
    *(u8*)(fB + 52) = 1;
    *(u8*)(fB + 38) = 0;
    u8* fC = (u8*)fn_80056674(meta, idx + 12);
    *(u8*)(fC + 38) = 0;
    u8* fD = (u8*)fn_80056674(meta, idx + 13);
    *(u8*)(fD + 38) = 0;
    u8* fE = (u8*)fn_80056674(meta, idx + 14);
    fn_8001F2FC(fE, 1);
    *(u8*)(fE + 38) = 0;
    fn_80056738(meta, base + 332, base + 392, base + 452, idx);
    *(void**)((char*)meta + 60) = (void*)fn_1_1E5B9C;
}
