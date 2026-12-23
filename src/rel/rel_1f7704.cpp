// REL unit .text 0x1F7704..0x1F7944: meta fields of vvSSSpriteGroup2.
typedef unsigned char u8;
typedef unsigned long u32;

struct Field {
    u8 pad0[0x14];
    short count;    // 0x14
    u8 pad16[0x10];
    u8 flag26;      // 0x26
    u8 pad27[0xD];
    u8 flag34;      // 0x34
    u8 pad35[3];
    u32 type;       // 0x38
    u32 meta;       // 0x3C
};
struct Env {
    u8 pad0[0x34];
    u32 arg;        // 0x34
};

extern "C" {
int fn_80056B18(void* meta);
void fn_800566BC(void* meta, const char* name, int n);
Field* fn_80056674(void* meta, int idx);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, int idx);
void fn_80056B24(void (*fn)());
void fn_80071A18(Field* f, int a);
u32 fn_800575B0(u32 x);
void fn_8006D7D4();
void fn_1_1F7964();
}
extern void* lbl_1_bss_59E04[];
extern u32 lbl_1_bss_59E34[];
extern u32 lbl_80233B44[];
extern u32 lbl_8023ADA8[];
extern Env* lbl_802329D0[];
extern char lbl_1_data_2BEF8[];

static inline u32 metaB44() {
    if (lbl_80233B44[0] == 0) fn_8006D7D4();
    return lbl_80233B44[0];
}
static inline u32 typeE34() {
    if (lbl_1_bss_59E34[0] == 0) lbl_1_bss_59E34[0] = fn_800575B0(lbl_802329D0[0]->arg);
    return lbl_1_bss_59E34[0];
}
static inline u32 typeADA8() {
    if (lbl_8023ADA8[0] == 0) lbl_8023ADA8[0] = fn_800575B0(lbl_802329D0[0]->arg);
    return lbl_8023ADA8[0];
}

extern "C" void fn_1_1F7704() {
    char* str = lbl_1_data_2BEF8;
    void* m = lbl_1_bss_59E04[0];
    int idx = fn_80056B18(m);
    Field* f;
    fn_800566BC(m, str + 0x40, 11);
    f = fn_80056674(m, idx + 1);
    f->meta = metaB44();
    f = fn_80056674(m, idx + 3);
    f->type = typeE34();
    f->flag34 = 1;
    fn_80056674(m, idx + 4)->count = 4;
    f = fn_80056674(m, idx + 5);
    f->type = typeADA8();
    f->flag26 = 0;
    f = fn_80056674(m, idx + 6);
    f->type = typeADA8();
    f->flag26 = 0;
    fn_80071A18(fn_80056674(m, idx + 7), 1000);
    fn_80056674(m, idx + 8)->flag26 = 0;
    f = fn_80056674(m, idx + 9);
    f->meta = metaB44();
    f->flag26 = 0;
    fn_80056674(m, idx + 10)->flag26 = 0;
    fn_80056738(m, str + 0x11C, str + 0x148, str + 0x174, idx);
    fn_80056B24(fn_1_1F7964);
}
