// REL unit .text 0x22C1A0..0x22C22C (fn_1_X0022C1A0): meta field setup.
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
void fn_80045A94(void* field, s32 value);
u8* fn_80056674(void* meta, s32 idx);
void fn_800566BC(void* meta, const char* name, int n);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, s32 idx);
s32 fn_80056B18(void* meta, const char* name);
extern void* lbl_1_bss_60954;
extern Glob* lbl_802329D0;
extern char lbl_1_data_33008[];

void fn_1_X0022C1A0() {
    void* meta = lbl_1_bss_60954;
    char* base = lbl_1_data_33008;
    s32 idx = fn_80056B18(meta, base);
    fn_800566BC(meta, base + 0xE4, 1);
    u8* f1 = fn_80056674(meta, idx);
    fn_80045A94(f1, 2);
    fn_80056738(meta, base + 0xE8, base + 0xEC, base + 0xF0, idx);
}
}
