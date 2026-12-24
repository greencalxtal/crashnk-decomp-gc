// main_rel unit .text 0x1246E8-0x124E78
typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

#define FLD(T, p, off) (*(T*)((char*)(p) + (off)))
#define VCALL(T, obj, off) (*(T*)((char*)*(void**)(obj) + (off)))
#define TCALL(T, obj, tab, off) (*(T*)((char*)*(void**)((char*)(obj) + (tab)) + (off)))

typedef void* (*FnThisRet)(void*);
typedef void (*FnObjArg)(void*, void*);
typedef void (*FnMix)(void*, void*, void*, f32);

extern "C" {
void* fn_1_9F9C(void* a, void* b);
void* fn_1_11C7B0(void* owner, void* a, void* b);
void fn_1_13A2DC(char* buf, s32 n, const char* fmt, ...);
void fn_1_119E30(void* item, f32* v);
void fn_1_119C44(void* self, void* a, void* b);
void fn_1_11C764(void* o, s32 n);
void* fn_1_122A84(void* owner, void* name);
void* fn_801134F8(void* pool);
void fn_80112E94(void* a, void* b);
void fn_800A6EE0(f32* m, f32* v);
void fn_800590E4(void* p);
extern void* lbl_1_bss_730;
extern void* lbl_1_bss_C50C;
extern char lbl_1_bss_48248[];
extern char lbl_1_data_16DB0[];
extern char lbl_1_data_17A2C[];
extern char lbl_1_data_1782C[];
extern f32 lbl_1_rodata_16018;
extern f32 lbl_1_rodata_16054;
extern f32 lbl_1_rodata_160A0;
extern f32 lbl_1_rodata_160FC;
}

static void release(void* p) {
    if (p != 0) {
        u32 rc = FLD(u32, p, 4) - 1;
        FLD(u32, p, 4) = rc;
        if ((rc & 0x7FFFFF) == 0) {
            fn_800590E4(p);
        }
    }
}

// Calls item's vtable slot 0x14 and hands the result to the pool at e+0x34.
static void pool_put(void* e, void* item) {
    void* res = TCALL(FnThisRet, item, 4, 0x14)(item);
    fn_80112E94(FLD(void*, e, 0x34), res);
}

// Feeds the 3-float block src into item->mat+0x20 and copies it to item+0x34..+0x3C.
static void place(void* item, void* src) {
    f32* v = (f32*)src;
    fn_800A6EE0((f32*)((char*)FLD(void*, item, 0x30) + 0x20), v);
    FLD(f32, item, 0x34) = v[0];
    FLD(f32, item, 0x38) = v[1];
    FLD(f32, item, 0x3C) = v[2];
}

