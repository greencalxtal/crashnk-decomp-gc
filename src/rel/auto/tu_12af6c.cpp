// main_rel unit .text 0x12AF6C-0x12B22C
// Post-race group: slides toward its target and updates its children.
typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;
typedef double f64;

#define FLD(T, p, off) (*(T*)((char*)(p) + (off)))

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
extern f32 lbl_1_rodata_16018;   // 0.0
extern f32 lbl_1_rodata_16054;   // 1.0
extern f32 lbl_1_rodata_16058;   // 0.001 (ms to s)
extern f64 lbl_1_rodata_16060;   // 0.5
extern f64 lbl_1_rodata_16068;   // 3.0 (Newton step constant)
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

extern "C" void fn_1_12AF6C(char* self, s32 dt) {
    slide(self, dt);
    for (s32 i = 0; i < FLD(s32, self, 0x58); i++) {
        ((Node*)FLD(void*, self, 0x38 + i * 4))->update(dt);
    }
}
