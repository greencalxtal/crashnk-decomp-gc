// REL unit .text 0x21E448..0x21E4D8 (fn_1_21E448): meta field setup.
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
u8* fn_80056674(void* meta, s32 idx);
void fn_800566BC(void* meta, const char* name, int n);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, s32 idx);
s32 fn_80056B18(void* meta, const char* name);
extern void* lbl_1_bss_5E584;
extern float lbl_1_rodata_17898;
extern Glob* lbl_802329D0;
extern char lbl_1_data_31308[];

void fn_1_21E448() {
    void* meta = lbl_1_bss_5E584;
    char* base = lbl_1_data_31308;
    s32 idx = fn_80056B18(meta, base);
    fn_800566BC(meta, base + 0x490, 3);
    u8* f1 = fn_80056674(meta, idx + 2);
    fn_8003A1D4(f1, lbl_1_rodata_17898);
    fn_80056738(meta, base + 0x4C0, base + 0x4CC, base + 0x4D8, idx);
}
}
