// REL unit .text 0x2332E0..0x234744: descriptor builders and
// ray/triangle tests. fn_1_233354 builds the local descriptor from
// two vec4s (its +0x4C float arrives in f3 and is threaded through
// fn_1_2332E0 from fn_1_232BAC), fn_1_2334E8 computes its bounds,
// fn_1_23357C tests a point against a triangle drawn from a mesh,
// fn_1_23387C tests a segment against one face (its +0x3C float is
// the ambient f31 register in retail, taken here as a parameter,
// as is fn_1_233D10's), fn_1_233D10 sweeps an item list with
// AABB + segment tests, and fn_1_2345EC/234664/2346B0/23471C are
// descriptor copy/update helpers (fn_1_2346B0's +0x2C float is
// retail's f7 register, threaded here as a parameter).

typedef unsigned char u8;
typedef unsigned int u32;
typedef unsigned short u16;
typedef signed long s32;
typedef float f32;
typedef double f64;

extern float lbl_1_bss_60E74;
extern void* lbl_1_bss_60E68;
extern float lbl_1_bss_68C50[];
extern float lbl_1_rodata_17A80;
extern float lbl_1_rodata_17A98;
extern float lbl_1_rodata_17A9C;
extern float lbl_1_rodata_17AA0;
extern char lbl_1_data_33DF8[];
extern char lbl_1_data_3CF0[];

struct List60 {
    void* buf;
    s32 count;
    u32 cap;
};

extern "C" {
void* fn_1_2332E0(void* arg0, void* vecA, void* vecB, f32 f3v);
void fn_1_233354(void* dst, void* vecA, void* vecB, f32 f3v);
void fn_1_2334E8(void* arg0);
u8 fn_1_23357C(void* self, void* mesh, s32 idx, f32* normal, f32* point);
u8 fn_1_23387C(void* self, void* item, s32 idx, f32 fW);
s32 fn_1_233D10(void* self, void* vecA, void* vecB, u32 maskA, u32 maskB, f32 radius, f32 fW);
s32 fn_1_2345EC(void* arg0, void* arg1, f32 fW);
void fn_1_234664(void* dst, void* src);
void fn_1_2346B0(void* arg0, f32* arg1, f32 fW);
s32 fn_1_23471C(void* arg0, s32 arg1);
s32* fn_1_23474C(void* p, s32 n);
s32 fn_1_231854(void* self, int a, int b);
void fn_1_236F64(void* p, u32 size, int n);
void fn_1_28EE64(void* obj);
void fn_1_28CA70(void* obj, f32* point, void* local, int zero, f32 a1, f32 a2,
                 f32 a3, f32 a4, f32 a5, f32 a6, f32 a7);
void fn_1_2F1D44(f32* out, void* src, void* normal);
void fn_1_2F1DAC(f32* out, void* src, void* normal);
}

static inline f32 sqrtApprox(f32 x) {
    f64 y = __frsqrte((f64)x);
    y = 0.5 * y * (3.0 - (f64)x * (y * y));
    y = 0.5 * y * (3.0 - (f64)x * (y * y));
    y = 0.5 * y * (3.0 - (f64)x * (y * y));
    return (f32)((f64)x * y);
}

static inline f32 fabsBits(f32 x) {
    u32 u = *(u32*)&x;
    u &= 0x7FFFFFFF;
    return *(f32*)&u;
}

static inline char* vertexPtr(char* base, u16 idx) {
    return base + ((idx * 0x10) & 0xFFFF0);
}

extern "C" void* fn_1_2332E0(void* arg0_, void* vecA, void* vecB, f32 f3v) {
    char* arg0 = (char*)arg0_;
    f32 v = lbl_1_bss_60E74;
    *(void**)(arg0 + 0) = lbl_1_data_3CF0;
    *(void**)(arg0 + 0) = lbl_1_data_33DF8;
    *(f32*)(arg0 + 0x50) = v;
    *(f32*)(arg0 + 0x54) = v;
    *(f32*)(arg0 + 0x58) = v;
    *(f32*)(arg0 + 0x60) = -v;
    *(f32*)(arg0 + 0x64) = -v;
    *(f32*)(arg0 + 0x68) = -v;
    *(s32*)(arg0 + 0x70) = 0;
    fn_1_233354(arg0_, vecA, vecB, f3v);
    return arg0_;
}

