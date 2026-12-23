// main_rel unit .text 0x20DF30-0x20E088: meta fields of vvIRocketTrail.
typedef signed int s32;

struct Field {
    char pad0[0x38];
    void* f38;              // 0x38
    unsigned char f3C;      // 0x3C
};

extern "C" {
s32 fn_80056B18(void* meta);
void fn_800566BC(void* meta, void* names, s32 n);
Field* fn_80056674(void* meta, s32 index);
void fn_8003A1D4(Field* f, float v);
void fn_80045A94(Field* f, s32 v);
void fn_80056738(void* meta, void* a, void* b, void* c, s32 base);
void* fn_800575B0(void* pool);
extern void* lbl_1_bss_5D264[];
extern void* lbl_1_bss_59E04;
extern char* lbl_802329D0;
extern char lbl_1_data_2EC20[];
extern float lbl_1_rodata_176B0[], lbl_1_rodata_176B4[], lbl_1_rodata_176B8[];
extern float lbl_1_rodata_176BC[], lbl_1_rodata_176C0[];
}

static inline void* meta(void** p) { return *p; }

#pragma opt_propagation off
extern "C" void fn_1_X0020DF30() {
    char* str = lbl_1_data_2EC20;
    void* m = meta(lbl_1_bss_5D264);
    s32 base = fn_80056B18(m);
    fn_800566BC(m, str + 0x1CC, 7);
    fn_8003A1D4(fn_80056674(m, base), lbl_1_rodata_176B0[0]);
    fn_8003A1D4(fn_80056674(m, base + 1), lbl_1_rodata_176B4[0]);
    fn_8003A1D4(fn_80056674(m, base + 2), lbl_1_rodata_176B8[0]);
    fn_8003A1D4(fn_80056674(m, base + 3), lbl_1_rodata_176BC[0]);
    fn_8003A1D4(fn_80056674(m, base + 4), lbl_1_rodata_176C0[0]);
    fn_80045A94(fn_80056674(m, base + 5), 10);
    Field* f = fn_80056674(m, base + 6);
    if (lbl_1_bss_59E04 == 0)
        lbl_1_bss_59E04 = fn_800575B0(*(void**)(lbl_802329D0 + 0x34));
    f->f38 = lbl_1_bss_59E04;
    f->f3C = 0;
    fn_80056738(m, str + 0x1F8, str + 0x214, str + 0x230, base);
}
