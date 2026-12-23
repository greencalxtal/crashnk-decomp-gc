// REL unit .text 0x1E00F0..0x1E0264: builds the child nodes of the alpha interpolator
// meta. Equivalent, not matched.

typedef unsigned char u8;
typedef unsigned long u32;

extern "C" {
u32 fn_80056B18(void* meta);
void fn_800566BC(void* meta, char* name, u32 count);
void* fn_80056674(void* meta, u32 index);
void fn_80031D30(void* field, char* name);
void fn_8003A1D4(void* f, float v);
void* fn_800575B0(void* arg);
void fn_80056738(void* object, char* a, char* b, char* c, u32 value);
void fn_1_1DFDD4(void);
extern char lbl_1_data_28900[];
extern void* lbl_1_bss_55174;
extern void* lbl_80232AB0;
extern char* lbl_802329D0;
extern const float lbl_1_rodata_1732C;
extern const float lbl_1_rodata_17330;
}

// Lazily caches the engine's ctx->+0x34 class pointer in lbl_80232AB0.
#define ENSURE_AB0() do { if (lbl_80232AB0 == 0) \
    lbl_80232AB0 = fn_800575B0(*(void**)(lbl_802329D0 + 0x34)); } while (0)

extern "C" void fn_1_1E00F0(void) {
    char* base = lbl_1_data_28900;
    void* r30 = lbl_1_bss_55174;
    u32 r29 = fn_80056B18(r30);
    fn_800566BC(r30, base + 0x414, 6);

    char* a = (char*)fn_80056674(r30, r29);
    fn_80031D30(a, base + 0x4C0);
    *(void**)(a + 0x34) = (void*)fn_1_1DFDD4;

    char* e2 = (char*)fn_80056674(r30, r29 + 2);
    ENSURE_AB0();
    *(void**)(e2 + 0x38) = lbl_80232AB0;
    *(u8*)(e2 + 0x34) = 1;

    char* e3 = (char*)fn_80056674(r30, r29 + 3);
    ENSURE_AB0();
    *(void**)(e3 + 0x38) = lbl_80232AB0;
    *(u8*)(e3 + 0x34) = 1;

    char* e4 = (char*)fn_80056674(r30, r29 + 4);
    fn_8003A1D4(e4, lbl_1_rodata_1732C);

    char* e5 = (char*)fn_80056674(r30, r29 + 5);
    fn_8003A1D4(e5, lbl_1_rodata_17330);

    fn_80056738(r30, base + 0x478, base + 0x490, base + 0x4A8, r29);
}
