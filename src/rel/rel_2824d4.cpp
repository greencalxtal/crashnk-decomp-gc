// REL unit .text 0x2824D4..0x282794 (from auto/tu_2824d4):
// fn_1_2824D4: this-adjustor thunk (-8) into fn_1_23239C, forwarding the
//   second argument (r4 untouched).
// fn_1_2824DC: initialises 7 min/max pairs from lbl_1_bss_66C24 and folds
//   the projection of three vertices (u16 indices into 0x10-stride records)
//   onto the 7 planes at lbl_1_bss_66C30.
// fn_1_282588: same 7 planes, one vertex, interval dot -/+ k*|n|^2.
// fn_1_28262C: slab test of a segment against the 7 planes, using the
//   precomputed min/max array, returns whether the t interval is non-empty.
// fn_1_282794: transforms the 8 corners of a box (centre at arg1+0x10,
//   half extent f1) through fn_1_2F1F24(arg2, arg1+0x20) and projects them
//   onto the 7 planes into 7 min/max pairs.

typedef unsigned char u8;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef signed short s16;
typedef float f32;

extern f32 lbl_1_bss_66C24;
extern f32 lbl_1_bss_66C30[7 * 4];
extern f32 lbl_1_rodata_1AC7C;
extern f32 lbl_1_rodata_1AC80;
extern f32 lbl_1_rodata_1AC84;

extern "C" {
void* fn_1_23239C(void* arg0, s16 arg1);
void fn_1_2F1E90(void* transform, f32* point);
void fn_1_2F1F24(f32* out, void* a, void* b);
}

extern "C" void fn_1_2824D4(void* arg0, s16 arg1) {
    fn_1_23239C((char*)arg0 - 8, arg1);
}

extern "C" void fn_1_2824DC(f32* out, char* verts, u16* indices) {
    f32 hi = lbl_1_bss_66C24;
    f32 lo = -hi;
    s32 i;
    s32 j;
    for (i = 0; i < 7; i++) {
        out[i] = hi;
        out[i + 7] = lo;
    }
    for (i = 0; i < 7; i++) {
        f32* plane = lbl_1_bss_66C30 + i * 4;
        for (j = 0; j < 3; j++) {
            f32* v = (f32*)(verts + indices[j] * 0x10);
            f32 d = (plane[2] * v[2]) + ((plane[0] * v[0]) + (plane[1] * v[1]));
            if (d < out[i]) {
                out[i] = d;
            }
            if (d > out[i + 7]) {
                out[i + 7] = d;
            }
        }
    }
}

extern "C" void fn_1_282588(f32* out, f32* verts, f32 arg2, f32 arg3) {
    f32 k = arg2 + arg3;
    f32 vx = verts[0];
    f32 vy = verts[1];
    f32 vz = verts[2];
    s32 i;
    for (i = 0; i < 7; i++) {
        f32* plane = lbl_1_bss_66C30 + i * 4;
        f32 p0 = plane[0];
        f32 p1 = plane[1];
        f32 p2 = plane[2];
        f32 n2 = (p2 * p2) + ((p0 * p0) + (p1 * p1));
        f32 d = (p2 * vz) + ((p0 * vx) + (p1 * vy));
        f32 span = k * n2;
        f32 lo = d - span;
        f32 hi = d + span;
        out[i] = lo;
        out[i + 7] = hi;
        if (lo > hi) {
            out[i] = hi;
            out[i + 7] = lo;
        }
    }
}

extern "C" s32 fn_1_28262C(f32* mins, char* arg1) {
    f32 w = lbl_1_bss_66C24;
    f32 maxLo = -w;
    f32 minHi = w;
    f32 a0 = *(f32*)(arg1 + 0x10);
    f32 a1 = *(f32*)(arg1 + 0x14);
    f32 a2 = *(f32*)(arg1 + 0x18);
    f32 b0 = *(f32*)(arg1 + 0x40);
    f32 b1 = *(f32*)(arg1 + 0x44);
    f32 b2 = *(f32*)(arg1 + 0x48);
    f32 bound = *(f32*)(arg1 + 0x30);
    s32 i;
    for (i = 0; i < 7; i++) {
        f32* plane = lbl_1_bss_66C30 + i * 4;
        f32 p0 = plane[0];
        f32 p1 = plane[1];
        f32 p2 = plane[2];
        f32 da = (p2 * b2) + ((p0 * b0) + (p1 * b1));
        f32 db = (p2 * a2) + ((p0 * a0) + (p1 * a1));
        f32 inv;
        f32 t0;
        f32 t1;
        f32 absda = (da < 0.0f) ? -da : da;
        if (absda < lbl_1_rodata_1AC84) {
            inv = (da < lbl_1_rodata_1AC7C) ? -w : w;
        } else {
            inv = lbl_1_rodata_1AC80 / da;
        }
        t0 = inv * (mins[i] - db);
        t1 = inv * (mins[i + 7] - db);
        if (da < lbl_1_rodata_1AC7C) {
            f32 tmp = t0;
            t0 = t1;
            t1 = tmp;
        }
        if (t0 > bound) {
            return 0;
        }
        if (t1 < lbl_1_rodata_1AC7C) {
            return 0;
        }
        if (t0 > maxLo) {
            maxLo = t0;
        }
        if (t1 < minHi) {
            minHi = t1;
        }
    }
    return maxLo <= minHi;
}

extern "C" f32* fn_1_282794(f32* out, char* arg1, void* arg2, f32 halfExtent) {
    f32 matrix[12];
    f32 xform[12];
    f32 point[3];
    f32 cx = *(f32*)(arg1 + 0x10) + halfExtent;
    f32 cy = *(f32*)(arg1 + 0x14) + halfExtent;
    f32 cz = *(f32*)(arg1 + 0x18) + halfExtent;
    f32 w = lbl_1_bss_66C24;
    s32 i;
    s32 j;
    fn_1_2F1F24(matrix, arg2, arg1 + 0x20);
    for (i = 0; i < 12; i++) {
        xform[i] = matrix[i];
    }
    for (i = 0; i < 7; i++) {
        out[i] = w;
        out[i + 7] = -w;
    }
    for (i = 0; i < 8; i++) {
        point[0] = (i & 1) ? -cx : cx;
        point[1] = (i & 2) ? -cy : cy;
        point[2] = (i & 4) ? -cz : cz;
        fn_1_2F1E90(xform, point);
        for (j = 0; j < 7; j++) {
            f32* plane = lbl_1_bss_66C30 + j * 4;
            f32 d = (plane[2] * point[2]) +
                    ((plane[0] * point[0]) + (plane[1] * point[1]));
            if (d < out[j]) {
                out[j] = d;
            }
            if (d > out[j + 7]) {
                out[j + 7] = d;
            }
        }
    }
    return out;
}
