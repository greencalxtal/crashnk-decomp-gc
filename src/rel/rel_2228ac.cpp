// REL unit .text 0x2228AC..0x222A28 (fn_1_2228AC): meta field setup.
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
void fn_80056B24(void* callback);
void* fn_800575B0(void* p);
extern void* lbl_1_bss_5F0B8;
extern u32 lbl_80239380;
extern u32 lbl_802396C8;
extern u32 lbl_802408A8;
void fn_1_222A48();
extern Glob* lbl_802329D0;
extern char lbl_1_data_31EB0[];

void fn_1_2228AC() {
    void* meta = lbl_1_bss_5F0B8;
    char* base = lbl_1_data_31EB0;
    s32 idx = fn_80056B18(meta, base);
    fn_800566BC(meta, base + 0x358, 3);
    u8* f1 = fn_80056674(meta, idx);
    if (lbl_80239380 == 0)
        lbl_80239380 = (u32)fn_800575B0(lbl_802329D0->at34);
    *(u32*)(f1 + 0x38) = lbl_80239380;
    *(u8*)(f1 + 0x34) = 1;
    *(u8*)(f1 + 0x26) = 0;
    u8* f2 = fn_80056674(meta, idx + 1);
    if (lbl_802396C8 == 0)
        lbl_802396C8 = (u32)fn_800575B0(lbl_802329D0->at34);
    *(u32*)(f2 + 0x38) = lbl_802396C8;
    u8* f3 = fn_80056674(meta, idx + 2);
    if (lbl_802408A8 == 0)
        lbl_802408A8 = (u32)fn_800575B0(lbl_802329D0->at34);
    *(u32*)(f3 + 0x38) = lbl_802408A8;
    *(u8*)(f3 + 0x34) = 1;
    fn_80056738(meta, base + 0x390, base + 0x39C, base + 0x3A8, idx);
    fn_80056B24((void*)fn_1_222A48);
}
}
