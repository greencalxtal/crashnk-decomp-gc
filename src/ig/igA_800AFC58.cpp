// Engine unit .text 0x800AFC58..0x800AFE74: two skinning accumulators (the
// second unrolled by two, paired-single in retail) and the initializer that
// publishes them (3 functions). Reconstructed from the retail disassembly.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_types.h"
#include "ig/ig_twins.h"

typedef igF32 f32;
typedef igU8 u8;
typedef igU32 u32;

struct Vec3 {
    f32 x, y, z;
};

extern "C" {
extern void* lbl_80239C08;
extern void* lbl_80239C0C;
}

extern "C" void fn_800AFC58(Vec3* src, void** ptrs, f32* weights, u32 count,
                            u32 n, Vec3* out, u32 outStride) {
    u32 offset = 0;
    for (u32 i = 0; i < count; i++) {
        Vec3* s = (Vec3*)((char*)src + offset);
        out->x = s->x;
        out->y = s->y;
        out->z = s->z;
        for (u32 j = 0; j < n; j++) {
            Vec3* m = (Vec3*)((char*)ptrs[j] + offset);
            f32 w = weights[j];
            out->x += w * m->x;
            out->y += w * m->y;
            out->z += w * m->z;
        }
        out = (Vec3*)((char*)out + outStride);
        offset += 0xC;
    }
}

extern "C" void fn_800AFD08(Vec3* src, void** ptrs, f32* weights, u32 count,
                            u32 n, Vec3* out, u32 outStride) {
    u32 half = count >> 1;
    u32 moff = 0;
    Vec3* s = src;
    Vec3* o = out;
    for (u32 i = 0; i < half; i++) {
        Vec3 a = s[0];
        Vec3 b = s[1];
        s += 2;
        for (u32 j = 0; j < n; j++) {
            Vec3* m = (Vec3*)((char*)ptrs[j] + moff);
            f32 w = weights[j];
            a.x += w * m[0].x;
            a.y += w * m[0].y;
            a.z += w * m[0].z;
            b.x += w * m[1].x;
            b.y += w * m[1].y;
            b.z += w * m[1].z;
        }
        o[0] = a;
        o[1] = b;
        o = (Vec3*)((char*)o + 0x18);
        moff += 0x18;
    }
    u32 index = half * 2;
    u32 moff2 = index * 0xC;
    for (u32 i = index; i < count; i++) {
        Vec3 a = *s++;
        for (u32 j = 0; j < n; j++) {
            Vec3* m = (Vec3*)((char*)ptrs[j] + moff2);
            f32 w = weights[j];
            a.x += w * m->x;
            a.y += w * m->y;
            a.z += w * m->z;
        }
        *o = a;
        o = (Vec3*)((char*)o + outStride);
        moff2 += 0xC;
    }
}

extern "C" void fn_800AFE50() {
    lbl_80239C08 = (void*)fn_800AFC58;
    lbl_80239C0C = (void*)fn_800AFD08;
}

#ifndef PORT
// 0x800AFE74: instance creation and immediate delete.
extern "C" char lbl_80208244[];

IG_CREATE1(fn_800AFE74, 0x8, lbl_80208244)
#endif