extern "C" void fn_1_233354(void* dst_, void* vecA_, void* vecB_, f32 f3v) {
    char* dst = (char*)dst_;
    char* vecA = (char*)vecA_;
    char* vecB = (char*)vecB_;
    f32 ax = *(f32*)(vecA + 0);
    f32 ay = *(f32*)(vecA + 4);
    f32 az = *(f32*)(vecA + 8);
    f32 aw = *(f32*)(vecA + 0xC);
    f32 bx = *(f32*)(vecB + 0);
    f32 by = *(f32*)(vecB + 4);
    f32 bz = *(f32*)(vecB + 8);
    f32 bw = *(f32*)(vecB + 0xC);
    *(f32*)(dst + 0x10) = ax;
    *(f32*)(dst + 0x14) = ay;
    *(f32*)(dst + 0x18) = az;
    *(f32*)(dst + 0x1C) = aw;
    *(f32*)(dst + 0x20) = bx;
    *(f32*)(dst + 0x24) = by;
    *(f32*)(dst + 0x28) = bz;
    *(f32*)(dst + 0x2C) = bw;
    f32 dx = bx - ax;
    f32 dy = by - ay;
    f32 dz = bz - az;
    f32 lenSq = dz * dz + (dx * dx + dy * dy);
    f32 len = lenSq;
    if (lenSq > lbl_1_rodata_17A80) {
        len = sqrtApprox(lenSq);
    }
    if (len != lbl_1_rodata_17A80) {
        f32 inv = lbl_1_rodata_17A98 / len;
        dx *= inv;
        dy *= inv;
        dz *= inv;
    }
    *(f32*)(dst + 0x40) = dx;
    *(f32*)(dst + 0x44) = dy;
    *(f32*)(dst + 0x48) = dz;
    *(f32*)(dst + 0x4C) = f3v;
    f32 ddx = bx - ax;
    f32 ddy = by - ay;
    f32 ddz = bz - az;
    f32 len2 = ddz * ddz + (ddx * ddx + ddy * ddy);
    if (len2 > lbl_1_rodata_17A80) {
        len2 = sqrtApprox(len2);
    }
    *(f32*)(dst + 0x30) = len2;
    fn_1_2334E8(dst_);
}

extern "C" void fn_1_2334E8(void* arg0_) {
    char* arg0 = (char*)arg0_;
    f32 minX = *(f32*)(arg0 + 0x10);
    f32 minY = *(f32*)(arg0 + 0x14);
    f32 minZ = *(f32*)(arg0 + 0x18);
    f32 maxX = minX;
    f32 maxY = minY;
    f32 maxZ = minZ;
    f32 w = *(f32*)(arg0 + 0x1C);
    f32 x2 = *(f32*)(arg0 + 0x20);
    if (x2 < minX) {
        minX = x2;
    }
    f32 y2 = *(f32*)(arg0 + 0x24);
    if (y2 < minY) {
        minY = y2;
    }
    f32 z2 = *(f32*)(arg0 + 0x28);
    if (z2 < minZ) {
        minZ = z2;
    }
    if (x2 > maxX) {
        maxX = x2;
    }
    if (y2 > maxY) {
        maxY = y2;
    }
    if (z2 > maxZ) {
        maxZ = z2;
    }
    *(f32*)(arg0 + 0x50) = minX;
    *(f32*)(arg0 + 0x54) = minY;
    *(f32*)(arg0 + 0x58) = minZ;
    *(f32*)(arg0 + 0x5C) = w;
    *(f32*)(arg0 + 0x60) = maxX;
    *(f32*)(arg0 + 0x64) = maxY;
    *(f32*)(arg0 + 0x68) = maxZ;
    *(f32*)(arg0 + 0x6C) = w;
}

