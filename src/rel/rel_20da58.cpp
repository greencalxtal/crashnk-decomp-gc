// main_rel unit .text 0x20DA58-0x20DC08: meta fields of vvRocketTrail.
typedef signed int s32;

struct Field {
    char pad0[0x26];
    unsigned char f26;      // 0x26
};

extern "C" {
s32 fn_80056B18(void* meta);
void fn_800566BC(void* meta, void* names, s32 n);
Field* fn_80056674(void* meta, s32 index);
void fn_8003A1D4(Field* f, float v);
void fn_80045A94(Field* f, s32 v);
void fn_80056738(void* meta, void* a, void* b, void* c, s32 base);
extern void* lbl_1_bss_5D224[];
extern char lbl_1_data_2EC20[];
extern float lbl_1_rodata_176B0[], lbl_1_rodata_176B4[], lbl_1_rodata_176B8[];
extern float lbl_1_rodata_176BC[], lbl_1_rodata_176C0[];
}

static inline void* meta(void** p) { return *p; }
static inline void clear(Field* f) { f->f26 = 0; }

#pragma opt_propagation off
extern "C" void fn_1_X0020DA58() {
    char* str = lbl_1_data_2EC20;
    void* m = meta(lbl_1_bss_5D224);
    s32 base = fn_80056B18(m);
    fn_800566BC(m, str + 0x10, 0xF);
    fn_8003A1D4(fn_80056674(m, base + 1), lbl_1_rodata_176B0[0]);
    fn_8003A1D4(fn_80056674(m, base + 2), lbl_1_rodata_176B4[0]);
    fn_8003A1D4(fn_80056674(m, base + 3), lbl_1_rodata_176B8[0]);
    fn_8003A1D4(fn_80056674(m, base + 4), lbl_1_rodata_176BC[0]);
    fn_8003A1D4(fn_80056674(m, base + 5), lbl_1_rodata_176C0[0]);
    fn_80045A94(fn_80056674(m, base + 6), 10);
    Field* f = fn_80056674(m, base + 7);
    fn_80045A94(f, -1);
    clear(f);
    clear(fn_80056674(m, base + 8));
    clear(fn_80056674(m, base + 9));
    fn_80045A94(fn_80056674(m, base + 10), -1);
    clear(fn_80056674(m, base + 11));
    clear(fn_80056674(m, base + 12));
    clear(fn_80056674(m, base + 13));
    clear(fn_80056674(m, base + 14));
    fn_80056738(m, str + 0x100, str + 0x13C, str + 0x178, base);
}
