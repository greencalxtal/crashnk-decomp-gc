// ig unit .text 0x80108D54-0x80109070
// Spline sequence: a transform sequence with a packed tangent list (two
// tangents per key). Loader, cubic/linear sampler and tangent decoder.
#include "ig/ig_twins.h"
#include "ig/igA_801079C0.h"

struct TangentList {
    u8 _00[8];
    s32 count;
    s32 capacity;
    u16* data;
};

struct IgSpline : IgSequence {
    TangentList* tangents; // 0x40 (u16[3])
    f32 tangentBias;       // 0x44
    f32 tangentScale;      // 0x48
};

struct SplineSource;

extern "C" {
extern const f32 lbl_801E7BA0;
extern const f32 lbl_801E7BA4;
void fn_80107624(IgSequence* self, SplineSource* src);
void* fn_800275C0(void* pool);
void fn_800281F0(void* list, s32 count, s32 elemSize);
void fn_800282F4(void* list, s32 count, s32 elemSize);
void fn_8013CB60(void* src, void* dst, f32* bias, f32* scale);
void fn_800AD840(Vec3f* out, const Vec3f* a, const Vec3f* b, f32 t);
void fn_800AD9F4(Vec3f* out, const Vec3f* p0, const Vec3f* a, const Vec3f* b, const Vec3f* p1, f32 t);
void fn_80108FEC(IgSpline* self, s32 index, Vec3f* out);
}

#define VT(obj, off) ((*(void***)(obj))[(off) / 4])

extern "C" void fn_80108D54(IgSpline* self, SplineSource* src) {
    s32 count = ((s32 (*)(void*))VT(src, 0x90))(src);
    s32 flags = ((s32 (*)(void*))VT(src, 0xE4))(src);
    f32 bias = lbl_801E7BA0;
    f32 scale = lbl_801E7BA0;
    fn_80107624(self, src);
    if ((flags & 1) && ((s32 (*)(void*, s32))VT(src, 0xE0))(src, 1) == 2) {
        if (self->tangents == 0)
            self->tangents = (TangentList*)fn_800275C0(0);
        TangentList* list = self->tangents;
        s32 n = count * 6;
        if (n >= 0) {
            if (n <= list->capacity)
                list->count = n;
            else
                fn_800282F4(list, n, 2);
        }
        list = self->tangents;
        if (list->capacity > list->count)
            fn_800281F0(list, list->count, 2);
        fn_8013CB60(*(void**)((u8*)src + 0x3C), self->tangents->data, &bias, &scale);
        self->tangentBias = bias;
        self->tangentScale = lbl_801E7BA4 * scale;
    }
}

extern "C" void fn_80108EB0(IgSpline* self, f32 t, Vec3f* out, s32 i0, s32 i1) {
    if (self->positionInterp == 0) {
        self->getPosition(i0, out);
    } else if (self->positionInterp == 1) {
        Vec3f a, b;
        self->getPosition(i0, &a);
        self->getPosition(i1, &b);
        fn_800AD840(out, &a, &b, t);
    } else {
        Vec3f p0, p1, m0, m1;
        self->getPosition(i0, &p0);
        self->getPosition(i1, &p1);
        fn_80108FEC(self, i0 * 2, &m0);
        fn_80108FEC(self, i0 * 2 + 1, &m1);
        fn_800AD9F4(out, &p0, &m0, &m1, &p1, t);
    }
}

extern "C" void fn_80108FEC(IgSpline* self, s32 index, Vec3f* out) {
    const u16* v = self->tangents->data + index * 3;
    f32 scale = self->tangentScale;
    f32 bias = self->tangentBias;
    out->x = (f32)v[0] * scale + bias;
    out->y = (f32)v[1] * scale + bias;
    out->z = (f32)v[2] * scale + bias;
}
