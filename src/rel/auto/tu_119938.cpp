// main_rel unit .text 0x119938-0x11B6E0: post-race screen objects. The updates
// share one "slide toward target" step, then forward dt to their children.
// Objects are accessed by byte offset so the layout stays the retail one.
typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;
typedef double f64;

#define TCALL(T, obj, tab, off) (*(T*)((char*)*(void**)((char*)(obj) + (tab)) + (off)))
#define FLD(T, p, off) (*(T*)((char*)(p) + (off)))

typedef void* (*FnRetPtr)(void*);
typedef void (*FnIdxPtr)(void*, s32, void*);

struct Vec3f {
    f32 x, y, z;
};

// vtable pointer at +4; slots: 0xC set position, 0x10 get position, 0x18 update.
struct Node {
    u32 f0;
    virtual void v08();
    virtual void setPos(void* pos);
    virtual Vec3f* getPos();
    virtual void v14();
    virtual void update(s32 dt);
};

extern "C" {
void fn_1_119C44(void* self, void* a, void* b);
void fn_1_119E30(void* self, f32* v);
void fn_1_1E423C(void* a, void* b);
void fn_1_6C0D8(void* stream);
void fn_800590E4(void* p);
void fn_8005B9F8(void* list, void* value);
void fn_8005BAB8(void* list, s32 newCount);
void fn_80112E94(void* a, void* b);
void fn_8011302C(void** a, void* b, s32 c);

extern f32 lbl_1_rodata_16018;   // 0.0
extern f32 lbl_1_rodata_16054;   // 1.0
extern f32 lbl_1_rodata_16058;   // 0.001 (ms to s)
extern f64 lbl_1_rodata_16060;   // 0.5
extern f64 lbl_1_rodata_16068;   // 3.0 (Newton step constant)
extern f32 lbl_1_rodata_16070;   // colour scale
}

// +8 delay (ms), +0xC speed, +0x10 moving, +0x14 target, +0x24 guard flag.
static inline void slide(char* self, s32 dt) {
    if (FLD(s32, self, 8) > 0) {
        FLD(s32, self, 8) = FLD(s32, self, 8) - dt;
        if (FLD(s32, self, 8) <= 0) {
            FLD(u8, self, 0x10) = 1;
            FLD(s32, self, 8) = 0;
        }
    }
    if (FLD(u8, self, 0x10) != 0) {
        f32 speed = FLD(f32, self, 0xC);
        Vec3f v;
        v.x = FLD(f32, self, 0x14);
        v.y = FLD(f32, self, 0x18);
        v.z = FLD(f32, self, 0x1C);
        f32 dtf = (f32)dt;
        f32 step = speed * (lbl_1_rodata_16058 * dtf);
        Vec3f* pos = (Vec3f*)((Node*)self)->getPos();
        v.x -= pos->x;
        v.y -= pos->y;
        v.z -= pos->z;
        f32 d2 = v.x * v.x + v.y * v.y + v.z * v.z;
        f32 d = d2;
        if (d2 > lbl_1_rodata_16018) {
            f64 r = __frsqrte(d2);
            r = (lbl_1_rodata_16060 * r) * (lbl_1_rodata_16068 - d2 * (r * r));
            r = (lbl_1_rodata_16060 * r) * (lbl_1_rodata_16068 - d2 * (r * r));
            r = (lbl_1_rodata_16060 * r) * (lbl_1_rodata_16068 - d2 * (r * r));
            volatile f32 root = (f32)(d2 * r);
            d = root;
        }
        f32 inv = lbl_1_rodata_16054 / d;
        v.x *= inv;
        v.y *= inv;
        v.z *= inv;
        if (d <= step) {
            FLD(u8, self, 0x24) = 1;
            ((Node*)self)->setPos(self + 0x14);
            FLD(u8, self, 0x24) = 0;
            FLD(u8, self, 0x10) = 0;
        } else {
            FLD(u8, self, 0x24) = 1;
            v.x *= step;
            v.y *= step;
            v.z *= step;
            Vec3f* p = (Vec3f*)((Node*)self)->getPos();
            v.x += p->x;
            v.y += p->y;
            v.z += p->z;
            ((Node*)self)->setPos(&v);
            FLD(u8, self, 0x24) = 0;
        }
    }
}

static inline void update(void* o, s32 dt) {
    ((Node*)o)->update(dt);
}

static inline void updateIf(void* o, s32 dt) {
    if (o) {
        update(o, dt);
    }
}

extern "C" void fn_1_119938(char* self, s32 dt) {
    slide(self, dt);
    // +0x64 blink timer: sign is the phase, +0x68 the period.
    if (FLD(s32, self, 0x64) > 0) {
        FLD(s32, self, 0x64) = FLD(s32, self, 0x64) - dt;
        if (FLD(s32, self, 0x64) <= 0) {
            f32 white[4];
            FLD(s32, self, 0x64) = -FLD(s32, self, 0x68);
            white[0] = lbl_1_rodata_16054;
            white[1] = lbl_1_rodata_16054;
            white[2] = lbl_1_rodata_16054;
            white[3] = lbl_1_rodata_16054;
            fn_1_119E30(self, white);
        }
    } else if (FLD(s32, self, 0x64) < 0) {
        FLD(s32, self, 0x64) = FLD(s32, self, 0x64) + dt;
        if (FLD(s32, self, 0x64) >= 0) {
            FLD(s32, self, 0x64) = FLD(s32, self, 0x68);
            fn_1_119C44(self, self + 0x40, self + 0x50);
        }
    }
}

static inline u32 packColor(const f32* c) {
    f32 k = lbl_1_rodata_16070;
    return (u32)(s32)(k * c[0]) | ((u32)(s32)(k * c[1]) << 8) |
           ((u32)(s32)(k * c[2]) << 16) | ((u32)(s32)(k * c[3]) << 24);
}

