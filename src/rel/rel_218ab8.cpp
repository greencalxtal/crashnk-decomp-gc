// REL unit .text 0x218AB8..0x218B8C (fn_1_218AB8): meta field setup.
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
extern void* lbl_1_bss_5D8F8;
void fn_1_21863C();
void fn_1_218698();
extern Glob* lbl_802329D0;
extern char lbl_1_data_30AB8[];

void fn_1_218AB8() {
    void* meta = lbl_1_bss_5D8F8;
    char* base = lbl_1_data_30AB8;
    s32 idx = fn_80056B18(meta, base);
    fn_800566BC(meta, base + 0xC4, 4);
    u8* f1 = fn_80056674(meta, idx);
    fn_80031D30(f1, base + 0x138);
    *(void**)(f1 + 0x34) = (void*)fn_1_218698;
    u8* f2 = fn_80056674(meta, idx + 2);
    fn_80045A94(f2, 4);
    u8* f3 = fn_80056674(meta, idx + 3);
    fn_80031D30(f3, base + 0x13C);
    *(void**)(f3 + 0x34) = (void*)fn_1_21863C;
    fn_80056738(meta, base + 0x108, base + 0x118, base + 0x128, idx);
}
}
