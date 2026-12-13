// REL unit .text 0x2293C8..0x2295AC (fn_1_2293C8): meta field setup.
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

struct Obj4E8 {
    void* vt;
    u32 pad4;
    u32 f8;
    u32 fC;
    u32 f10;
    u8 pad14[0x1C - 0x14];
    u32 f1C;
    u32 f20;
    u8 pad24[4];
    u32 f28;
};


extern "C" {
u8* fn_80056674(void* meta, s32 idx);
void fn_800566BC(void* meta, const char* name, int n);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, s32 idx);
s32 fn_80056B18(void* meta, const char* name);
void* fn_800575B0(void* p);
extern void* lbl_1_bss_5FC98;
extern u32 lbl_80232AB0;
void* __nw__8igObjectFUlP12igMemoryPool(u32 size, void* pool);
void __ct__8igObjectFv(void* self);
void __dl__8igObjectFPv(void* self);
void fn_800590E4(void* p);
void fn_1_2295AC(void* self, short flags);
extern char lbl_1_data_1E2F8[];
extern char lbl_80219D14[];
extern char lbl_80218990[];
extern char lbl_802155B8[];
extern char lbl_80218628[];
extern char lbl_1_data_32F70[];
extern Glob* lbl_802329D0;
extern char lbl_1_data_32A30[];

void fn_1_2293C8() {
    void* meta = lbl_1_bss_5FC98;
    char* base = lbl_1_data_32A30;
    s32 idx = fn_80056B18(meta, base);
    fn_800566BC(meta, base + 0x10C, 2);
    u8* f1 = fn_80056674(meta, idx);
    if (lbl_80232AB0 == 0)
        lbl_80232AB0 = (u32)fn_800575B0(lbl_802329D0->at34);
    *(u32*)(f1 + 0x38) = lbl_80232AB0;
    *(u8*)(f1 + 0x34) = 1;
    u8* f2 = fn_80056674(meta, idx + 1);
    if (lbl_80232AB0 == 0)
        lbl_80232AB0 = (u32)fn_800575B0(lbl_802329D0->at34);
    *(u32*)(f2 + 0x38) = lbl_80232AB0;
    *(u8*)(f2 + 0x34) = 1;
    fn_80056738(meta, base + 0x12C, base + 0x134, base + 0x13C, idx);
}

void* fn_1_2294E8() {
    Obj4E8* o = (Obj4E8*)__nw__8igObjectFUlP12igMemoryPool(0x58, 0);
    if (o != 0) {
        __ct__8igObjectFv(o);
        o->vt = lbl_1_data_1E2F8;
        o->f8 = 0;
        o->vt = lbl_80219D14;
        o->fC = 0;
        o->f10 = 0;
        o->vt = lbl_80218990;
        o->f1C = 0;
        o->vt = lbl_802155B8;
        o->f20 = 0;
        o->vt = lbl_80218628;
        o->f28 = 0;
        o->vt = lbl_1_data_32F70;
    }
    void* result = *(void**)((char*)o + *(u32*)((char*)lbl_802329D0 + 0x390));
    fn_1_2295AC(o, 1);
    return result;
}

}
