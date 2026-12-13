// REL unit .text 0x1EB724 (+ fields in tu_1eb724): meta field setup (fn_1_1EB724).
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
extern void* lbl_1_bss_58F1C;
extern char lbl_1_data_2A5F0[];
extern void* lbl_1_bss_58EE4;
extern void* lbl_802408D8;
extern Glob* lbl_802329D0;
}

extern "C" void fn_1_1EB724() {
    void* meta = lbl_1_bss_58F1C;
    char* base = lbl_1_data_2A5F0;
    s32 idx = fn_80056B18(meta, base);
    fn_800566BC(meta, base + 1280, 2);
    u8* f0 = (u8*)fn_80056674(meta, idx);
    if (lbl_1_bss_58EE4 == 0)
        lbl_1_bss_58EE4 = fn_800575B0(lbl_802329D0->at34);
    *(void**)(f0 + 56) = lbl_1_bss_58EE4;
    *(u8*)(f0 + 52) = 1;
    *(u8*)(f0 + 38) = 0;
    u8* f1 = (u8*)fn_80056674(meta, idx + 1);
    if (lbl_802408D8 == 0)
        lbl_802408D8 = fn_800575B0(lbl_802329D0->at34);
    *(void**)(f1 + 56) = lbl_802408D8;
    *(u8*)(f1 + 52) = 1;
    fn_80056738(meta, base + 1316, base + 1324, base + 1332, idx);
}
