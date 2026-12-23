// REL unit .text 0x1F7704 (fn_1_1F7704): meta field setup for
// vvSSSpriteGroup2 (fields argument of vvSSSpriteGroup2_getMetaObject).
// Generated from the retail call/store sequence (fn_80056B18/fn_800566BC/
// fn_80056674 setters, lazy pooled values through fn_800575B0 and
// fn_8006D7D4, fn_80071A18 default, fn_80056738 naming, fn_80056B24
// registration); body shape as in rel_1df384.cpp.
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls and arguments;
// GC/2.7 rematerialises the string-table base where retail holds it in a
// callee-saved register (the fields-init class of rows).

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long u32;
typedef signed long s32;
typedef float f32;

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
void fn_8006D7D4();
void fn_80071A18(void* field, s32 value);
void fn_80056B24(void* callback);
void fn_1_1F7964();
extern void* lbl_1_bss_59E04;
extern void* lbl_1_bss_59E34;
extern Glob* lbl_802329D0;
extern void* lbl_80233B44;
extern void* lbl_8023ADA8;
extern char lbl_1_data_2BEF8[];
}

extern "C" void fn_1_1F7704() {
    void* meta = lbl_1_bss_59E04;
    char* base = lbl_1_data_2BEF8;
    s32 idx = fn_80056B18(meta, base);
    fn_800566BC(meta, base + 0x40, 0xB);
    u8* f1 = (u8*)fn_80056674(meta, idx + 1);
    if (lbl_80233B44 == 0)
        fn_8006D7D4();
    *(void**)(f1 + 0x3C) = lbl_80233B44;
    u8* f3 = (u8*)fn_80056674(meta, idx + 3);
    if (lbl_1_bss_59E34 == 0)
        lbl_1_bss_59E34 = fn_800575B0(lbl_802329D0->at34);
    *(void**)(f3 + 0x38) = lbl_1_bss_59E34;
    *(u8*)(f3 + 0x34) = 1;
    u8* f4 = (u8*)fn_80056674(meta, idx + 4);
    *(u16*)(f4 + 0x14) = 4;
    u8* f5 = (u8*)fn_80056674(meta, idx + 5);
    if (lbl_8023ADA8 == 0)
        lbl_8023ADA8 = fn_800575B0(lbl_802329D0->at34);
    *(void**)(f5 + 0x38) = lbl_8023ADA8;
    *(u8*)(f5 + 0x26) = 0;
    u8* f6 = (u8*)fn_80056674(meta, idx + 6);
    if (lbl_8023ADA8 == 0)
        lbl_8023ADA8 = fn_800575B0(lbl_802329D0->at34);
    *(void**)(f6 + 0x38) = lbl_8023ADA8;
    *(u8*)(f6 + 0x26) = 0;
    fn_80071A18(fn_80056674(meta, idx + 7), 0x3E8);
    u8* f8 = (u8*)fn_80056674(meta, idx + 8);
    *(u8*)(f8 + 0x26) = 0;
    u8* f9 = (u8*)fn_80056674(meta, idx + 9);
    if (lbl_80233B44 == 0)
        fn_8006D7D4();
    *(void**)(f9 + 0x3C) = lbl_80233B44;
    *(u8*)(f9 + 0x26) = 0;
    u8* fA = (u8*)fn_80056674(meta, idx + 0xA);
    *(u8*)(fA + 0x26) = 0;
    fn_80056738(meta, base + 0x11C, base + 0x148, base + 0x174, idx);
    fn_80056B24((void*)fn_1_1F7964);
}
