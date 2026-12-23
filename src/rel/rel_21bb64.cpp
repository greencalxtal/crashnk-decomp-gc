// REL unit .text 0x21BB64..0x21BF4C: orientation of an arc segment and the
// forwarding methods of its two-child wrapper.
#include "fake_tgmath.h"

typedef unsigned long u32;
typedef signed long s32;

struct V3_21bb64 {
    float x, y, z;
};

extern "C" {
void fn_800A6EFC(const void* matrix, V3_21bb64* outTranslation);
void fn_800A6EE0(void* matrix, const V3_21bb64* translation);
void fn_800AD880(V3_21bb64* out, const void* v, const void* matrix);
void fn_800AD72C(V3_21bb64* out, const V3_21bb64* a, const V3_21bb64* b);
void fn_1_21B3B8(void* matrix, V3_21bb64* up, V3_21bb64* dir);
void fn_800980E0(void* self);
void fn_80098118(void* self, void* arg);
void fn_800E8744(void* list, s32 item, s32 layer);
s32 fn_800E9880(void* list, s32 layer);
extern float lbl_1_rodata_17868;  // 0.0f
extern float lbl_1_rodata_17880;  // 1.0f
}

// axisMode (self+0x20): 1 = local axis at +0x24, 3 = camera axis crossed with
// the view direction, 2 and others = +Y.
extern "C" void fn_1_21BB64(char* self, void* out, const void* world, const char* camera) {
    V3_21bb64 pos;
    V3_21bb64 up;
    V3_21bb64 offset;
    V3_21bb64 dir;
    V3_21bb64 side;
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
        up.x = lbl_1_rodata_17868;
        up.y = lbl_1_rodata_17880;
        up.z = lbl_1_rodata_17868;
        fn_800AD72C(&side, &up, &dir);
        fn_800AD72C(&up, &dir, &side);
        break;
    case 3:
        // Retail leaves `up` uninitialised when there is no camera.
        if (camera != 0) {
            V3_21bb64 axis;
            axis.x = *(const float*)(camera + 0x10);
            axis.y = *(const float*)(camera + 0x14);
            axis.z = *(const float*)(camera + 0x18);
            fn_800AD72C(&side, &axis, &dir);
            float len = side.x * side.x + side.y * side.y + side.z * side.z;
            if (len > lbl_1_rodata_17868) len = sqrtf(len);
            float scale = lbl_1_rodata_17880 / len;
            side.x *= scale;
            side.y *= scale;
            side.z *= scale;
            fn_800AD72C(&up, &dir, &side);
        }
        break;
    default:
        up.x = lbl_1_rodata_17868;
        up.y = lbl_1_rodata_17880;
        up.z = lbl_1_rodata_17868;
        break;
    }
    fn_1_21B3B8(out, &up, &dir);
    fn_800A6EE0(out, &pos);
}

// Child object: only the three vtable slots used here are declared.
struct Child_21bb64 {
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3C();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4C();
    virtual void v50();
    virtual void v54(void* list);
    virtual void v58();
    virtual void v5C();
    virtual void v60();
    virtual void v64();
    virtual void v68(void* arg);
    u32 pad4[8];
    s32 item;  // 0x24
};

struct Pair_21bb64 {
    u32 pad0[3];
    Child_21bb64* first;   // 0x0C
    s32 layer;             // 0x10
    s32 handle;            // 0x14
    Child_21bb64* second;  // 0x18
};

extern "C" void fn_1_21BDC4(Pair_21bb64* self) {
    fn_800980E0(self);
    if (self->second) self->second->v64();
}

extern "C" void fn_1_21BE0C(Pair_21bb64* self, void* arg) {
    fn_80098118(self, arg);
    if (self->second) self->second->v68(arg);
}

extern "C" void fn_1_21BE64(Pair_21bb64* self, void* list) {
    if (self->first) {
        self->first->v54(list);
        s32 item = self->first->item;
        if (item >= 0) fn_800E8744(list, item, self->layer);
    }
    if (self->second) {
        self->second->v54(list);
        s32 item = self->second->item;
        if (item >= 0) fn_800E8744(list, item, self->layer + 1);
    }
}

extern "C" void fn_1_21BF10(Pair_21bb64* self, void* list) {
    self->handle = fn_800E9880(list, self->layer + 1);
}
