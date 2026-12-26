// REL unit .text 0x118ABC-0x1196C0 (fn_1_118ABC .. fn_1_1193F4): post-race screen
// objects. Offsets, vtable slots and call arguments follow the retail asm; objects
// are accessed by byte offset so the layout stays the retail one.
typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef signed short s16;
typedef float f32;
typedef double f64;

#define VCALL(T, obj, off) (*(T*)((char*)*(void**)(obj) + (off)))
#define TCALL(T, obj, tab, off) (*(T*)((char*)*(void**)((char*)(obj) + (tab)) + (off)))
#define FLD(T, p, off) (*(T*)((char*)(p) + (off)))

typedef void* (*FnRetPtr)(void*);
typedef void* (*FnAlloc)(void*, u32);
typedef void (*FnObjInt)(void*, s32);
typedef void (*FnObjPtr)(void*, void*);
typedef void (*FnIdxPtr)(void*, s32, void*);

extern "C" {
void fn_1_13A2DC(char* buf, s32 n, const char* fmt, ...);
void fn_1_13A368(char* dst, const char* src, int size);
void* fn_1_1B18D4(char* a);
void* fn_1_1B196C(void* a);
void fn_1_E96E8(void* out, s32 a, void* b);
void fn_80006E00(void* p);
void fn_800590E4(void* p);
void fn_8005B9F8(void* list, void* value);
void* fn_80089144(void* pool);
void* fn_80089F80(void* pool);
void* fn_80098284(void* pool);
void* fn_8009ACD8(void* pool);
void fn_800A66FC(void* m, void* v);
void fn_800A6EE0(void* m, void* v);
void* fn_800F5AD0(void* a);
void fn_80112E94(void* a, void* b);
void fn_8014E7E4(void* image, f32* size);
void fn_8014E830(void* image, f32* uv0, f32* uv1);
void* fn_8014EBA0(void* ctx);
char* strrchr(const char* str, int chr);
void fn_1_119E30(void* self, f32* v);
void fn_1_119C44(void* self, void* a, void* b);

extern void* lbl_1_bss_730;
extern s32 lbl_1_bss_3B46C;
extern char lbl_1_data_16DB0[];
extern char lbl_1_data_16EA0[];
extern char lbl_1_data_179EC[];
extern char lbl_1_data_17A0C[];
extern char lbl_1_data_17A2C[];
extern f32 lbl_1_rodata_16018;   // 0.0
extern f32 lbl_1_rodata_16048;   // 320.0 (screen size x)
extern f32 lbl_1_rodata_1604C;   // 240.0 (screen size y)
extern f32 lbl_1_rodata_16050;   // 1.3
extern f32 lbl_1_rodata_16054;   // 1.0
extern f32 lbl_1_rodata_16058;   // 0.001 (ms to s)
extern f64 lbl_1_rodata_16060;   // 0.5
extern f64 lbl_1_rodata_16068;   // 3.0 (Newton step constant)
}

static void release(void* p) {
    if (p) {
        u32* rc = (u32*)((char*)p + 4);
        *rc = *rc - 1;
        if (!(*rc & 0x7FFFFF)) {
            fn_800590E4(p);
        }
    }
}

extern "C" void* fn_1_118BD8(char* a, char* self);
extern "C" void* fn_1_118F34(char* a, void* owner, f32* size, char* name);

extern "C" void fn_1_118ABC(char* self, f32* v) {
    f32 dv[3];
    f32 m[16];
    dv[0] = v[0] - FLD(f32, self, 0x30);
    dv[1] = v[1] - FLD(f32, self, 0x34);
    dv[2] = v[2] - FLD(f32, self, 0x38);
    FLD(f32, self, 0x30) = v[0];
    FLD(f32, self, 0x34) = v[1];
    FLD(f32, self, 0x38) = v[2];
    // r4 is not reloaded before the call: fn_800A66FC gets the input vector v.
    fn_800A66FC(m, v);
    fn_800A6EE0(m, dv);
    void* b = FLD(void*, FLD(void*, self, 0x28), 8);
    s32 count = FLD(s32, FLD(void*, b, 0x20), 8);
    for (s32 i = 0; i < count; i++) {
        void* item = *(void**)((char*)FLD(void*, FLD(void*, b, 0x20), 0x10) + i * 4);
        VCALL(FnObjPtr, item, 0x78)(item, m);
    }
}

