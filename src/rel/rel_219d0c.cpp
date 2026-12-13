// REL unit .text 0x219D0C..0x219D90 (fn_1_219D0C): meta field setup.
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
void fn_800566BC(void* meta, const char* name, int n);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, s32 idx);
s32 fn_80056B18(void* meta, const char* name);
void fn_80056B24(void* callback);
extern void* lbl_1_bss_5D944;
void fn_1_219DB0();
extern Glob* lbl_802329D0;
extern char lbl_1_data_30AB8[];

void fn_1_219D0C() {
    void* meta = lbl_1_bss_5D944;
    char* base = lbl_1_data_30AB8;
    s32 idx = fn_80056B18(meta, base);
    fn_800566BC(meta, base + 0x288, 1);
    fn_80056738(meta, base + 0x2A0, base + 0x2A4, base + 0x2A8, idx);
    fn_80056B24((void*)fn_1_219DB0);
}
}
