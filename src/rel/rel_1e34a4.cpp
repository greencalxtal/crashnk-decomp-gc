// REL unit .text 0x1E34A4 (+ fields in tu_1e34a4): meta field setup (fn_1_1E34A4).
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
void fn_80045A94(void* field, s32 value);
void* fn_80056674(void* meta, s32 idx);
void fn_800566BC(void* meta, const char* name, int n);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, s32 idx);
s32 fn_80056B18(void* meta, const char* name);
void* fn_800575B0(void* p);
extern void* lbl_1_bss_558F4;
extern char lbl_1_data_292E0[];
extern void* lbl_8023EBE8;
extern void* lbl_802396C8;
extern Glob* lbl_802329D0;
}

extern "C" void fn_1_1E34A4() {
    void* meta = lbl_1_bss_558F4;
    char* base = lbl_1_data_292E0;
    s32 idx = fn_80056B18(meta, base);
    fn_800566BC(meta, base + 912, 4);
    u8* f0 = (u8*)fn_80056674(meta, idx);
    fn_80045A94(f0, -1);
    u8* f1 = (u8*)fn_80056674(meta, idx + 1);
    fn_8001F2FC(f1, 1);
    u8* f2 = (u8*)fn_80056674(meta, idx + 2);
    if (lbl_8023EBE8 == 0)
        lbl_8023EBE8 = fn_800575B0(lbl_802329D0->at34);
    *(void**)(f2 + 56) = lbl_8023EBE8;
    u8* f3 = (u8*)fn_80056674(meta, idx + 3);
    if (lbl_802396C8 == 0)
        lbl_802396C8 = fn_800575B0(lbl_802329D0->at34);
    *(void**)(f3 + 56) = lbl_802396C8;
    fn_80056738(meta, base + 976, base + 992, base + 1008, idx);
}
