// REL unit .text 0x210618..0x210770 (fn_1_210618): meta field setup.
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
void fn_80031D30(void* field, const char* name);
void fn_80045A94(void* field, s32 value);
u8* fn_80056674(void* meta, s32 idx);
void fn_800566BC(void* meta, const char* name, int n);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, s32 idx);
s32 fn_80056B18(void* meta, const char* name);
void* fn_800575B0(void* p);
extern void* lbl_1_bss_5D414;
extern u32 lbl_1_bss_5D3F4;
void fn_1_2102B8();
extern Glob* lbl_802329D0;
extern char lbl_1_data_2F010[];

void fn_1_210618() {
    void* meta = lbl_1_bss_5D414;
    char* base = lbl_1_data_2F010;
    s32 idx = fn_80056B18(meta, base);
    fn_800566BC(meta, base + 0x460, 5);
    u8* f1 = fn_80056674(meta, idx);
    *(u16*)(f1 + 0x14) = 4;
    u8* f2 = fn_80056674(meta, idx + 1);
    fn_80045A94(f2, -1);
    u8* f3 = fn_80056674(meta, idx + 2);
    fn_80031D30(f3, base + 0x4CC);
    *(void**)(f3 + 0x34) = (void*)fn_1_2102B8;
    u8* f4 = fn_80056674(meta, idx + 3);
    if (lbl_1_bss_5D3F4 == 0)
        lbl_1_bss_5D3F4 = (u32)fn_800575B0(lbl_802329D0->at34);
    *(u32*)(f4 + 0x38) = lbl_1_bss_5D3F4;
    u8* f5 = fn_80056674(meta, idx + 4);
    if (lbl_1_bss_5D3F4 == 0)
        lbl_1_bss_5D3F4 = (u32)fn_800575B0(lbl_802329D0->at34);
    *(u32*)(f5 + 0x38) = lbl_1_bss_5D3F4;
    fn_80056738(meta, base + 0x490, base + 0x4A4, base + 0x4B8, idx);
}
}