extern "C" void fn_1_119C44(void* self, void* a, void* b) {
    u32 col[2];
    col[0] = packColor((f32*)a);
    col[1] = packColor((f32*)b);
    fn_1_1E423C(FLD(void*, self, 0x28), col);
    fn_8005BAB8(FLD(void*, FLD(void*, self, 0x2C), 0x20), 0);
    void* src = FLD(void*, FLD(void*, self, 0x28), 0x30);
    if (src) {
        void* list = FLD(void*, src, 0x14);
        for (s32 i = 0; i < FLD(s32, list, 8); i++) {
            fn_8005B9F8(FLD(void*, FLD(void*, self, 0x2C), 0x20), FLD(void**, list, 0x10)[i]);
        }
    }
    void* children = FLD(void*, FLD(void*, self, 0x2C), 0x1C);
    s32 n = children ? FLD(s32, children, 8) : 0;
    for (s32 i = n - 1; i >= 0; i--) {
        void* child;
        fn_8011302C(&child, FLD(void*, self, 0x2C), i);
        if (child) {
            FLD(u32, child, 4) = FLD(u32, child, 4) - 1;
            if (!(FLD(u32, child, 4) & 0x7FFFFF)) {
                fn_800590E4(child);
            }
        }
    }
    fn_80112E94(FLD(void*, self, 0x2C), FLD(void*, FLD(void*, self, 0x28), 8));
}

#pragma dont_inline on
extern "C" void fn_1_119E30(void* self, f32* v) {
    fn_1_119C44(self, v, v);
}
#pragma dont_inline reset

extern "C" void fn_1_119E54(char* self, s32 dt) {
    slide(self, dt);
    // +0x48 alpha, fading out.
    if (FLD(f32, self, 0x48) > lbl_1_rodata_16018) {
        FLD(f32, self, 0x48) = FLD(f32, self, 0x48) - lbl_1_rodata_16058 * (f32)dt;
        if (FLD(f32, self, 0x48) < lbl_1_rodata_16018) {
            FLD(f32, self, 0x48) = lbl_1_rodata_16018;
        }
        f32 alpha = FLD(f32, self, 0x48);
        if (alpha < lbl_1_rodata_16054) {
            f32 col[4];
            col[0] = lbl_1_rodata_16054;
            col[1] = lbl_1_rodata_16054;
            col[2] = lbl_1_rodata_16054;
            col[3] = alpha;
            void* owner = FLD(void*, FLD(void*, self, 0x28), 8);
            s32 count = FLD(s32, FLD(void*, owner, 0x20), 8);
            for (s32 i = 0; i < count; i++) {
                void* obj = FLD(void*, FLD(void**, FLD(void*, owner, 0x20), 0x10)[i], 0xC);
                u32* flags = (u32*)TCALL(FnRetPtr, obj, 0, 0x58)(obj);
                if (*flags & 4) {
                    s32 n = FLD(s32, obj, 0xC);
                    for (s32 j = 0; j < n; j++) {
                        TCALL(FnIdxPtr, obj, 0, 0x9C)(obj, j, col);
                    }
                }
            }
        }
    }
}

extern "C" void fn_1_11A1E4(char* self, s32 dt) {
    slide(self, dt);
    updateIf(FLD(void*, self, 0x3C), dt);
    updateIf(FLD(void*, self, 0x40), dt);
    updateIf(FLD(void*, self, 0x44), dt);
}

extern "C" void fn_1_11A4C8(char* self, s32 dt) {
    slide(self, dt);
    for (s32 i = 0; i < 5; i++) {
        update(FLD(void*, self, 0x3C + i * 4), dt);
    }
    update(FLD(void*, self, 0x50), dt);
    updateIf(FLD(void*, self, 0x58), dt);
    updateIf(FLD(void*, self, 0x54), dt);
    update(FLD(void*, self, 0x5C), dt);
    updateIf(FLD(void*, self, 0x60), dt);
}

extern "C" void fn_1_11A810(char* self, s32 dt) {
    slide(self, dt);
    update(FLD(void*, self, 0x4C), dt);
    update(FLD(void*, self, 0x50), dt);
    update(FLD(void*, self, 0x54), dt);
    update(FLD(void*, self, 0x58), dt);
}

extern "C" void fn_1_11AAF4(char* self, s32 dt) {
    slide(self, dt);
    updateIf(FLD(void*, self, 0x3C), dt);
    updateIf(FLD(void*, self, 0x40), dt);
    updateIf(FLD(void*, self, 0x44), dt);
    updateIf(FLD(void*, self, 0x48), dt);
}

extern "C" void fn_1_11ADF8(char* self, s32 dt) {
    slide(self, dt);
    updateIf(FLD(void*, self, 0x40), dt);
    updateIf(FLD(void*, self, 0x44), dt);
    updateIf(FLD(void*, self, 0x48), dt);
    updateIf(FLD(void*, self, 0x4C), dt);
}

extern "C" void fn_1_11B0FC(char* self, s32 dt) {
    slide(self, dt);
    updateIf(FLD(void*, self, 0x3C), dt);
    updateIf(FLD(void*, self, 0x40), dt);
    updateIf(FLD(void*, self, 0x44), dt);
    updateIf(FLD(void*, self, 0x48), dt);
    updateIf(FLD(void*, self, 0x4C), dt);
    updateIf(FLD(void*, self, 0x50), dt);
    updateIf(FLD(void*, self, 0x54), dt);
}

extern "C" void fn_1_11B460(char* self, s32 dt) {
    slide(self, dt);
    fn_1_6C0D8(FLD(void*, self, 0x38));
}
