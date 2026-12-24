// ig unit .text 0x80136954-0x80136FD4

#include "ig/ig_twins.h"
#include "fake_tgmath.h"

extern "C" igS32 fn_80056B18(igMetaObject* meta);
extern "C" void fn_800566BC(igMetaObject* meta, const char* name, int count);
extern "C" char* fn_80056674(igMetaObject* meta, igS32 index);
extern "C" void* fn_800575B0(void* pool);
extern "C" void fn_80056738(igMetaObject* meta, const char* a, const char* b, const char* c, igS32 index);

struct Names {
    char s[0x200]; // string table of the class; keeps its base in a register
};

// lazily looked up meta object cached in a static slot
static inline void* cached(void*& slot) {
    if (slot == 0)
        slot = fn_800575B0(lbl_802329D0->_34);
    return slot;
}

extern "C" igMetaObject* lbl_802424D8;
extern "C" char lbl_8021DDC8[];
extern "C" void* lbl_802413A0;

extern "C" void fn_80136954() {
    igMetaObject* meta = lbl_802424D8;
    Names* base = (Names*)lbl_8021DDC8;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, base->s + 0x14, 1);
    char* f = fn_80056674(meta, n);
    *(void**)(f + 0x38) = cached(lbl_802413A0);
    f[0x34] = 1;
    fn_80056738(meta, base->s + 0x28, base->s + 0x2C, base->s + 0x30, n);
}

/* Flag word of a vertex format: bits 0..2 position/normal/colour, 4..7 and
 * 8..11 counts, 16..19 texture coordinate sets, 20..21 blend mode. */
extern "C" bool fn_80136A20(void* self, igU32* a, igU32* b) {
    igU32 x = *a;
    if ((x & 1) && !(*b & 1))
        return false;
    if ((x & 2) && !(*b & 2))
        return false;
    if ((x & 4) && !(*b & 4))
        return false;
    igU32 y = *b;
    if (((x >> 20) & 3) > ((y >> 20) & 3))
        return false;
    if (((x >> 4) & 0xF) > ((y >> 4) & 0xF))
        return false;
    if (((x >> 8) & 0xF) > ((y >> 8) & 0xF))
        return false;
    return ((x >> 16) & 0xF) <= ((y >> 16) & 0xF);
}

extern "C" void fn_800D84C8(void* dst, igU32 dstIndex, void* src, igU32 srcIndex, igU32* format);

extern "C" void fn_80136ADC(void* self, void* src, void* dst, igU32 srcIndex, igU32 dstIndex, igU32* format) {
    fn_800D84C8(dst, dstIndex, src, srcIndex, format);
}

struct Vec2 {
    float v[2];
};
struct Vec3 {
    float x, y, z;
};

typedef void (*GetFn)(void* self, igU32 i, void* out);
typedef void (*SetFn)(void* self, igU32 i, const void* in);
typedef igU32 (*GetColorFn)(void* self, igU32 i);
typedef void (*SetColorFn)(void* self, igU32 i, igU32 color);
typedef float (*GetFloatFn)(void* self, igU32 i);
typedef void (*SetFloatFn)(void* self, igU32 i, float value);
typedef void (*GetUnitFn)(void* self, igU32 unit, igU32 i, void* out);
typedef void (*SetUnitFn)(void* self, igU32 unit, igU32 i, const void* in);
#define VF(TYPE, OBJ, OFFSET) ((TYPE)(*(void***)(OBJ))[(OFFSET) / 4])

extern "C" void fn_800AD840(Vec3* out, const Vec3* a, const Vec3* b, float t);
extern "C" void fn_800AD200(Vec2* out, const Vec2* a, const Vec2* b, float t);
extern "C" const float lbl_801E7F20; // 0
extern "C" const float lbl_801E7F38; // 1
extern "C" const float lbl_801E7F3C; // 0.1
extern "C" float __float_min;

/* Writes vertex `out` of `dst` as the blend of vertices `i0` and `i1` of `src`. */
extern "C" void fn_80136B0C(void* self, void* src, void* dst, igU32 i0, igU32 i1, igU32 out, igU32* format, float t) {
    if (*format & 1) {
        Vec3 a, b, r;
        VF(GetFn, src, 0x6C)(src, i0, &a);
        VF(GetFn, src, 0x6C)(src, i1, &b);
        fn_800AD840(&r, &a, &b, t);
        VF(SetFn, dst, 0x68)(dst, out, &r);
    }
    if (*format & 2) {
        Vec3 a, b, r;
        VF(GetFn, src, 0x78)(src, i0, &a);
        VF(GetFn, src, 0x78)(src, i1, &b);
        fn_800AD840(&r, &a, &b, t);
        float inv = lbl_801E7F38 / sqrtf(r.x * r.x + r.y * r.y + r.z * r.z);
        r.x *= inv;
        r.y *= inv;
        r.z *= inv;
        if (sqrtf(r.x * r.x + r.y * r.y + r.z * r.z) < __float_min) {
            r.x = lbl_801E7F20;
            r.y = lbl_801E7F20;
            r.z = lbl_801E7F3C;
        }
        VF(SetFn, dst, 0x74)(dst, out, &r);
    }
    if (*format & 4) {
        igU32 a = VF(GetColorFn, src, 0xA0)(src, i0);
        igU32 b = VF(GetColorFn, src, 0xA0)(src, i1);
        VF(SetColorFn, dst, 0x98)(dst, out, (igU32)(t * (float)(b - a) + (float)a));
    }
    igU32 units = (*format >> 16) & 0xF;
    for (igU32 u = 0; u < units; u++) {
        Vec2 a, b, r;
        VF(GetUnitFn, src, 0xC0)(src, u, i0, &a);
        VF(GetUnitFn, src, 0xC0)(src, u, i1, &b);
        fn_800AD200(&r, &a, &b, t);
        VF(SetUnitFn, dst, 0xBC)(dst, u, out, &r);
    }
    igU32 mode = (*format >> 20) & 3;
    if (mode == 1) {
        float a = VF(GetFloatFn, src, 0xCC)(src, i0);
        float b = VF(GetFloatFn, src, 0xCC)(src, i1);
        VF(SetFloatFn, dst, 0xC8)(dst, out, t * (b - a) + a);
    } else if (mode == 2) {
        Vec2 a, b, r;
        VF(GetFn, src, 0xD4)(src, i0, &a);
        VF(GetFn, src, 0xD4)(src, i1, &b);
        r.v[0] = t * (b.v[0] - a.v[0]) + a.v[0];
        r.v[1] = t * (b.v[1] - a.v[1]) + a.v[1];
        VF(SetFn, dst, 0xD0)(dst, out, &r);
    }
}