extern "C" u8 fn_1_23357C(void* self_, void* mesh_, s32 idx, f32* normal, f32* point) {
    char* self = (char*)self_;
    char* mesh = (char*)mesh_;
    char* base = *(char**)(mesh + 0x18);
    u16* idxArr = *(u16**)(mesh + 0x24) + idx * 3;
    f32 sumX = lbl_1_bss_68C50[0];
    f32 sumY = lbl_1_bss_68C50[1];
    f32 sumZ = lbl_1_bss_68C50[2];
    char* v0p = vertexPtr(base, idxArr[0]);
    f32 v0x = *(f32*)(v0p + 0);
    f32 v0y = *(f32*)(v0p + 4);
    f32 v0z = *(f32*)(v0p + 8);
    f32 nx = normal[0];
    f32 ny = normal[1];
    f32 nz = normal[2];
    u8 hit = 0;
    s32 k = 2;
    while (k >= 0) {
        char* v1p = vertexPtr(base, idxArr[k]);
        f32 v1x = *(f32*)(v1p + 0);
        f32 v1y = *(f32*)(v1p + 4);
        f32 v1z = *(f32*)(v1p + 8);
        f32 ex = v1x - v0x;
        f32 ey = v1y - v0y;
        f32 ez = v1z - v0z;
        f32 cx = ny * ez - nz * ey;
        f32 cy = nz * ex - nx * ez;
        f32 cz = nx * ey - ny * ex;
        f32 d = (point[2] - v0z) * cz + ((point[0] - v0x) * cx + (point[1] - v0y) * cy);
        if (d > lbl_1_rodata_17A80) {
            hit = 1;
            if (d * d > *(f32*)(self + 0x118) * (cz * cz + (cx * cx + cy * cy))) {
                return 0;
            }
        }
        v0x = v1x;
        v0y = v1y;
        v0z = v1z;
        sumX += v1x;
        sumY += v1y;
        sumZ += v1z;
        k--;
    }
    if (hit == 0) {
        return 1;
    }
    f32 cx3 = sumX * lbl_1_rodata_17A9C;
    f32 cy3 = sumY * lbl_1_rodata_17A9C;
    f32 cz3 = sumZ * lbl_1_rodata_17A9C;
    char* v2p = vertexPtr(base, idxArr[2]);
    f32 dx = *(f32*)(v2p + 0) - cx3;
    f32 dy = *(f32*)(v2p + 4) - cy3;
    f32 dz = *(f32*)(v2p + 8) - cz3;
    f32 maxSq = dz * dz + (dx * dx + dy * dy);
    k = 1;
    while (k >= 0) {
        char* vp = vertexPtr(base, idxArr[k]);
        f32 vx = *(f32*)(vp + 0) - cx3;
        f32 vy = *(f32*)(vp + 4) - cy3;
        f32 vz = *(f32*)(vp + 8) - cz3;
        f32 d2 = vz * vz + (vx * vx + vy * vy);
        if (d2 > maxSq) {
            maxSq = d2;
        }
        k--;
    }
    f32 len = maxSq;
    if (maxSq > lbl_1_rodata_17A80) {
        len = sqrtApprox(maxSq);
    }
    f32 px = point[0] - cx3;
    f32 py = point[1] - cy3;
    f32 pz = point[2] - cz3;
    f32 distSq = pz * pz + (px * px + py * py);
    f32 lim = len + *(f32*)(self + 0x114);
    if (distSq > lim * lim) {
        return 0;
    }
    return 1;
}

