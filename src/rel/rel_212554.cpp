// REL unit .text 0x212554..0x2126A0 (fn_1_212554): meta field setup.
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


struct Obj614 {
    void* vt;        // +0x00
    u32 pad4;
    u32 f8;          // +0x08
};

extern "C" {
u8* fn_80056674(void* meta, s32 idx);
void fn_800566BC(void* meta, const char* name, int n);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, s32 idx);
s32 fn_80056B18(void* meta, const char* name);
void* fn_800575B0(void* p);
extern void* lbl_1_bss_5D510;
extern u32 lbl_1_bss_5D4EC;
void* __nw__8igObjectFUlP12igMemoryPool(u32 size, void* pool);
void __ct__8igObjectFv(void* self);
void __dl__8igObjectFPv(void* self);
void fn_800A66FC(void* p);
extern char lbl_1_data_30770[];
extern char lbl_1_data_30948[];
extern Glob* lbl_802329D0;
extern char lbl_1_data_2F010[];

void fn_1_212554() {
    void* meta = lbl_1_bss_5D510;
    char* base = lbl_1_data_2F010;
    s32 idx = fn_80056B18(meta, base);
    fn_800566BC(meta, base + 0xD14, 3);
    u8* f1 = fn_80056674(meta, idx + 2);
    if (lbl_1_bss_5D4EC == 0)
        lbl_1_bss_5D4EC = (u32)fn_800575B0(lbl_802329D0->at34);
    *(u32*)(f1 + 0x38) = lbl_1_bss_5D4EC;
    fn_80056738(meta, base + 0xD44, base + 0xD50, base + 0xD5C, idx);
}

void* fn_1_212614() {
    Obj614* o = (Obj614*)__nw__8igObjectFUlP12igMemoryPool(0x314, 0);
    if (o != 0) {
        __ct__8igObjectFv(o);
        o->vt = lbl_1_data_30770;
        o->f8 = 0;
        fn_800A66FC((char*)o + 0xC);
        o->vt = lbl_1_data_30948;
        fn_800A66FC((char*)o + 0x64);
    }
    void* result = *(void**)((char*)o + *(u32*)((char*)lbl_802329D0 + 0x390));
    __dl__8igObjectFPv(o);
    return result;
}
}
