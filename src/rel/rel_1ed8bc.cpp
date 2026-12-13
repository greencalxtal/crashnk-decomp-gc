// REL unit .text 0x1ED8BC (+ fields in tu_1ed8bc): meta field setup (fn_1_1ED8BC).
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
void fn_80045A94(void* field, s32 value);
void* fn_80056674(void* meta, s32 idx);
void fn_800566BC(void* meta, const char* name, int n);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, s32 idx);
s32 fn_80056B18(void* meta, const char* name);
void* fn_800575B0(void* p);
extern void* lbl_1_bss_58FA4;
extern char lbl_1_data_2A5F0[];
extern void* lbl_80240A60;
extern Glob* lbl_802329D0;
}

extern "C" void fn_1_1ED8BC() {
    void* meta = lbl_1_bss_58FA4;
    char* base = lbl_1_data_2A5F0;
    s32 idx = fn_80056B18(meta, base);
    fn_800566BC(meta, base + 2032, 3);
    u8* f0 = (u8*)fn_80056674(meta, idx);
    if (lbl_80240A60 == 0)
        lbl_80240A60 = fn_800575B0(lbl_802329D0->at34);
    *(void**)(f0 + 56) = lbl_80240A60;
    u8* f1 = (u8*)fn_80056674(meta, idx + 1);
    if (lbl_80240A60 == 0)
        lbl_80240A60 = fn_800575B0(lbl_802329D0->at34);
    *(void**)(f1 + 56) = lbl_80240A60;
    *(s32*)(f1 + 64) = 4;
    u8* f2 = (u8*)fn_80056674(meta, idx + 2);
    fn_80045A94(f2, -1);
    fn_80056738(meta, base + 2080, base + 2092, base + 2104, idx);
}
