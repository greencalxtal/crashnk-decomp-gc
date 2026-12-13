// REL unit .text 0x219860..0x219948 (fn_1_219860): meta field setup.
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
void* fn_800575B0(void* p);
extern void* lbl_1_bss_5D930;
extern u32 lbl_80240A60;
extern float lbl_1_rodata_17840;
extern Glob* lbl_802329D0;
extern char lbl_1_data_30AB8[];

void fn_1_219860() {
    void* meta = lbl_1_bss_5D930;
    char* base = lbl_1_data_30AB8;
    s32 idx = fn_80056B18(meta, base);
    fn_800566BC(meta, base + 0x208, 4);
    u8* f1 = fn_80056674(meta, idx);
    if (lbl_80240A60 == 0)
        lbl_80240A60 = (u32)fn_800575B0(lbl_802329D0->at34);
    *(u32*)(f1 + 0x38) = lbl_80240A60;
    u8* f2 = fn_80056674(meta, idx + 3);
    fn_8003A1D4(f2, lbl_1_rodata_17840);
    *(u8*)(f2 + 0x26) = 0;
    fn_80056738(meta, base + 0x248, base + 0x258, base + 0x268, idx);
}
}
