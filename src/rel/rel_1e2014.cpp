// REL unit .text 0x1E2014 (+ fields in tu_1e2014): meta field setup (fn_1_1E2014).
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
void fn_80031D30(void* field, const char* name);
void fn_8003A1D4(void* field, float value);
void* fn_80056674(void* meta, s32 idx);
void fn_800566BC(void* meta, const char* name, int n);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, s32 idx);
s32 fn_80056B18(void* meta, const char* name);
void fn_80071A18(void* field, s32 value);
void fn_1_1E1C2C();
extern void* lbl_1_bss_557EC;
extern char lbl_1_data_292E0[];
extern float lbl_1_rodata_17358;
extern float lbl_1_rodata_1735C;
}

extern "C" void fn_1_1E2014() {
    void* meta = lbl_1_bss_557EC;
    char* base = lbl_1_data_292E0;
    s32 idx = fn_80056B18(meta, base);
    fn_800566BC(meta, base + 272, 4);
    u8* f0 = (u8*)fn_80056674(meta, idx);
    fn_8003A1D4(f0, lbl_1_rodata_17358);
    u8* f1 = (u8*)fn_80056674(meta, idx + 1);
    fn_80071A18(f1, 1179602516);
    u8* f2 = (u8*)fn_80056674(meta, idx + 2);
    fn_80031D30(f2, base + 380);
    *(void**)(f2 + 52) = (void*)fn_1_1E1C2C;
    u8* f3 = (u8*)fn_80056674(meta, idx + 3);
    fn_8003A1D4(f3, lbl_1_rodata_1735C);
    fn_80056738(meta, base + 332, base + 348, base + 364, idx);
}
