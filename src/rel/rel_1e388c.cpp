// REL unit .text 0x1E388C (+ fields in tu_1e388c): meta field setup (fn_1_1E388C).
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
void fn_8006D7D4();
extern void* lbl_1_bss_55908;
extern char lbl_1_data_292E0[];
extern void* lbl_80233B44;
extern Glob* lbl_802329D0;
}

extern "C" void fn_1_1E388C() {
    void* meta = lbl_1_bss_55908;
    char* base = lbl_1_data_292E0;
    s32 idx = fn_80056B18(meta, base);
    fn_800566BC(meta, base + 1048, 2);
    u8* f0 = (u8*)fn_80056674(meta, idx);
    if (lbl_80233B44 == 0)
        fn_8006D7D4();
    *(void**)(f0 + 60) = lbl_80233B44;
    *(s32*)(f0 + 56) = 32;
    *(u8*)(f0 + 36) = 3;
    u8* f1 = (u8*)fn_80056674(meta, idx + 1);
    *(u16*)(f1 + 20) = 8;
    fn_80056738(meta, base + 1080, base + 1088, base + 1096, idx);
}