extern "C" u8 fn_1_23387C(void* self_, void* item_, s32 idx, f32 fW) {
    char* self = (char*)self_;
    char* item = (char*)item_;
    char* mesh = *(char**)(item + 0x1E0);
    u16* idxArr = *(u16**)(mesh + 0x24) + idx * 3;
    char* base = *(char**)(mesh + 0x18);
    char* p0 = vertexPtr(base, idxArr[0]);
    char* p1 = vertexPtr(base, idxArr[1]);
    char* p2 = vertexPtr(base, idxArr[2]);
    f32 v0x = *(f32*)(p0 + 0);
    f32 v0y = *(f32*)(p0 + 4);
    f32 v0z = *(f32*)(p0 + 8);
    f32 e1x = *(f32*)(p1 + 0) - v0x;
    f32 e1y = *(f32*)(p1 + 4) - v0y;
    f32 e1z = *(f32*)(p1 + 8) - v0z;
    f32 e2x = *(f32*)(p2 + 0) - v0x;
    f32 e2y = *(f32*)(p2 + 4) - v0y;
    f32 e2z = *(f32*)(p2 + 8) - v0z;
    f32 normal[4];
    normal[0] = e1y * e2z - e1z * e2y;
    normal[1] = e1z * e2x - e1x * e2z;
    normal[2] = e1x * e2y - e1y * e2x;
    normal[3] = 0.0f;
    f32 lenSq = normal[2] * normal[2] + (normal[0] * normal[0] + normal[1] * normal[1]);
    f32 len = lenSq;
    if (lenSq > lbl_1_rodata_17A80) {
        len = sqrtApprox(lenSq);
    }
    if (len != lbl_1_rodata_17A80) {
        f32 inv = lbl_1_rodata_17A98 / len;
        normal[0] *= inv;
        normal[1] *= inv;
        normal[2] *= inv;
    }
    f32 d1 = (*(f32*)(self + 0xE8) - v0z) * normal[2] +
             ((*(f32*)(self + 0xE0) - v0x) * normal[0] + (*(f32*)(self + 0xE4) - v0y) * normal[1]);
    f32 a1 = fabsBits(d1);
    if (a1 < *(f32*)(self + 0x114)) {
        if (fn_1_23357C(self_, mesh, idx, normal, (f32*)(self + 0xE0)) == 0) {
            return 0;
        }
        *(f32*)(self + 0x11C) = lbl_1_rodata_17A80;
        *(f32*)(self + 0x30) = *(f32*)(self + 0x60);
        *(f32*)(self + 0x34) = *(f32*)(self + 0x64);
        *(f32*)(self + 0x38) = *(f32*)(self + 0x68);
        *(f32*)(self + 0x3C) = *(f32*)(self + 0x6C);
        *(f32*)(self + 0x50) = lbl_1_rodata_17A80;
        fn_1_28EE64(item_);
        f32 local[4];
        fn_1_2F1D44(local, item + 0x150, normal);
        *(f32*)(self + 0x40) = local[0];
        *(f32*)(self + 0x44) = local[1];
        *(f32*)(self + 0x48) = local[2];
        *(f32*)(self + 0x4C) = local[3];
        *(void**)(self + 0x54) = *(void**)(item + 0x1D0);
        return 1;
    }
    f32 d2 = (*(f32*)(self + 0xF8) - v0z) * normal[2] +
             ((*(f32*)(self + 0xF0) - v0x) * normal[0] + (*(f32*)(self + 0xF4) - v0y) * normal[1]);
    s32 sign = d1 < 0.0f ? (d2 > 0.0f ? 1 : 0) : (d2 < 0.0f ? 1 : 0);
    f32 a2 = fabsBits(d2);
    if (sign == 0 && a2 > *(f32*)(self + 0x114)) {
        return 0;
    }
    f32 t;
    if (sign != 0) {
        t = (a1 - *(f32*)(self + 0x114)) / (a1 + a2);
    } else {
        f32 num = (a1 - a2) - (*(f32*)(self + 0x114) - a2);
        t = num / (a1 - a2);
    }
    f32 f29v = *(f32*)(self + 0x110) * t;
    if (f29v >= *(f32*)(self + 0x11C)) {
        return 0;
    }
    f32 dx = t * *(f32*)(self + 0x100);
    f32 dy = t * *(f32*)(self + 0x104);
    f32 dz = t * *(f32*)(self + 0x108);
    f32 point[4];
    point[0] = dx + *(f32*)(self + 0xE0);
    point[1] = dy + *(f32*)(self + 0xE4);
    point[2] = dz + *(f32*)(self + 0xE8);
    point[3] = 0.0f;
    if (fn_1_23357C(self_, mesh, idx, normal, point) == 0) {
        return 0;
    }
    *(f32*)(self + 0x11C) = f29v;
    *(f32*)(self + 0x30) = dx + *(f32*)(self + 0x60);
    *(f32*)(self + 0x34) = dy + *(f32*)(self + 0x64);
    *(f32*)(self + 0x38) = dz + *(f32*)(self + 0x68);
    *(f32*)(self + 0x3C) = fW;
    fn_1_28EE64(item_);
    f32 local2[4];
    fn_1_2F1D44(local2, item + 0x150, normal);
    *(f32*)(self + 0x40) = local2[0];
    *(f32*)(self + 0x44) = local2[1];
    *(f32*)(self + 0x48) = local2[2];
    *(f32*)(self + 0x4C) = local2[3];
    *(f32*)(self + 0x50) = f29v;
    *(void**)(self + 0x54) = *(void**)(item + 0x1D0);
    return 0;
}

