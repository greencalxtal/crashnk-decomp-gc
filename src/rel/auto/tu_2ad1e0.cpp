// REL unit .text 0x2AD1E0..0x2AEAB4 (Havok physics): fn_1_2AD1E0 builds the
// per-segment setup record (two 16-byte vectors A and B, their differences
// from the origin at P+0x10, a reciprocal of P+0x1C and sign flags), then
// calls fn_1_2AD804. fn_1_2AD434 is a segment-against-triangle test: it
// intersects the segment Q..R (obj+0x30, obj+0x40) with the plane of a
// triangle picked by index from the table at st+0x24 and keeps the closest
// hit in the output record at obj+0x54.
//
// EQUIVALENT, not matching: same calls, offsets, arithmetic and branch
// structure as build/GCNE7D/main_rel/asm/auto/tu_2ad1e0.s. Register
// allocation and the float evaluation order differ.
//
// Retail reads uninitialised f31 (fn_1_2AD1E0) and f12 (fn_1_2AD434) and
// stores them as padding words; the C writes 0.0f there.
// Names are local placeholders: only offsets and call targets are verified.

typedef unsigned char u8;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;

#define FLT(p, o) (*(float*)((u8*)(p) + (o)))
#define PTR(p, o) (*(void**)((u8*)(p) + (o)))
#define W32(p, o) (*(s32*)((u8*)(p) + (o)))
#define U8(p, o) (*(u8*)((u8*)(p) + (o)))