extern "C" void* fn_1_118B84(char* self) {
    void* r = VCALL(FnAlloc, self, 0x1C)(self, 0x4C);
    if (r) {
        r = fn_1_118BD8((char*)r, self);
    }
    return r;
}

extern "C" void* fn_1_118BD8(char* a, char* self) {
    f32 v2[2];
    f32 q[4];
    v2[0] = lbl_1_rodata_16048;
    v2[1] = lbl_1_rodata_1604C;
    fn_1_118F34(a, self, v2, lbl_1_data_16EA0);
    FLD(void*, a, 4) = lbl_1_data_17A0C;
    FLD(f32, a, 0x48) = lbl_1_rodata_16050;
    q[0] = q[1] = q[2] = q[3] = lbl_1_rodata_16054;
    void* a28 = FLD(void*, a, 0x28);
    void* t26 = FLD(void*, a28, 8);
    s32 count = FLD(s32, FLD(void*, t26, 0x20), 8);
    for (s32 i = 0; i < count; i++) {
        void* item = *(void**)((char*)FLD(void*, FLD(void*, t26, 0x20), 0x10) + i * 4);
        void* o = FLD(void*, item, 0xC);
        u32 flags = *(u32*)VCALL(FnRetPtr, o, 0x58)(o);
        if (flags & 4) {
            s32 n = FLD(s32, o, 0xC);
            for (s32 j = 0; j < n; j++) {
                VCALL(FnIdxPtr, o, 0x9C)(o, j, q);
            }
        }
    }
    void* pool = FLD(void*, lbl_1_bss_730, 0x58);
    void* x = fn_80089F80(pool);
    VCALL(FnObjInt, x, 0x74)(x, 1);
    void* y = fn_80089144(pool);
    VCALL(FnObjInt, y, 0x74)(y, 4);
    VCALL(FnObjInt, y, 0x78)(y, 5);
    void* list = FLD(void*, FLD(void*, a, 0x2C), 0x20);
    fn_8005B9F8(list, x);
    list = FLD(void*, FLD(void*, a, 0x2C), 0x20);
    fn_8005B9F8(list, y);
    release(y);
    release(x);
    return a;
}

