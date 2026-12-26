// main_rel unit .text 0x1240E4-0x12466C
typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef signed short s16;
typedef float f32;

#define FLD(T, p, off) (*(T*)((char*)(p) + (off)))
#define VCALL(T, obj, off) (*(T*)((char*)*(void**)(obj) + (off)))
#define TCALL(T, obj, tab, off) (*(T*)((char*)*(void**)((char*)(obj) + (tab)) + (off)))

typedef void* (*FnAlloc)(void*, s32);
typedef void* (*FnThisRet)(void*);
typedef void (*FnIdxBuf)(void*, s32, f32*);
typedef void (*FnVecOut)(void*, f32*);
typedef void (*FnObjArg)(void*, void*);
typedef void (*FnIntArg)(void*, s32);

extern "C" {
void fn_1_118F34(void* e, void* self, f32* a1, void* a2);
void* fn_80134B3C(void* pool);
void fn_80112E94(void* a, void* b);
void fn_800A66FC(f32* out, void* obj);
void fn_800A6EE0(f32* m, f32* v);
void fn_800590E4(void* p);
void fn_80006E00(void* p);
extern char lbl_1_data_174E8[];
extern char lbl_1_data_1784C[];
extern char lbl_1_data_1794C[];
extern char lbl_1_data_179EC[];
extern char lbl_1_data_17A2C[];
extern void* lbl_1_bss_730;
extern f32 lbl_1_rodata_16008;
extern f32 lbl_1_rodata_16018;
extern f32 lbl_1_rodata_16054;
extern f32 lbl_1_rodata_160B8;
extern f32 lbl_1_rodata_160F4;
extern f32 lbl_1_rodata_160F8;
}

// Drops one reference; frees when the low 23 bits of the count reach zero.
static void release(void* p) {
    if (p != 0) {
        u32 rc = FLD(u32, p, 4) - 1;
        FLD(u32, p, 4) = rc;
        if ((rc & 0x7FFFFF) == 0) {
            fn_800590E4(p);
        }
    }
}

extern "C" void* fn_1_124150(void* e, void* self, f32* a1, s32 a2) {
    fn_1_118F34(e, self, a1, lbl_1_data_174E8);
    FLD(void*, e, 0x04) = lbl_1_data_1784C;
    FLD(void*, e, 0x48) = 0;
    FLD(s32, e, 0x4C) = a2;
    FLD(u8, e, 0x50) = 0;
    FLD(u8, e, 0x51) = 1;
    FLD(f32, e, 0x54) = lbl_1_rodata_16054;
    FLD(f32, e, 0x58) = lbl_1_rodata_160F4;
    FLD(f32, e, 0x5C) = lbl_1_rodata_160F8;
    FLD(f32, e, 0x60) = lbl_1_rodata_160B8;

    f32 tmp[4];
    tmp[0] = lbl_1_rodata_16054;
    tmp[1] = lbl_1_rodata_16054;
    tmp[2] = lbl_1_rodata_16054;
    tmp[3] = lbl_1_rodata_16054;

    void* r25 = FLD(void*, FLD(void*, e, 0x28), 0x8);
    s32 n = FLD(s32, FLD(void*, r25, 0x20), 0x8);
    for (s32 i = 0; i < n; i++) {
        void* arr = FLD(void*, FLD(void*, r25, 0x20), 0x10);
        void* item = FLD(void*, arr, 4 * i);
        void* sub = FLD(void*, item, 0xC);
        void* flags = VCALL(FnThisRet, sub, 0x58)(sub);
        if (FLD(u32, flags, 0) & 0x4) {
            s32 cnt = FLD(s32, sub, 0xC);
            for (s32 j = 0; j < cnt; j++) {
                VCALL(FnIdxBuf, sub, 0x9C)(sub, j, tmp);
            }
        }
    }

    void* pool = FLD(void*, lbl_1_bss_730, 0x58);
    release(FLD(void*, e, 0x48));
    FLD(void*, e, 0x48) = fn_80134B3C(pool);
    fn_80112E94(FLD(void*, e, 0x48), FLD(void*, e, 0x2C));

    FLD(f32, e, 0x64) = a1[0];
    FLD(f32, e, 0x68) = a1[1];
    f32 k = lbl_1_rodata_16008;
    f32 zero = lbl_1_rodata_16018;

    f32 outv[16];
    fn_800A66FC(outv, FLD(void*, e, 0x28));
    f32 f4 = k * -FLD(f32, e, 0x68);
    f32 f3 = k * -FLD(f32, e, 0x64);
    f32 vec[3];
    vec[0] = f3 - FLD(f32, e, 0x30);
    vec[1] = f4 - FLD(f32, e, 0x34);
    vec[2] = zero - FLD(f32, e, 0x38);
    FLD(f32, e, 0x30) = f3;
    FLD(f32, e, 0x34) = f4;
    FLD(f32, e, 0x38) = zero;
    fn_800A6EE0(outv, vec);

    s32 n2 = FLD(s32, FLD(void*, r25, 0x20), 0x8);
    for (s32 i = 0; i < n2; i++) {
        void* arr = FLD(void*, FLD(void*, r25, 0x20), 0x10);
        void* item = FLD(void*, arr, 4 * i);
        VCALL(FnVecOut, item, 0x78)(item, outv);
    }

    FLD(f32, e, 0x30) = zero;
    FLD(f32, e, 0x34) = zero;
    FLD(f32, e, 0x38) = zero;
    return e;
}

extern "C" void* fn_1_1240E4(void* self, f32* a1, s32 a2) {
    void* entry = VCALL(FnAlloc, self, 0x1C)(self, 0x78);
    if (entry != 0) {
        entry = fn_1_124150(entry, self, a1, a2);
    }
    return entry;
}

extern "C" void* fn_1_1243CC(void* self, s32 flags) {
    void* o = self;
    if (o != 0) {
        FLD(void*, o, 0x4) = lbl_1_data_1794C;
        release(FLD(void*, o, 0x48));
        FLD(void*, o, 0x48) = 0;

        // Four sub-objects at +0x4C..+0x58: call the table at +4 slot 0x8 with -1, then slot 0x2C.
        for (s32 k = 0; k < 4; k++) {
            void* sub = FLD(void*, o, 0x4C + 4 * k);
            TCALL(FnIntArg, sub, 4, 0x8)(sub, -1);
            void* obj = *(void**)sub;
            VCALL(FnObjArg, obj, 0x2C)(obj, sub);
        }

        FLD(void*, o, 0x4) = lbl_1_data_179EC;
        release(FLD(void*, o, 0x28));
        FLD(void*, o, 0x28) = 0;
        release(FLD(void*, o, 0x2C));
        FLD(void*, o, 0x2C) = 0;
        release(FLD(void*, o, 0x3C));
        FLD(void*, o, 0x4) = lbl_1_data_17A2C;
    }
    if ((s16)flags > 0) {
        fn_80006E00(o);
    }
    return o;
}
