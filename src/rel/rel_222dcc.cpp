// REL unit .text 0x222DCC..0x222F5C (fn_1_222DCC): meta field setup.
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
void fn_8001F2FC(void* field, s32 n);
void fn_8003A1D4(void* field, float value);
u8* fn_80056674(void* meta, s32 idx);
void fn_800566BC(void* meta, const char* name, int n);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, s32 idx);
s32 fn_80056B18(void* meta, const char* name);
void fn_80056B24(void* callback);
void* fn_800575B0(void* p);
extern void* lbl_1_bss_5F0C8;
extern u32 lbl_80239380;
extern u32 lbl_80239AB0;
extern float lbl_1_rodata_178B8;
extern float lbl_1_rodata_178D8;
extern float lbl_1_rodata_178DC;
void fn_1_222F7C();
extern Glob* lbl_802329D0;
extern char lbl_1_data_31EB0[];

void fn_1_222DCC() {
    void* meta = lbl_1_bss_5F0C8;
    char* base = lbl_1_data_31EB0;
    s32 idx = fn_80056B18(meta, base);
    fn_800566BC(meta, base + 0x3CC, 6);
    u8* f1 = fn_80056674(meta, idx);
    fn_8001F2FC(f1, 1);
    u8* f2 = fn_80056674(meta, idx + 1);
    fn_8003A1D4(f2, lbl_1_rodata_178D8);
    u8* f3 = fn_80056674(meta, idx + 2);
    fn_8003A1D4(f3, lbl_1_rodata_178B8);
    u8* f4 = fn_80056674(meta, idx + 3);
    fn_8003A1D4(f4, lbl_1_rodata_178DC);
    u8* f5 = fn_80056674(meta, idx + 4);
    if (lbl_80239380 == 0)
        lbl_80239380 = (u32)fn_800575B0(lbl_802329D0->at34);
    *(u32*)(f5 + 0x38) = lbl_80239380;
    *(u8*)(f5 + 0x34) = 1;
    *(u8*)(f5 + 0x26) = 0;
    u8* f6 = fn_80056674(meta, idx + 5);
    if (lbl_80239AB0 == 0)
        lbl_80239AB0 = (u32)fn_800575B0(lbl_802329D0->at34);
    *(u32*)(f6 + 0x38) = lbl_80239AB0;
    *(u8*)(f6 + 0x34) = 1;
    *(u8*)(f6 + 0x26) = 0;
    fn_80056738(meta, base + 0x3EC, base + 0x404, base + 0x41C, idx);
    fn_80056B24((void*)fn_1_222F7C);
}
}
