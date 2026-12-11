// REL unit .text 0x9A54C..0x9A9F4 (hot census function, Kart physics):
// per-frame kart separation. Scans a filtered intrusive list for karts,
// then for every pair pushes the two apart along the axis perpendicular to
// their quaternion, with a distance-dependent scale.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md):
// - fn_1_9A54C: same list walk, filter and pairwise push; the retail fast
//   reciprocal square root (frsqrte + 3 Newton steps on the double
//   constants 14BA0/14BA8) is written as sqrtf, and mwcc colours the many
//   float temporaries differently.
//
// Every call, field offset and data symbol was read from the retail
// disassembly (build/GCNE7D/main_rel/asm/auto/tu_09a54c.s).

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

#define U8(p, off) (*(u8*)((u8*)(p) + (off)))
#define U32(p, off) (*(u32*)((u8*)(p) + (off)))
#define F32(p, off) (*(f32*)((u8*)(p) + (off)))
#define PTR(p, off) (*(void**)((u8*)(p) + (off)))

#include "fake_tgmath.h"

extern "C" void* lbl_1_bss_27C0;
extern "C" void* lbl_1_bss_967C;
extern "C" u8 lbl_1_rodata_180[];
extern "C" f32 lbl_1_rodata_14B98;
extern "C" f32 lbl_1_rodata_14B9C;
extern "C" f32 lbl_1_rodata_14BB0;

extern "C" void fn_1_2D79C(void*, void*, s32, s32);
extern "C" void fn_1_2B4A0(void*, void*);

struct Iter {
    void* end;   // 0x00
    void* cur;   // 0x04
    u32 mask;    // 0x08
    u8 byte;     // 0x0C
};

extern "C" void fn_1_9A54C(void* self_) {
    u8* self = (u8*)self_;

    if (lbl_1_rodata_180[U32(lbl_1_bss_27C0, 0x124)] == 0) {
        return;
    }

    u8* arr[16];
    s32 count = 0;

    Iter it;
    fn_1_2D79C(&it, lbl_1_bss_967C, 4, 0xFF);
    void* cur = it.cur;
    for (;;) {
        void* head;
        fn_1_2B4A0(&head, it.end);
        if (cur == head) {
            break;
        }
        u8* obj = (u8*)PTR(cur, 8);
        if (U8(obj, 0x150) == 0) {
            arr[count++] = obj;
        }
        cur = PTR(cur, 0);
        for (;;) {
            fn_1_2B4A0(&head, it.end);
            if (cur == head) {
                break;
            }
            u8* skip = (u8*)PTR(cur, 8);
            if ((u32)(it.mask + 0x10000) == 0xFFFF ||
                (it.mask & U32(skip, 0x38)) != 0 || it.byte == U8(skip, 8)) {
                break;
            }
            cur = PTR(cur, 0);
        }
    }

    for (s32 i = 0; i < count; i++) {
        u8* a = arr[i];
        u8* abase = (u8*)PTR(PTR(PTR(a, 0x78), 0x2C), 0);
        u8* avec = (u8*)PTR(abase, 0x94);
        for (s32 j = i + 1; j < count; j++) {
            u8* b = arr[j];
            u8* bbase = (u8*)PTR(PTR(PTR(b, 0x78), 0x2C), 0);
            u8* bvec = (u8*)PTR(bbase, 0x94);
            u8* prm = self + 0x28;
            if ((U32(a, 0x38) & 2) == 0) {
                prm += 0x10;
            }
            if ((U32(b, 0x38) & 2) == 0) {
                prm += 0x20;
            }

            f32 ax = F32(avec, 0x30), ay = F32(avec, 0x34),
                az = F32(avec, 0x38);
            f32 bx = F32(bvec, 0x30), by = F32(bvec, 0x34),
                bz = F32(bvec, 0x38);
            f32 dx = ax - bx;
            f32 dy = ay - by;
            f32 dz = az - bz;
            f32 dist2 = dx * dx + dy * dy + dz * dz;

            if (dist2 > F32(prm, 0x0)) {
                continue;
            }
            if (dist2 == lbl_1_rodata_14B9C) {
                continue;
            }
            f32 norm = dist2;
            if (dist2 > lbl_1_rodata_14B98) {
                norm = sqrtf(dist2);
            }
            if (norm != lbl_1_rodata_14B98) {
                f32 k = lbl_1_rodata_14BB0 / norm;
                dx *= k;
                dy *= k;
                dz *= k;
            }

            f32 qx = F32(abase, 0x20), qy = F32(abase, 0x24),
                qz = F32(abase, 0x28);
            f32 dot = qx * dx + qy * dy + qz * dz;
            f32 sA = F32(prm, 0xC) * F32(prm, 0x4);
            f32 px = (qx * -dot + dx) * sA;
            f32 py = (qy * -dot + dy) * sA;
            f32 pz = (qz * -dot + dz) * sA;
            F32(a, 0x3C0) = F32(a, 0x3C0) + px;
            F32(a, 0x3C4) = F32(a, 0x3C4) + py;
            F32(a, 0x3C8) = F32(a, 0x3C8) + pz;

            qx = F32(bbase, 0x20);
            qy = F32(bbase, 0x24);
            qz = F32(bbase, 0x28);
            dot = qx * dx + qy * dy + qz * dz;
            f32 sB = -(F32(prm, 0xC) * F32(prm, 0x8));
            px = (qx * -dot + dx) * sB;
            py = (qy * -dot + dy) * sB;
            pz = (qz * -dot + dz) * sB;
            F32(b, 0x3C0) = F32(b, 0x3C0) + px;
            F32(b, 0x3C4) = F32(b, 0x3C4) + py;
            F32(b, 0x3C8) = F32(b, 0x3C8) + pz;
        }
    }
}