extern "C" void* fn_1_1246E8(void* self, void* owner, void* p5, s32 p6, void* p7) {
    char* e = (char*)self;
    char* base = (char*)lbl_1_data_16DB0;

    FLD(void*, e, 0x00) = owner;
    FLD(void*, e, 0x04) = lbl_1_data_1782C;
    FLD(s32, e, 0x08) = 0;
    FLD(f32, e, 0x0C) = lbl_1_rodata_16054;
    FLD(u8, e, 0x10) = 0;
    FLD(f32, e, 0x14) = lbl_1_rodata_16018;
    FLD(f32, e, 0x18) = lbl_1_rodata_16018;
    FLD(f32, e, 0x1C) = lbl_1_rodata_16018;
    FLD(s32, e, 0x20) = p6;
    FLD(u8, e, 0x24) = 0;
    FLD(f32, e, 0x28) = lbl_1_rodata_16018;
    FLD(f32, e, 0x2C) = lbl_1_rodata_16018;
    FLD(f32, e, 0x30) = lbl_1_rodata_16018;
    FLD(s32, e, 0x34) = 0;
    FLD(void*, e, 0x38) = p7;
    FLD(void*, e, 0x3C) = p5;
    FLD(s32, e, 0x60) = 0;
    FLD(s32, e, 0x5C) = 0;
    FLD(s32, e, 0x48) = 0;
    FLD(s32, e, 0x64) = FLD(s32, p7, 0x224);
    FLD(s32, e, 0x68) = 0;

    if (FLD(s32, p5, 0x10) == FLD(s32, p5, 0x14)) {
        FLD(void*, e, 0x6C) = FLD(void*, p7, 0x22C);
        FLD(s32, e, 0x70) = 10;
    } else {
        FLD(s32, e, 0x6C) = 0;
        FLD(s32, e, 0x70) = 0;
    }

    void* pool = FLD(void*, lbl_1_bss_730, 0x58);
    release(FLD(void*, e, 0x34));
    FLD(void*, e, 0x34) = fn_801134F8(pool);

    // Time text: t = p5->+8 split into minutes, seconds and hundredths.
    u32 t = FLD(u32, p5, 0x8);
    fn_1_13A2DC(lbl_1_bss_48248, 0x40, base + 0x648, t / 60000, (t / 1000) % 60, (t / 10) % 100);

    void* sel = 0;
    s32 ty = FLD(s32, p5, 0x0);
    if (ty == 4) {
        sel = fn_1_9F9C(base + 0x120, base + 0x75C);
    } else if (ty == 5) {
        sel = fn_1_9F9C(base + 0x120, base + 0x768);
    } else if (ty == 3) {
        sel = fn_1_9F9C(base + 0x120, base + 0x74C);
    } else {
        sel = fn_1_9F9C(base + 0x120, base + 0x74C);
    }
    char name[0x40];
    fn_1_13A2DC(name, 0x40, base + 0x164, sel, lbl_1_bss_48248);
    void* item = fn_1_11C7B0(owner, name, base + 0x138);
    FLD(void*, e, 0x40) = item;
    FLD(s32, item, 0x6C) = 1;

    void* m = FLD(void*, e, 0x40);
    place(m, (char*)p7 + 0x16C);
    TCALL(FnMix, m, 4, 0x1C)(m, FLD(void*, p7, 0x158), (char*)p7 + 0x160, FLD(f32, p7, 0x15C));

    f32 vq[4];
    vq[0] = lbl_1_rodata_16018;
    vq[1] = lbl_1_rodata_160FC;
    vq[2] = lbl_1_rodata_160A0;
    vq[3] = lbl_1_rodata_16054;
    fn_1_119E30(m, vq);
    pool_put(e, m);

    // Second item: time text from the global clock at +0x60C plus e+0x70 * 1000.
    u32 t2 = (u32)FLD(s32, lbl_1_bss_C50C, 0x60C) + (u32)FLD(s32, e, 0x70) * 1000;
    char tbuf[0x40];
    fn_1_13A2DC(tbuf, 0x40, base + 0x154, t2 / 60000, (t2 / 1000) % 60, (t2 / 10) % 100);
    void* sel2 = fn_1_9F9C(base + 0x120, base + 0x16C);
    char name2[0x40];
    fn_1_13A2DC(name2, 0x40, base + 0x164, sel2, tbuf);
    void* item2 = fn_1_11C7B0(owner, name2, base + 0x138);
    FLD(void*, e, 0x44) = item2;
    FLD(s32, item2, 0x6C) = 1;
    place(item2, (char*)p7 + 0x18C);
    TCALL(FnMix, item2, 4, 0x1C)(item2, FLD(void*, p7, 0x178), (char*)p7 + 0x180, FLD(f32, p7, 0x17C));
    fn_1_119C44(item2, (char*)p7 + 0xC0, (char*)p7 + 0xD0);
    pool_put(e, item2);

    if (FLD(s32, p5, 0x4) != 0) {
        void* sel3 = fn_1_9F9C(base + 0x120, base + 0x778);
        char name3[0x40];
        fn_1_13A2DC(name3, 0x40, base + 0x108, sel3);
        void* item3 = fn_1_11C7B0(owner, name3, base + 0x138);
        FLD(void*, e, 0x4C) = item3;
        FLD(s32, item3, 0x6C) = 1;
        place(item3, (char*)p7 + 0x1AC);
        TCALL(FnMix, item3, 4, 0x1C)(item3, FLD(void*, p7, 0x198), (char*)p7 + 0x1A0, FLD(f32, p7, 0x19C));
        fn_1_119C44(item3, (char*)p7 + 0xC0, (char*)p7 + 0xD0);
        for (s32 k = 0; k < 8; k++) {
            FLD(f32, item3, 0x40 + 4 * k) = FLD(f32, p7, 0xC0 + 4 * k);
        }
        fn_1_11C764(item3, 0x3C);
        pool_put(e, item3);
    } else {
        FLD(s32, e, 0x64) = 1;
        FLD(s32, e, 0x4C) = 0;
    }

    char name4[0x40];
    fn_1_13A2DC(name4, 0x40, base + 0x668, FLD(s32, p5, 0x10), FLD(s32, p5, 0x14));
    void* item4 = fn_1_11C7B0(owner, name4, base + 0x138);
    FLD(void*, e, 0x50) = item4;
    TCALL(FnObjArg, item4, 4, 0xC)(item4, (char*)p7 + 0x1D8);
    TCALL(FnMix, item4, 4, 0x1C)(item4, FLD(void*, p7, 0x1C4), (char*)p7 + 0x1CC, FLD(f32, p7, 0x1C8));
    fn_1_119C44(item4, (char*)p7 + 0xC0, (char*)p7 + 0xD0);
    pool_put(e, item4);

    void* item5 = fn_1_122A84(owner, base + 0x788);
    FLD(void*, e, 0x54) = item5;
    TCALL(FnObjArg, item5, 4, 0xC)(item5, (char*)p7 + 0x1F8);
    TCALL(FnMix, item5, 4, 0x1C)(item5, FLD(void*, p7, 0x1E4), (char*)p7 + 0x1EC, FLD(f32, p7, 0x1E8));
    pool_put(e, item5);

    void* name6 = 0;
    s32 ty2 = FLD(s32, p5, 0x4);
    if (ty2 == 4) {
        name6 = base + 0x5C8;
    } else if (ty2 == 5) {
        name6 = base + 0x5E4;
    } else if (ty2 == 3) {
        name6 = base + 0x5A8;
    }
    if (name6 != 0) {
        void* item6 = fn_1_122A84(owner, name6);
        FLD(void*, e, 0x58) = item6;
        TCALL(FnObjArg, item6, 4, 0xC)(item6, (char*)p7 + 0x218);
        TCALL(FnMix, item6, 4, 0x1C)(item6, FLD(void*, p7, 0x204), (char*)p7 + 0x20C, FLD(f32, p7, 0x208));
        pool_put(e, item6);
    } else {
        FLD(void*, e, 0x58) = 0;
    }
    return e;
}
