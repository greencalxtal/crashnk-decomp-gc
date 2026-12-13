// REL unit .text 0x211630..0x21187C (fn_1_211630): meta field setup.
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

struct Pool {
    u8 pad0[0x110 - 0x0];
    u32 f110;
    u8 pad114[0x14C - 0x114];
    u32 f14C;
    u8 pad150[0x180 - 0x150];
    u32 f180;
    u8 pad184[0x1AC - 0x184];
    u32 f1AC;
    u8 pad1B0[0x1F0 - 0x1B0];
    u32 f1F0;
    u8 pad1F4[0x21C - 0x1F4];
    void* f21C;
};
extern Pool lbl_1_bss_5D288;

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
extern u32 lbl_80233500;
extern u32 lbl_80239920;
void fn_1_21187C();
extern Glob* lbl_802329D0;
extern char lbl_1_data_2F010[];

void fn_1_211630() {
    Pool* pool = &lbl_1_bss_5D288;
    void* meta = pool->f21C;
    char* base = lbl_1_data_2F010;
    s32 idx = fn_80056B18(meta, base);
    fn_800566BC(meta, base + 0xA70, 8);
    u8* f1 = fn_80056674(meta, idx);
    *(u16*)(f1 + 0x14) = 4;
    u8* f2 = fn_80056674(meta, idx + 1);
    if (lbl_80239920 == 0)
        lbl_80239920 = (u32)fn_800575B0(lbl_802329D0->at34);
    *(u32*)(f2 + 0x38) = lbl_80239920;
    u8* f3 = fn_80056674(meta, idx + 2);
    if (pool->f1F0 == 0)
        pool->f1F0 = (u32)fn_800575B0(lbl_802329D0->at34);
    *(u32*)(f3 + 0x38) = pool->f1F0;
    *(u8*)(f3 + 0x34) = 1;
    u8* f4 = fn_80056674(meta, idx + 3);
    if (pool->f110 == 0)
        pool->f110 = (u32)fn_800575B0(lbl_802329D0->at34);
    *(u32*)(f4 + 0x38) = pool->f110;
    u8* f5 = fn_80056674(meta, idx + 4);
    if (pool->f14C == 0)
        pool->f14C = (u32)fn_800575B0(lbl_802329D0->at34);
    *(u32*)(f5 + 0x38) = pool->f14C;
    *(u8*)(f5 + 0x34) = 1;
    u8* f6 = fn_80056674(meta, idx + 5);
    if (pool->f180 == 0)
        pool->f180 = (u32)fn_800575B0(lbl_802329D0->at34);
    *(u32*)(f6 + 0x38) = pool->f180;
    *(u8*)(f6 + 0x34) = 1;
    u8* f7 = fn_80056674(meta, idx + 6);
    *(u32*)(f7 + 0x38) = lbl_80233500;
    u8* f8 = fn_80056674(meta, idx + 7);
    if (pool->f1AC == 0)
        pool->f1AC = (u32)fn_800575B0(lbl_802329D0->at34);
    *(u32*)(f8 + 0x38) = pool->f1AC;
    *(u8*)(f8 + 0x34) = 1;
    fn_80056738(meta, base + 0xAF0, base + 0xB10, base + 0xB30, idx);
    *(void**)((char*)meta + 0x3C) = (void*)fn_1_21187C;
}
}