extern "C" void* fn_1_118DD8(char* self, s32 flags) {
    if (self) {
        FLD(void*, self, 4) = lbl_1_data_179EC;
        release(FLD(void*, self, 0x28));
        FLD(void*, self, 0x28) = 0;
        release(FLD(void*, self, 0x2C));
        FLD(void*, self, 0x2C) = 0;
        release(FLD(void*, self, 0x3C));
        FLD(void*, self, 4) = lbl_1_data_17A2C;
        if ((s16)flags > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}

extern "C" void* fn_1_118F34(char* a, void* owner, f32* size, char* name) {
    FLD(void*, a, 0) = owner;
    FLD(s32, a, 8) = 0;
    FLD(f32, a, 0xC) = lbl_1_rodata_16054;
    FLD(u8, a, 0x10) = 0;
    FLD(f32, a, 0x14) = lbl_1_rodata_16018;
    FLD(f32, a, 0x18) = lbl_1_rodata_16018;
    FLD(f32, a, 0x1C) = lbl_1_rodata_16018;
    FLD(s32, a, 0x20) = 0;
    FLD(u8, a, 0x24) = 0;
    FLD(void*, a, 4) = lbl_1_data_17A2C;
    FLD(void*, a, 4) = lbl_1_data_179EC;
    FLD(void*, a, 0x28) = 0;
    FLD(void*, a, 0x2C) = 0;
    FLD(f32, a, 0x30) = lbl_1_rodata_16018;
    FLD(f32, a, 0x34) = lbl_1_rodata_16018;
    FLD(f32, a, 0x38) = lbl_1_rodata_16018;
    FLD(void*, a, 0x3C) = 0;
    FLD(f32, a, 0x40) = size[0];
    FLD(f32, a, 0x44) = size[1];

    void* pool = FLD(void*, lbl_1_bss_730, 0x58);
    release(FLD(void*, a, 0x28));
    FLD(void*, a, 0x28) = fn_8014EBA0(pool);
    fn_8014E7E4(FLD(void*, a, 0x28), size);

    pool = FLD(void*, lbl_1_bss_730, 0x58);
    release(FLD(void*, a, 0x3C));
    FLD(void*, a, 0x3C) = fn_80098284(pool);
    void* y = fn_8009ACD8(pool);
    VCALL(FnObjInt, y, 0x74)(y, 1);

    pool = FLD(void*, lbl_1_bss_730, 0x58);
    release(FLD(void*, a, 0x2C));
    FLD(void*, a, 0x2C) = fn_800F5AD0(pool);
    fn_8005B9F8(FLD(void*, FLD(void*, a, 0x2C), 0x20), FLD(void*, a, 0x3C));
    fn_8005B9F8(FLD(void*, FLD(void*, a, 0x2C), 0x20), y);
    fn_80112E94(FLD(void*, a, 0x2C), FLD(void*, FLD(void*, a, 0x28), 8));

    char buf40[0x80];
    char bufC0[0x80];
    char buf140[0x80];
    char buf1C0[0x80];
    char* path = 0;
    void* res = fn_1_1B18D4(name);
    if (res) {
        path = name;
    } else {
        fn_1_13A368(buf40, name, 0x80);
        char* dot = strrchr(buf40, 0x2E);
        if (dot) {
            *dot = 0;
        }
        fn_1_13A2DC(bufC0, 0x80, lbl_1_data_16DB0 + 0xF8, buf40, lbl_1_data_16DB0 + 0x100);
        fn_1_13A2DC(buf140, 0x80, lbl_1_data_16DB0 + 0xF8, buf40, lbl_1_data_16DB0 + 0x104);
        res = fn_1_1B18D4(bufC0);
        if (res) {
            path = bufC0;
        } else {
            res = fn_1_1B18D4(buf140);
            if (res) {
                path = buf140;
            }
        }
    }
    if (res) {
        VCALL(FnObjPtr, FLD(void*, a, 0x3C), 0x78)(FLD(void*, a, 0x3C), FLD(void*, res, 0xC));
    } else {
        void* sp8 = 0;
        fn_1_E96E8(&sp8, lbl_1_bss_3B46C, name);
        release(sp8);
        VCALL(FnObjPtr, FLD(void*, a, 0x3C), 0x78)(FLD(void*, a, 0x3C), sp8);
        path = name;
    }

    char* p = strrchr(path, 0x5C);
    if (!p) {
        p = strrchr(path, 0x2F);
    }
    if (p) {
        fn_1_13A2DC(buf1C0, 0x80, lbl_1_data_16DB0 + 0x108, p + 1);
        path = buf1C0;
    }

    void* q = fn_1_1B196C(path);
    if (q) {
        f32 uv0[2];
        f32 uv1[2];
        uv0[0] = FLD(f32, q, 0x0);
        uv0[1] = FLD(f32, q, 0xC);
        uv1[0] = FLD(f32, q, 0x8);
        uv1[1] = FLD(f32, q, 0x4);
        fn_8014E830(FLD(void*, a, 0x28), uv0, uv1);
    } else {
        f32 uv0[2];
        f32 uv1[2];
        uv0[0] = lbl_1_rodata_16018;
        uv0[1] = lbl_1_rodata_16054;
        uv1[0] = lbl_1_rodata_16054;
        uv1[1] = lbl_1_rodata_16018;
        fn_8014E830(FLD(void*, a, 0x28), uv0, uv1);
    }

    f32 w[4];
    w[0] = w[1] = w[2] = w[3] = lbl_1_rodata_16054;
    void* t26 = FLD(void*, FLD(void*, a, 0x28), 8);
    s32 count = FLD(s32, FLD(void*, t26, 0x20), 8);
    for (s32 i = 0; i < count; i++) {
        void* item = *(void**)((char*)FLD(void*, FLD(void*, t26, 0x20), 0x10) + i * 4);
        void* o = FLD(void*, item, 0xC);
        u32 flags = *(u32*)VCALL(FnRetPtr, o, 0x58)(o);
        if (flags & 4) {
            s32 n = FLD(s32, o, 0xC);
            for (s32 j = 0; j < n; j++) {
                VCALL(FnIdxPtr, o, 0x9C)(o, j, w);
            }
        }
    }
    release(y);
    return a;
}

extern "C" void fn_1_1193F4(char* self, s32 dt) {

    if (FLD(s32, self, 8) > 0) {
        FLD(s32, self, 8) = FLD(s32, self, 8) - dt;
        if (FLD(s32, self, 8) <= 0) {
            FLD(u8, self, 0x10) = 1;
            FLD(s32, self, 8) = 0;
        }
    }
    if (FLD(u8, self, 0x10) != 0) {
        f32 dtf = (f32)dt;
        f32 step = FLD(f32, self, 0xC) * (lbl_1_rodata_16058 * dtf);
        f32 x = FLD(f32, self, 0x14);
        f32 y = FLD(f32, self, 0x18);
        f32 z = FLD(f32, self, 0x1C);
        void* pos = TCALL(FnRetPtr, self, 4, 0x10)(self);
        x = x - FLD(f32, pos, 0);
        y = y - FLD(f32, pos, 4);
        z = z - FLD(f32, pos, 8);
        f32 d2 = (x * x + y * y) + z * z;
        f32 d = d2;
        if (d2 > lbl_1_rodata_16018) {
            f64 r = __frsqrte(d2);
            r = (lbl_1_rodata_16060 * r) * (lbl_1_rodata_16068 - d2 * (r * r));
            r = (lbl_1_rodata_16060 * r) * (lbl_1_rodata_16068 - d2 * (r * r));
            r = (lbl_1_rodata_16060 * r) * (lbl_1_rodata_16068 - d2 * (r * r));
            d = (f32)(d2 * r);
        }
        f32 inv = lbl_1_rodata_16054 / d;
        x = x * inv;
        y = y * inv;
        z = z * inv;
        if (d > step) {
            FLD(u8, self, 0x24) = 1;
            x = x * step;
            y = y * step;
            z = z * step;
            void* p2 = TCALL(FnRetPtr, self, 4, 0x10)(self);
            f32 sv[3];
            sv[0] = x + FLD(f32, p2, 0);
            sv[1] = y + FLD(f32, p2, 4);
            sv[2] = z + FLD(f32, p2, 8);
            TCALL(FnObjPtr, self, 4, 0xC)(self, sv);
            FLD(u8, self, 0x24) = 0;
        } else {
            FLD(u8, self, 0x24) = 1;
            TCALL(FnObjPtr, self, 4, 0xC)(self, self + 0x14);
            FLD(u8, self, 0x24) = 0;
            FLD(u8, self, 0x10) = 0;
        }
    }
    void* o = FLD(void*, self, 0x38);
    TCALL(FnObjInt, o, 4, 0x18)(o, dt);
    o = FLD(void*, self, 0x3C);
    TCALL(FnObjInt, o, 4, 0x18)(o, dt);
    o = FLD(void*, self, 0x40);
    TCALL(FnObjInt, o, 4, 0x18)(o, dt);
}
