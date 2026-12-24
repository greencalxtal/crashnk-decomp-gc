// ig unit .text 0x800F9738-0x800F9A64: orientation matrix of a billboard-like transform.
#include "fake_tgmath.h"

typedef signed long s32;

struct V3_800f9738 {
    float x, y, z;
};

extern "C" {
void fn_800A6EFC(const void* matrix, V3_800f9738* outTranslation);
void fn_800A6EE0(void* matrix, const V3_800f9738* translation);
void fn_800AD880(V3_800f9738* out, const void* v, const void* matrix);
void fn_800AD72C(V3_800f9738* out, const V3_800f9738* a, const V3_800f9738* b);
void fn_800F8FB4(void* matrix, const V3_800f9738* up, const V3_800f9738* dir);
extern const float lbl_801E79F0;  // 0.0f
extern const float lbl_801E7A08;  // 1.0f
}

static inline void normalize(V3_800f9738& v) {
    float scale = lbl_801E7A08 / sqrtf(v.x * v.x + v.y * v.y + v.z * v.z);
    v.x *= scale;
    v.y *= scale;
    v.z *= scale;
}

// axisMode (self+0x20): 1 = local axis at +0x24, 2 = +Y made orthogonal to the
// view direction, 3 = camera Y axis, 0 and others = +Y.
extern "C" void fn_800F9738(char* self, void* out, const void* world, const char* camera) {
    V3_800f9738 pos;
    V3_800f9738 up;
    V3_800f9738 offset;
    V3_800f9738 dir;
    V3_800f9738 side;
    fn_800A6EFC(world, &pos);
    fn_800AD880(&offset, self + 0x30, world);
    pos.x += offset.x;
    pos.y += offset.y;
    pos.z += offset.z;
    dir.x = *(const float*)(camera + 0x30) - pos.x;
    dir.y = *(const float*)(camera + 0x34) - pos.y;
    dir.z = *(const float*)(camera + 0x38) - pos.z;
    switch (*(s32*)(self + 0x20)) {
    case 1:
        fn_800AD880(&up, self + 0x24, world);
        break;
    case 2:
        up.x = lbl_801E79F0;
        up.y = lbl_801E7A08;
        up.z = lbl_801E79F0;
        fn_800AD72C(&side, &up, &dir);
        fn_800AD72C(&up, &dir, &side);
        break;
    case 3:
        // Retail leaves `up` uninitialised when there is no camera.
        if (camera != 0) {
            V3_800f9738 axis;
            axis.x = lbl_801E79F0;
            axis.y = lbl_801E7A08;
            axis.z = lbl_801E79F0;
            fn_800AD880(&axis, &axis, camera);
            V3_800f9738 cross;
            fn_800AD72C(&cross, &axis, &dir);
            normalize(cross);
            fn_800AD72C(&up, &dir, &cross);
            normalize(up);
        }
        break;
    case 0:
    default:
        up.x = lbl_801E79F0;
        up.y = lbl_801E7A08;
        up.z = lbl_801E79F0;
        break;
    }
    fn_800F8FB4(out, &up, &dir);
    fn_800A6EE0(out, &pos);
}