static inline s32 aabbHit(char* self, char* item) {
    if (*(f32*)(self + 0xB0) < *(f32*)(item + 0x20) && *(f32*)(self + 0xD0) < *(f32*)(item + 0x20)) {
        return 0;
    }
    if (*(f32*)(self + 0xA0) > *(f32*)(item + 0x30) && *(f32*)(self + 0xC0) > *(f32*)(item + 0x30)) {
        return 0;
    }
    if (*(f32*)(self + 0xB4) < *(f32*)(item + 0x24) && *(f32*)(self + 0xD4) < *(f32*)(item + 0x24)) {
        return 0;
    }
    if (*(f32*)(self + 0xA4) > *(f32*)(item + 0x34) && *(f32*)(self + 0xC4) > *(f32*)(item + 0x34)) {
        return 0;
    }
    if (*(f32*)(self + 0xB8) < *(f32*)(item + 0x28) && *(f32*)(self + 0xD8) < *(f32*)(item + 0x28)) {
        return 0;
    }
    if (*(f32*)(self + 0xA8) > *(f32*)(item + 0x38) && *(f32*)(self + 0xC8) > *(f32*)(item + 0x38)) {
        return 0;
    }
    return 1;
}

static inline s32 maskOverlap(u32 maskA, u32 maskB) {
    s32 i = 0;
    while (i < 0x20) {
        if ((maskA & (1u << i)) != 0) {
            s32 j = 0;
            while (j < 0x20) {
                if ((maskB & (1u << j)) != 0 &&
                    fn_1_231854(lbl_1_bss_60E68, i + 1, j + 1) != 0) {
                    return 1;
                }
                j++;
            }
        }
        i++;
    }
    return 0;
}

