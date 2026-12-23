// REL unit .text 0x22995C..0x229A48 (fn_1_22995C): meta field setup.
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
void fn_80045A94(void* field, s32 value);
u8* fn_80056674(void* meta, s32 idx);
void fn_800566BC(void* meta, const char* name, int n);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, s32 idx);
s32 fn_80056B18(void* meta, const char* name);
void fn_80056B24(void* callback);
extern void* lbl_1_bss_5FCA4;
extern float lbl_1_rodata_179B8;
void fn_1_229A68();
extern Glob* lbl_802329D0;
extern char lbl_1_data_32A30[];

void fn_1_22995C() {
    void* meta = lbl_1_bss_5FCA4;
    char* base = lbl_1_data_32A30;
    s32 idx = fn_80056B18(meta, base);
    fn_800566BC(meta, base + 0x158, 9);
    u8* f1 = fn_80056674(meta, idx);
    fn_8001F2FC(f1, 1);
    u8* f2 = fn_80056674(meta, idx + 1);
    fn_80045A94(f2, 1);
    u8* f3 = fn_80056674(meta, idx + 2);
    fn_80045A94(f3, 1);
    u8* f4 = fn_80056674(meta, idx + 6);
    fn_8003A1D4(f4, lbl_1_rodata_179B8);
    u8* f5 = fn_80056674(meta, idx + 8);
    fn_8001F2FC(f5, 1);
    fn_80056738(meta, base + 0x1D4, base + 0x1F8, base + 0x21C, idx);
    fn_80056B24((void*)fn_1_229A68);
}
}
