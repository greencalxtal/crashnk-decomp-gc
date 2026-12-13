// REL unit .text 0x212824..0x2128D4 (fn_1_212824): meta field setup.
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
u8* fn_80056674(void* meta, s32 idx);
void fn_800566BC(void* meta, const char* name, int n);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, s32 idx);
s32 fn_80056B18(void* meta, const char* name);
extern void* lbl_1_bss_5D520;
void fn_1_2110A0();
extern Glob* lbl_802329D0;
extern char lbl_1_data_2F010[];

void fn_1_212824() {
    void* meta = lbl_1_bss_5D520;
    char* base = lbl_1_data_2F010;
    s32 idx = fn_80056B18(meta, base);
    fn_800566BC(meta, base + 0xD7C, 3);
    u8* f1 = fn_80056674(meta, idx + 1);
    *(u16*)(f1 + 0x14) = 620;
    u8* f2 = fn_80056674(meta, idx + 2);
    fn_80031D30(f2, base + 0xDD8);
    *(void**)(f2 + 0x34) = (void*)fn_1_2110A0;
    fn_80056738(meta, base + 0xDB4, base + 0xDC0, base + 0xDCC, idx);
}
}