extern "C" s32 fn_1_233D10(void* self_, void* vecA_, void* vecB_, u32 maskA, u32 maskB,
                           f32 radius, f32 fW) {
    char* self = (char*)self_;
    char* vecA = (char*)vecA_;
    char* vecB = (char*)vecB_;
    *(f32*)(self + 0x60) = *(f32*)(vecA + 0);
    *(f32*)(self + 0x64) = *(f32*)(vecA + 4);
    *(f32*)(self + 0x68) = *(f32*)(vecA + 8);
    *(f32*)(self + 0x6C) = *(f32*)(vecA + 0xC);
    *(f32*)(self + 0x70) = *(f32*)(vecB + 0);
    *(f32*)(self + 0x74) = *(f32*)(vecB + 4);
    *(f32*)(self + 0x78) = *(f32*)(vecB + 8);
    *(f32*)(self + 0x7C) = *(f32*)(vecB + 0xC);
    f32 dx = *(f32*)(vecB + 0) - *(f32*)(vecA + 0);
    f32 dy = *(f32*)(vecB + 4) - *(f32*)(vecA + 4);
    f32 dz = *(f32*)(vecB + 8) - *(f32*)(vecA + 8);
    *(f32*)(self + 0x80) = dx;
    *(f32*)(self + 0x84) = dy;
    *(f32*)(self + 0x88) = dz;
    *(f32*)(self + 0x8C) = radius;
    *(f32*)(self + 0x90) = dx;
    *(f32*)(self + 0x94) = dy;
    *(f32*)(self + 0x98) = dz;
    *(f32*)(self + 0x9C) = radius;
    f32 lenSq = dz * dz + (dx * dx + dy * dy);
    f32 len = lenSq;
    if (lenSq > lbl_1_rodata_17A80) {
        len = sqrtApprox(lenSq);
    }
    if (len != lbl_1_rodata_17A80) {
        f32 inv = lbl_1_rodata_17A98 / len;
        *(f32*)(self + 0x90) *= inv;
        *(f32*)(self + 0x94) *= inv;
        *(f32*)(self + 0x98) *= inv;
    } else {
        len = 0.0f;
    }
    *(f32*)(self + 0x110) = len;
    *(f32*)(self + 0x114) = radius;
    *(f32*)(self + 0x118) = radius * radius;
    *(f32*)(self + 0x11C) = radius + (len + radius);
    *(f32*)(self + 0xA0) = *(f32*)(vecA + 0);
    *(f32*)(self + 0xA4) = *(f32*)(vecA + 4);
    *(f32*)(self + 0xA8) = *(f32*)(vecA + 8);
    *(f32*)(self + 0xAC) = *(f32*)(vecA + 0xC);
    *(f32*)(self + 0xB0) = *(f32*)(vecA + 0);
    *(f32*)(self + 0xB4) = *(f32*)(vecA + 4);
    *(f32*)(self + 0xB8) = *(f32*)(vecA + 8);
    *(f32*)(self + 0xBC) = *(f32*)(vecA + 0xC);
    *(f32*)(self + 0xC0) = *(f32*)(vecB + 0);
    *(f32*)(self + 0xC4) = *(f32*)(vecB + 4);
    *(f32*)(self + 0xC8) = *(f32*)(vecB + 8);
    *(f32*)(self + 0xCC) = *(f32*)(vecB + 0xC);
    *(f32*)(self + 0xD0) = *(f32*)(vecB + 0);
    *(f32*)(self + 0xD4) = *(f32*)(vecB + 4);
    *(f32*)(self + 0xD8) = *(f32*)(vecB + 8);
    *(f32*)(self + 0xDC) = *(f32*)(vecB + 0xC);
    *(f32*)(self + 0xA0) -= radius;
    *(f32*)(self + 0xA4) -= radius;
    *(f32*)(self + 0xA8) -= radius;
    *(f32*)(self + 0xB0) += radius;
    *(f32*)(self + 0xB4) += radius;
    *(f32*)(self + 0xB8) += radius;
    *(f32*)(self + 0xC0) -= radius;
    *(f32*)(self + 0xC4) -= radius;
    *(f32*)(self + 0xC8) -= radius;
    *(f32*)(self + 0xD0) += radius;
    *(f32*)(self + 0xD4) += radius;
    *(f32*)(self + 0xD8) += radius;
    s32 i = 0;
    s32 ioff = 0;
    while (i < *(s32*)(self + 0x20)) {
        char* item = *(char**)(*(char**)(self + 0x1C) + ioff);
        u32 itemMaskB = *(u32*)(item + 0x1D0);
        u8 var0;
        if (maskB == 0 || itemMaskB == 0) {
            var0 = 1;
        } else {
            var0 = (maskB & (1u << itemMaskB)) != 0 ? 1 : 0;
        }
        if (var0 != 0) {
            u32 itemMaskA = *(u32*)(item + 0x54);
            u8 var02;
            if (maskA == 0 || itemMaskA == 0) {
                var02 = 1;
            } else {
                var02 = maskOverlap(maskA, itemMaskA) ? 1 : 0;
            }
            if (var02 != 0 && *(s32*)(item + 0x14) != 0x100) {
                s32 kind = *(s32*)(item + 0x14);
                if (kind == 0x400) {
                    if (aabbHit(self, item) != 0) {
                        fn_1_28EE64(item);
                        f32 localA[4];
                        fn_1_2F1DAC(localA, item + 0x190, self + 0x60);
                        *(f32*)(self + 0xE0) = localA[0];
                        *(f32*)(self + 0xE4) = localA[1];
                        *(f32*)(self + 0xE8) = localA[2];
                        *(f32*)(self + 0xEC) = localA[3];
                        fn_1_28EE64(item);
                        f32 localB[4];
                        fn_1_2F1DAC(localB, item + 0x190, self + 0x70);
                        *(f32*)(self + 0xF0) = localB[0];
                        *(f32*)(self + 0xF4) = localB[1];
                        *(f32*)(self + 0xF8) = localB[2];
                        *(f32*)(self + 0xFC) = localB[3];
                        *(f32*)(self + 0x100) = *(f32*)(self + 0xF0) - *(f32*)(self + 0xE0);
                        *(f32*)(self + 0x104) = *(f32*)(self + 0xF4) - *(f32*)(self + 0xE4);
                        *(f32*)(self + 0x108) = *(f32*)(self + 0xF8) - *(f32*)(self + 0xE8);
                        *(f32*)(self + 0x10C) = fW;
                        s32 count = *(s32*)(*(char**)(item + 0x1E0) + 0x20);
                        s32 j = 0;
                        while (j < count) {
                            if (fn_1_23387C(self_, item, j, fW) != 0) {
                                return 1;
                            }
                            j++;
                        }
                    }
                } else if (kind == 0x4) {
                    if (aabbHit(self, item) != 0) {
                        fn_1_28EE64(item);
                        f32 localC[4];
                        fn_1_2F1DAC(localC, item + 0x190, self + 0x60);
                        *(f32*)(self + 0xE0) = localC[0];
                        *(f32*)(self + 0xE4) = localC[1];
                        *(f32*)(self + 0xE8) = localC[2];
                        *(f32*)(self + 0xEC) = localC[3];
                        fn_1_28EE64(item);
                        f32 localD[4];
                        fn_1_2F1DAC(localD, item + 0x190, self + 0x70);
                        *(f32*)(self + 0xF0) = localD[0];
                        *(f32*)(self + 0xF4) = localD[1];
                        *(f32*)(self + 0xF8) = localD[2];
                        *(f32*)(self + 0xFC) = localD[3];
                        *(f32*)(self + 0x100) = *(f32*)(self + 0xF0) - *(f32*)(self + 0xE0);
                        *(f32*)(self + 0x104) = *(f32*)(self + 0xF4) - *(f32*)(self + 0xE4);
                        *(f32*)(self + 0x108) = *(f32*)(self + 0xF8) - *(f32*)(self + 0xE8);
                        *(f32*)(self + 0x10C) = fW;
                        f32 ddx = *(f32*)(self + 0x100);
                        f32 ddy = *(f32*)(self + 0x104);
                        f32 ddz = *(f32*)(self + 0x108);
                        f32 len2Sq = ddz * ddz + (ddx * ddx + ddy * ddy);
                        f32 len2 = len2Sq;
                        if (len2Sq > lbl_1_rodata_17A80) {
                            len2 = sqrtApprox(len2Sq);
                        }
                        f32 radiusSum = *(f32*)(self + 0x114) + len2;
                        f32 point[4];
                        point[0] = *(f32*)(self + 0xE0) + lbl_1_rodata_17AA0 * ddx;
                        point[1] = *(f32*)(self + 0xE4) + lbl_1_rodata_17AA0 * ddy;
                        point[2] = *(f32*)(self + 0xE8) + lbl_1_rodata_17AA0 * ddz;
                        point[3] = radiusSum;
                        List60 list;
                        list.buf = 0;
                        list.count = 0;
                        list.cap = 0x80000000;
                        fn_1_28CA70(item, point, &list, 0, *(f32*)(self + 0xE0), point[2],
                                    *(f32*)(self + 0xE8), point[1], lbl_1_rodata_17AA0,
                                    *(f32*)(self + 0xE4), radiusSum);
                        s32 k = 0;
                        s32 koff = 0;
                        while (k < list.count) {
                            s32 idx = *(s32*)((char*)list.buf + koff);
                            if (fn_1_23387C(self_, item, idx, fW) != 0) {
                                if ((list.cap & 0x80000000) == 0) {
                                    fn_1_236F64(list.buf, list.cap * 8, 4);
                                }
                                return 1;
                            }
                            k++;
                            koff += 8;
                        }
                        if ((list.cap & 0x80000000) == 0) {
                            fn_1_236F64(list.buf, list.cap * 8, 4);
                        }
                    }
                }
            }
        }
        i++;
        ioff += 4;
    }
    return *(f32*)(self + 0x11C) <= *(f32*)(self + 0x110) ? 1 : 0;
}

