// REL unit .text 0x212F60..0x2130A0 (fn_1_212F60): meta field setup.
// Generated from the retail instruction stream (call arguments and stores
// in retail order; lazy pooled values via fn_800575B0).
// EQUIVALENT, not matching (docs/EQUIVALENT.md): GC/2.7 rematerialises
// the string-table base vs retail (fields-init class); same calls,
// arguments and stores.

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long u32;
typedef signed long s32;
typedef float f32;


struct Glob {
    u8 pad00[0x34];
    void* at34;  // 0x34
};

extern "C" {
u8* fn_80056674(void* meta, s32 idx);
void fn_800566BC(void* meta, const char* name, int n);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, s32 idx);
s32 fn_80056B18(void* meta, const char* name);
void* fn_800575B0(void* p);
extern void* lbl_1_bss_5D538;
extern u32 lbl_1_bss_5D530;
extern u32 lbl_80233CA8;
extern Glob* lbl_802329D0;
extern char lbl_1_data_2F010[];

void fn_1_212F60() {
    void* meta = lbl_1_bss_5D538;
    char* base = lbl_1_data_2F010;
    s32 idx = fn_80056B18(meta, base);
    fn_800566BC(meta, base + 0xE90, 5);
    u8* f1 = fn_80056674(meta, idx + 1);
    *(u16*)(f1 + 0x14) = 8;
    u8* f2 = fn_80056674(meta, idx + 2);
    if (lbl_80233CA8 == 0)
        lbl_80233CA8 = (u32)fn_800575B0(lbl_802329D0->at34);
    *(u32*)(f2 + 0x38) = lbl_80233CA8;
    u8* f3 = fn_80056674(meta, idx + 3);
    if (lbl_1_bss_5D530 == 0)
        lbl_1_bss_5D530 = (u32)fn_800575B0(lbl_802329D0->at34);
    *(u32*)(f3 + 0x38) = lbl_1_bss_5D530;
    *(u8*)(f3 + 0x34) = 1;
    u8* f4 = fn_80056674(meta, idx + 4);
    *(u16*)(f4 + 0x14) = 16608;
    fn_80056738(meta, base + 0xEF8, base + 0xF0C, base + 0xF20, idx);
}
}
