// REL unit .text 0x122CD8-0x123238 (fn_1_122CD8 .. fn_1_123164): post-race
// screen object set-up. Offsets, vtable slots and call arguments follow the
// retail asm; objects are accessed by byte offset so the layout stays the retail one.
typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef signed short s16;
typedef float f32;

#define TCALL(T, obj, tab, off) (*(T*)((char*)*(void**)((char*)(obj) + (tab)) + (off)))
#define VCALL(T, obj, off) (*(T*)((char*)*(void**)(obj) + (off)))
#define FLD(T, p, off) (*(T*)((char*)(p) + (off)))

typedef void* (*FnRetPtr)(void*);
typedef void* (*FnAlloc)(void*, u32);
typedef void (*FnObjPtr)(void*, void*);
typedef void (*FnMix)(void*, void*, void*, f32);

extern "C" {
void fn_1_119C44(void* self, void* a, void* b);
void* fn_1_11C7B0(void* owner, void* a, void* b);
void* fn_1_9F9C(void* a, void* b);
void fn_1_FCAF0(void** out, void* b, s32 c);
void fn_80006E00(void* p);
void fn_800590E4(void* p);
void fn_800A6EE0(void* m, void* v);
void fn_80112E94(void* a, void* b);
void fn_8011302C(void** out, void* b, s32 c);
void* fn_801134F8(void* pool);
void* fn_80134B3C(void* a);
extern void* lbl_1_bss_730;
extern void* lbl_1_bss_3B46C;
extern char lbl_1_data_16DB0[];
extern char lbl_1_data_1788C[];
extern char lbl_1_data_178AC[];
extern char lbl_1_data_17A2C[];
extern f32 lbl_1_rodata_16018;   // 0.0
extern f32 lbl_1_rodata_16054;   // 1.0
extern f32 lbl_1_rodata_1600C;
extern f32 lbl_1_rodata_160A4;
extern f32 lbl_1_rodata_160DC;
extern f32 lbl_1_rodata_160E0;
}

// Drops one reference (refcount at +4, freed when the low 23 bits reach 0).
static void release(void* p) {
    if (p) {
        u32* rc = (u32*)((char*)p + 4);
        *rc = *rc - 1;
        if (!(*rc & 0x7FFFFF)) {
            fn_800590E4(p);
        }
    }
}