extern "C" {
extern float lbl_1_bss_67154;
void fn_1_2493F0(void);
void fn_80007024(void* array, void* ctor, void* dtor, u32 size, u32 count);
void fn_1_2AD804(void* obj, void* loc, void* p20, void* arr);

u8 fn_1_2AD1E0(void* obj, s32 a4, void* p, void* a, void* b, void* st) {
    float arr[8];
    s32 loc[6] = {0, 0, 0, 0, 0, 0};

    fn_80007024(arr, (void*)fn_1_2493F0, 0, 0x10, 2);
    W32(obj, 0x58) = a4;
    PTR(obj, 0x10) = p;
    PTR(obj, 0x54) = st;

    float ox = FLT(p, 0x10), oy = FLT(p, 0x14), oz = FLT(p, 0x18);
    float ax = FLT(a, 0), ay = FLT(a, 4), az = FLT(a, 8);
    float bx = FLT(b, 0), by = FLT(b, 4), bz = FLT(b, 8);
    arr[0] = ax - ox;
    arr[1] = ay - oy;
    arr[2] = az - oz;
    arr[3] = 0.0f;
    arr[4] = bx - ox;
    arr[5] = by - oy;
    arr[6] = bz - oz;
    arr[7] = 0.0f;

    for (s32 i = 0; i < 4; i++) {
        FLT(obj, 0x30 + i * 4) = FLT(a, i * 4);
        FLT(obj, 0x40 + i * 4) = FLT(b, i * 4);
    }

    FLT(obj, 0x14) = 1.0f / FLT(p, 0x1C);

    float dx = bx - ax, dy = by - ay, dz = bz - az;
    if (dx >= 0.0f) {
        W32(obj, 0x18) = 0;
        W32(obj, 0x24) = 1;
    } else {
        W32(obj, 0x24) = 0;
        W32(obj, 0x18) = 1;
    }
    if (dy >= 0.0f) {
        W32(obj, 0x1C) = 0;
        W32(obj, 0x28) = 1;
    } else {
        W32(obj, 0x28) = 0;
        W32(obj, 0x1C) = 1;
    }
    if (dz >= 0.0f) {
        W32(obj, 0x20) = 0;
        W32(obj, 0x2C) = 1;
    } else {
        W32(obj, 0x2C) = 0;
        W32(obj, 0x20) = 1;
    }

    U8(obj, 0x50) = 0;
    FLT(st, 4) = lbl_1_bss_67154;
    fn_1_2AD804(obj, loc, (u8*)p + 0x20, arr);
    return U8(obj, 0x50);
}

void fn_1_2AD434(void* obj, u32 idx) {
    void* st = PTR(obj, 0x58);
    u16* rec = (u16*)((u8*)PTR(st, 0x24) + idx * 6);
    u8* vb = (u8*)PTR(st, 0x18);
    float* v0 = (float*)(vb + rec[0] * 16);
    float* v1 = (float*)(vb + rec[1] * 16);
    float* v2 = (float*)(vb + rec[2] * 16);
    float* q = (float*)((u8*)obj + 0x30);
    float* r = (float*)((u8*)obj + 0x40);

    // Triangle normal N = (v2 - v1) x (v0 - v1).
    float e1x = v2[0] - v1[0], e1y = v2[1] - v1[1], e1z = v2[2] - v1[2];
    float e0x = v0[0] - v1[0], e0y = v0[1] - v1[1], e0z = v0[2] - v1[2];
    float nx = e1y * e0z - e1z * e0y;
    float ny = e1z * e0x - e1x * e0z;
    float nz = e1x * e0y - e1y * e0x;

    // Signed distances of the segment ends from the plane.
    float dq = (q[0] * nx + q[1] * ny + q[2] * nz) - (v0[0] * nx + v0[1] * ny + v0[2] * nz);
    float dr = (r[0] * nx + r[1] * ny + r[2] * nz) - (v0[0] * nx + v0[1] * ny + v0[2] * nz);
    if (dq * dr >= 0.0f) {
        return;
    }

    float t = dq / (dq - dr);
    float omt = 1.0f - t;
    float hx = omt * q[0] + t * r[0];
    float hy = omt * q[1] + t * r[1];
    float hz = omt * q[2] + t * r[2];

    float lim = 0.0001f * (nx * nx + ny * ny + nz * nz);
    float d0x = hx - v0[0], d0y = hy - v0[1], d0z = hz - v0[2];

    // Edge v0->v1: the hit must lie on the inner side.
    {
        float ex = v1[0] - v0[0], ey = v1[1] - v0[1], ez = v1[2] - v0[2];
        float gx = ey * nz - ez * ny;
        float gy = ez * nx - ex * nz;
        float gz = ex * ny - ey * nx;
        if (d0x * gx + d0y * gy + d0z * gz > lim) {
            return;
        }
    }
    // Edge v0->v2.
    {
        float ex = v2[0] - v0[0], ey = v2[1] - v0[1], ez = v2[2] - v0[2];
        float gx = ny * ez - nz * ey;
        float gy = nz * ex - nx * ez;
        float gz = nx * ey - ny * ex;
        if (d0x * gx + d0y * gy + d0z * gz > lim) {
            return;
        }
    }
    // Edge v1->v2, measured from v1.
    {
        float d1x = hx - v1[0], d1y = hy - v1[1], d1z = hz - v1[2];
        float ex = v2[0] - v1[0], ey = v2[1] - v1[1], ez = v2[2] - v1[2];
        float gx = ny * ez - nz * ey;
        float gy = nz * ex - nx * ez;
        float gz = nx * ey - ny * ex;
        if (d1x * gx + d1y * gy + d1z * gz < -lim) {
            return;
        }
    }

    U8(obj, 0x50) = 1;
    void* out = PTR(obj, 0x54);
    if (t >= FLT(out, 4)) {
        return;
    }
    FLT(out, 0x20) = nx;
    FLT(out, 0x24) = ny;
    FLT(out, 0x28) = nz;
    FLT(out, 0x2C) = 0.0f;
    W32(out, 0x0) = (s32)idx;
    FLT(out, 0x10) = hx;
    FLT(out, 0x14) = hy;
    FLT(out, 0x18) = hz;
    FLT(out, 0x1C) = 0.0f;
    FLT(out, 0x4) = t;
}
}
