// REL unit .text 0x21E188..0x21E280 (fn_1_21E188): meta field setup.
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

struct Obj218 {
    void* vt;
};


extern "C" {
void fn_8003A1D4(void* field, float value);
u8* fn_80056674(void* meta, s32 idx);
void fn_800566BC(void* meta, const char* name, int n);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, s32 idx);
s32 fn_80056B18(void* meta, const char* name);
extern void* lbl_1_bss_5E568;
extern float lbl_1_rodata_17894;
void* __nw__8igObjectFUlP12igMemoryPool(u32 size, void* pool);
void __ct__8igObjectFv(void* self);
void __dl__8igObjectFPv(void* self);
void fn_800590E4(void* p);
extern char lbl_1_data_3183C[];
extern Glob* lbl_802329D0;
extern char lbl_1_data_31308[];

void fn_1_21E188() {
    void* meta = lbl_1_bss_5E568;
    char* base = lbl_1_data_31308;
    s32 idx = fn_80056B18(meta, base);
    fn_800566BC(meta, base + 0x3F4, 6);
    u8* f1 = fn_80056674(meta, idx + 1);
    fn_8003A1D4(f1, lbl_1_rodata_17894);
    fn_80056738(meta, base + 0x434, base + 0x44C, base + 0x464, idx);
}

void* fn_1_21E218() {
    Obj218* o = (Obj218*)__nw__8igObjectFUlP12igMemoryPool(0x14, 0);
    if (o != 0) {
        __ct__8igObjectFv(o);
        o->vt = lbl_1_data_3183C;
    }
    void* result = *(void**)((char*)o + *(u32*)((char*)lbl_802329D0 + 0x390));
    __dl__8igObjectFPv(o);
    return result;
}

}