extern "C" void* fn_1_122D44(void* e, void* owner, s32 a1, void* a2) {
    char* p = (char*)e;
    FLD(void*, p, 0x00) = owner;
    FLD(void*, p, 0x04) = lbl_1_data_17A2C;
    FLD(s32, p, 0x08) = 0;
    FLD(f32, p, 0x0C) = lbl_1_rodata_16054;
    FLD(u8, p, 0x10) = 0;
    FLD(f32, p, 0x14) = lbl_1_rodata_16018;
    FLD(f32, p, 0x18) = lbl_1_rodata_16018;
    FLD(f32, p, 0x1C) = lbl_1_rodata_16018;
    FLD(s32, p, 0x20) = 0;
    FLD(u8, p, 0x24) = 0;
    FLD(void*, p, 0x04) = lbl_1_data_178AC;
    FLD(f32, p, 0x28) = lbl_1_rodata_16018;
    FLD(f32, p, 0x2C) = lbl_1_rodata_16018;
    FLD(f32, p, 0x30) = lbl_1_rodata_16018;
    FLD(void*, p, 0x34) = 0;

    void* pool = FLD(void*, lbl_1_bss_730, 0x58);
    FLD(void*, p, 0x34) = fn_80134B3C(pool);
    FLD(void*, p, 0x04) = lbl_1_data_1788C;
    FLD(void*, p, 0x38) = a2;
    FLD(void*, p, 0x3C) = 0;
    FLD(f32, p, 0x40) = lbl_1_rodata_160DC;
    FLD(f32, p, 0x44) = lbl_1_rodata_160DC;
    FLD(f32, p, 0x48) = lbl_1_rodata_16018;
    FLD(f32, p, 0x4C) = lbl_1_rodata_16018;
    FLD(f32, p, 0x50) = lbl_1_rodata_16018;
    FLD(f32, p, 0x54) = lbl_1_rodata_16018;
    FLD(f32, p, 0x58) = lbl_1_rodata_160A4;
    FLD(f32, p, 0x5C) = lbl_1_rodata_160A4;
    FLD(f32, p, 0x60) = lbl_1_rodata_16018;

    void* out = 0;
    fn_1_FCAF0(&out, lbl_1_bss_3B46C, a1 - 1);
    void* list = FLD(void*, FLD(void*, p, 0x34), 0x1C);
    s32 count = list ? FLD(s32, list, 0x8) : 0;
    for (s32 i = count - 1; i >= 0; i--) {
        void* item = 0;
        fn_8011302C(&item, FLD(void*, p, 0x34), i);
        release(item);
    }
    fn_80112E94(FLD(void*, p, 0x34), out);
    release(out);

    pool = FLD(void*, lbl_1_bss_730, 0x58);
    release(FLD(void*, p, 0x3C));
    FLD(void*, p, 0x3C) = fn_801134F8(pool);
    fn_80112E94(FLD(void*, p, 0x3C), FLD(void*, p, 0x34));

    char* base = (char*)lbl_1_data_16DB0;
    s32 k = a1 - 1;
    s32 off = (k == 0) ? 0x718 : (k == 1) ? 0x71C : (k == 2) ? 0x720 : 0x724;
    void* found = fn_1_9F9C(base + 0x120, base + off);
    FLD(void*, p, 0x70) = fn_1_11C7B0(owner, found, base + 0x138);

    f32 va[4];
    f32 vb[4];
    va[0] = lbl_1_rodata_16054;
    va[1] = lbl_1_rodata_16018;
    va[2] = lbl_1_rodata_16018;
    va[3] = lbl_1_rodata_16054;
    vb[0] = lbl_1_rodata_16054;
    vb[1] = lbl_1_rodata_16054;
    vb[2] = lbl_1_rodata_16018;
    vb[3] = lbl_1_rodata_16054;
    void* obj = FLD(void*, p, 0x70);
    fn_1_119C44(obj, vb, va);

    obj = FLD(void*, p, 0x70);
    pool = FLD(void*, p, 0x3C);
    void* r = TCALL(FnRetPtr, obj, 4, 0x14)(obj);
    fn_80112E94(pool, r);

    if (a2) {
        TCALL(FnObjPtr, p, 4, 0xC)(p, (char*)a2 + 0xE0);
        TCALL(FnMix, p, 4, 0x1C)(p, FLD(void*, a2, 0xF8), (char*)a2 + 0xEC, FLD(f32, a2, 0xFC));
    }
    return p;
}

extern "C" void* fn_1_122CD8(void* self, s32 a1, void* a2) {
    void* entry = VCALL(FnAlloc, self, 0x1C)(self, 0x74);
    if (entry != 0) {
        entry = fn_1_122D44(entry, self, a1, a2);
    }
    return entry;
}

extern "C" void fn_1_1230B0(void* self, f32* v) {
    fn_800A6EE0((char*)FLD(void*, self, 0x34) + 0x20, v);
    FLD(f32, self, 0x28) = v[0];
    FLD(f32, self, 0x2C) = v[1];
    FLD(f32, self, 0x30) = v[2];
    f32 w[3];
    w[0] = v[0] + lbl_1_rodata_1600C;
    w[1] = v[1] + lbl_1_rodata_160E0;
    w[2] = v[2] + lbl_1_rodata_16018;
    void* obj = FLD(void*, self, 0x70);
    TCALL(FnObjPtr, obj, 4, 0xC)(obj, w);
}

extern "C" void* fn_1_123164(void* obj, s32 flags) {
    if (obj == 0) {
        return 0;
    }
    char* o = (char*)obj;
    FLD(void*, o, 0x04) = lbl_1_data_178AC;
    release(FLD(void*, o, 0x34));
    FLD(void*, o, 0x34) = 0;
    FLD(void*, o, 0x04) = lbl_1_data_17A2C;
    if ((s16)flags > 0) {
        fn_80006E00(o);
    }
    return o;
}
