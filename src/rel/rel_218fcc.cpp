// REL unit .text 0x218FCC..0x2190EC (fn_1_218FCC): meta field setup.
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
void fn_8003A1D4(void* field, float value);
void fn_80045A94(void* field, s32 value);
u8* fn_80056674(void* meta, s32 idx);
void fn_800566BC(void* meta, const char* name, int n);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, s32 idx);
s32 fn_80056B18(void* meta, const char* name);
void* fn_800575B0(void* p);
extern void* lbl_1_bss_5D90C;
extern u32 lbl_802395D0;
extern float lbl_1_rodata_17838;
extern float lbl_1_rodata_1783C;
extern Glob* lbl_802329D0;
extern char lbl_1_data_30AB8[];

void fn_1_218FCC() {
    void* meta = lbl_1_bss_5D90C;
    char* base = lbl_1_data_30AB8;
    s32 idx = fn_80056B18(meta, base);
    fn_800566BC(meta, base + 0x15C, 4);
    u8* f1 = fn_80056674(meta, idx);
    fn_8003A1D4(f1, lbl_1_rodata_17838);
    u8* f2 = fn_80056674(meta, idx + 1);
    fn_8003A1D4(f2, lbl_1_rodata_1783C);
    u8* f3 = fn_80056674(meta, idx + 2);
    fn_80045A94(f3, -1);
    *(u8*)(f3 + 0x26) = 0;
    u8* f4 = fn_80056674(meta, idx + 3);
    if (lbl_802395D0 == 0)
        lbl_802395D0 = (u32)fn_800575B0(lbl_802329D0->at34);
    *(u32*)(f4 + 0x38) = lbl_802395D0;
    *(u8*)(f4 + 0x34) = 1;
    *(u8*)(f4 + 0x26) = 0;
    fn_80056738(meta, base + 0x19C, base + 0x1AC, base + 0x1BC, idx);
}
}
