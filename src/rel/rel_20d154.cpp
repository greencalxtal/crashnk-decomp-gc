// REL unit .text 0x20D154..0x20D328: builds the two texture matrices of the
// attributes at +0x40/+0x44 (see rel_20ca74) and runs the base render.
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned long u32;
typedef float f32;

struct Node {
    void** vt;  // 0x0
    u32 rc;     // 0x4
};

extern "C" void fn_800590E4(void* object);

static inline void release(Node* o) {
    if (o != 0) {
        o->rc = o->rc - 1;
        if ((o->rc & 0x7FFFFF) == 0) fn_800590E4(o);
    }
}

struct M44 {
    f32 m[4][4];
};

struct Vec3 {
    f32 x, y, z;
};

struct Self {
    u8 pad00[0x40];
    Node* attr[2];  // 0x40
};

extern "C" {
extern const f32 lbl_1_rodata_176A0;  // -1
extern const f32 lbl_1_rodata_176A4;  // 1
extern const f32 lbl_1_rodata_176A8;  // 0
extern const f32 lbl_1_rodata_176AC;  // 0.5
extern f32 lbl_1_data_2EAE0;
extern M44 lbl_802399F0;  // identity
void fn_800A66FC(M44* m);
void fn_800A6E3C(M44* dst, const M44* src);
void fn_800A67F4(M44* out, M44* a, M44* b);
void fn_800A70D8(M44* m, const Vec3* diagonal);
void fn_800A6EE0(M44* m, const Vec3* t);
s32 fn_801271E4(Self* self, void* arg);
}

extern "C" s32 fn_1_20D154(Self* self, void* arg) {
    M44 step;
    M44 result;
    fn_800A66FC(&step);
    fn_800A66FC(&result);
    for (s32 i = 0; i < 2; i++) {
        fn_800A6E3C(&result, &lbl_802399F0);
        fn_800A6E3C(&step, &lbl_802399F0);
        result.m[3][2] = i == 1 ? lbl_1_rodata_176A0 : lbl_1_rodata_176A4;
        step.m[0][0] = lbl_1_rodata_176A0;
        step.m[1][1] = lbl_1_rodata_176A0;
        fn_800A67F4(&result, &result, &step);
        fn_800A6E3C(&step, &lbl_802399F0);
        step.m[2][3] = lbl_1_rodata_176A4;
        step.m[3][3] = lbl_1_rodata_176A8;
        fn_800A67F4(&result, &result, &step);
        fn_800A6E3C(&step, &lbl_802399F0);
        Vec3 scale;
        scale.z = lbl_1_rodata_176A4;
        scale.x = scale.y = lbl_1_rodata_176AC + lbl_1_data_2EAE0;
        fn_800A70D8(&step, &scale);
        Vec3 offset;
        offset.x = lbl_1_rodata_176AC;
        offset.y = lbl_1_rodata_176AC;
        offset.z = lbl_1_rodata_176A8;
        fn_800A6EE0(&step, &offset);
        fn_800A67F4(&result, &result, &step);
        ((void (*)(Node*, M44*))self->attr[i]->vt[0x74 / 4])(self->attr[i], &result);
    }
    return fn_801271E4(self, arg);
}