extern "C" s32 fn_1_2345EC(void* arg0_, void* arg1_, f32 fW) {
    char* arg0 = (char*)arg0_;
    char* arg1 = (char*)arg1_;
    f32 val = *(f32*)(arg1 + 8);
    *(u8*)(arg0 + 0x111) = 1;
    if (*(f32*)(arg0 + 0xC0) >= val) {
        fn_1_2346B0(arg0 + 0x90, &val, fW);
        fn_1_234664(arg0 + 0x120, arg1_);
        return 1;
    }
    return 0;
}

extern "C" void fn_1_234664(void* dst_, void* src_) {
    char* dst = (char*)dst_;
    char* src = (char*)src_;
    *(s32*)(dst + 4) = *(s32*)(src + 4);
    *(f32*)(dst + 8) = *(f32*)(src + 8);
    *(f32*)(dst + 0x10) = *(f32*)(src + 0x10);
    *(f32*)(dst + 0x14) = *(f32*)(src + 0x14);
    *(f32*)(dst + 0x18) = *(f32*)(src + 0x18);
    *(f32*)(dst + 0x1C) = *(f32*)(src + 0x1C);
    *(s32*)(dst + 0x20) = *(s32*)(src + 0x20);
    *(f32*)(dst + 0x24) = *(f32*)(src + 0x24);
    *(s32*)(dst + 0x28) = *(s32*)(src + 0x28);
}

extern "C" void fn_1_2346B0(void* arg0_, f32* arg1, f32 fW) {
    char* arg0 = (char*)arg0_;
    f32 t = *arg1;
    *(f32*)(arg0 + 0x30) = t;
    *(f32*)(arg0 + 0x20) = *(f32*)(arg0 + 0x10) + t * *(f32*)(arg0 + 0x40);
    *(f32*)(arg0 + 0x24) = *(f32*)(arg0 + 0x14) + t * *(f32*)(arg0 + 0x44);
    *(f32*)(arg0 + 0x28) = *(f32*)(arg0 + 0x18) + t * *(f32*)(arg0 + 0x48);
    *(f32*)(arg0 + 0x2C) = fW;
    fn_1_2334E8(arg0_);
}

extern "C" s32 fn_1_23471C(void* arg0_, s32 arg1) {
    char* arg0 = (char*)arg0_;
    return *fn_1_23474C(arg0 + 0x1C, arg1);
}
