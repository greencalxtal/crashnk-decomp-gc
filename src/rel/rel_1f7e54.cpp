// REL unit .text 0x1F7E54 (fn_1_1F7E54): meta field setup (fields argument
// of vvSSSoftSprite2Array_getMetaObject). Generated from the retail
// call/store sequence; body shape as in rel_1df384.cpp.
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls and arguments;
// GC/2.7 rematerialises the string-table base where retail holds it in a
// callee-saved register (the fields-init class of rows).

typedef unsigned char u8;
typedef unsigned long u32;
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
extern void* lbl_1_bss_59E38;
extern void* lbl_80233B44;
extern char lbl_1_data_2BEF8[];
}

extern "C" void fn_1_1F7E54() {
    void* meta = lbl_1_bss_59E38;
    char* base = lbl_1_data_2BEF8;
    s32 idx = fn_80056B18(meta, base);
    fn_800566BC(meta, base + 0x1DC, 2);
    u8* f1 = (u8*)fn_80056674(meta, idx + 1);
    if (lbl_80233B44 == 0)
        fn_8006D7D4();
    *(void**)(f1 + 0x3C) = lbl_80233B44;
    fn_80056738(meta, base + 0x200, base + 0x208, base + 0x210, idx);
}
