// ig unit .text 0x800DF2F4-0x800DF858: CPU skinning of a geometry's vertex
// arrays into a freshly built one.
#include "ig/ig_types.h"
#include "fake_tgmath.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))
#define VFN(obj, off, type) ((type)((*(void***)(obj))[(off) / 4]))

struct Vec3 {
    igF32 x, y, z;
};

struct Mtx44 {
    igF32 m[16];
};

typedef igU32* (*FormatFn)(void*);
typedef void (*BuildFn)(void*, igU32*, igS32, igS32, void*);
typedef igU32 (*GetWord)(void*, igS32);
typedef void (*SetWord)(void*, igS32, igU32);
typedef void* (*GetTexCoord)(void*, igS32, igS32);
typedef void (*SetTexCoord)(void*, igS32, igS32, void*);
typedef Vec3* (*GetVec)(void*, igS32);
typedef void (*SetVec)(void*, igS32, Vec3*);
typedef igF32 (*GetWeight)(void*, igS32, igS32);
typedef igU8 (*GetIndex)(void*, igS32, igS32);

extern "C" {
void* fn_800DF1C8(void* self);
void* fn_800DE390(void* pool);
void* fn_8004B0E8(igU32 size);
void fn_8004B2E0(void* p);
void fn_800A6750(Mtx44* m);
void fn_800A82D4(igS32* status, Mtx44* dst, const Mtx44* src);
void fn_800AD880(Vec3* out, const Vec3* in, const Mtx44* m);
void fn_800AD8E4(Vec3* out, const Vec3* in, const Mtx44* m);
}

extern "C" void* fn_800DF2F4(void* self, void* geom) {
    if (!geom)
        return 0;

    void* built = fn_800DE390(fn_800DF1C8(self));

    igU32 format = *VFN(geom, 0x58, FormatFn)(geom);
    igS32 n = FLD(igS32, geom, 0xC);
    format &= ~0xF0;   // no blend weights
    format &= ~0xF00;  // no blend indices
    VFN(built, 0x54, BuildFn)(built, &format, n, FLD(igS32, geom, 0x14), self);

    if (format & 4) {
        for (igS32 i = 0; i < n; i++) {
            igU32 color = VFN(geom, 0xA0, GetWord)(geom, i);
            VFN(built, 0x98, SetWord)(built, i, color);
        }
    }

    for (igS32 set = 0; set < (igS32)((format >> 16) & 0xF); set++) {
        for (igS32 i = 0; i < n; i++) {
            void* uv = VFN(geom, 0xC4, GetTexCoord)(geom, set, i);
            VFN(built, 0xBC, SetTexCoord)(built, set, i, uv);
        }
    }

    igS32 numWeights = (*VFN(geom, 0x58, FormatFn)(geom) >> 4) & 0xF;

    for (igS32 i = 0; i < n; i++) {
        Vec3* pos = VFN(geom, 0x70, GetVec)(geom, i);
        Vec3 sum;
        sum.x = pos->x;
        sum.y = pos->y;
        sum.z = pos->z;
        for (igS32 j = 0; j < numWeights; j++) {
            igF32 w = VFN(geom, 0xAC, GetWeight)(geom, j, i);
            if (w > 0.0f) {
                Vec3 d;
                igU8 bone = VFN(geom, 0xB8, GetIndex)(geom, j, i);
                fn_800AD8E4(&d, pos, FLD(Mtx44*, self, 0x50) + bone);
                d.x -= pos->x;
                d.y -= pos->y;
                d.z -= pos->z;
                d.x *= w;
                d.y *= w;
                d.z *= w;
                sum.x += d.x;
                sum.y += d.y;
                sum.z += d.z;
            }
        }
        VFN(built, 0x68, SetVec)(built, i, &sum);
    }

    if (format & 2) {
        // Normals go through the inverse transpose of each bone matrix.
        Mtx44* normalMtx = (Mtx44*)fn_8004B0E8(FLD(igS32, self, 0x44) * sizeof(Mtx44));
        for (igS32 b = 0; b < FLD(igS32, self, 0x44); b++) {
            igS32 status;
            fn_800A82D4(&status, &normalMtx[b], &FLD(Mtx44*, self, 0x50)[b]);
            fn_800A6750(&normalMtx[b]);
        }

        for (igS32 i = 0; i < n; i++) {
            Vec3* normal = VFN(geom, 0x7C, GetVec)(geom, i);
            Vec3 sum;
            sum.x = normal->x;
            sum.y = normal->y;
            sum.z = normal->z;
            for (igS32 j = 0; j < numWeights; j++) {
                igF32 w = VFN(geom, 0xAC, GetWeight)(geom, j, i);
                if (w > 0.0f) {
                    Vec3 d;
                    igU8 bone = VFN(geom, 0xB8, GetIndex)(geom, j, i);
                    fn_800AD880(&d, normal, normalMtx + bone);
                    d.x -= normal->x;
                    d.y -= normal->y;
                    d.z -= normal->z;
                    d.x *= w;
                    d.y *= w;
                    d.z *= w;
                    sum.x += d.x;
                    sum.y += d.y;
                    sum.z += d.z;
                }
            }
            igF32 len2 = sum.x * sum.x + sum.y * sum.y + sum.z * sum.z;
            igF32 inv = 1.0f / sqrtf(len2);
            sum.x *= inv;
            sum.y *= inv;
            sum.z *= inv;
            VFN(built, 0x74, SetVec)(built, i, &sum);
        }
        fn_8004B2E0(normalMtx);
    }
    return built;
}
