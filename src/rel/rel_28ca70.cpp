// REL unit .text 0x28CA70..0x28D728 (from auto/tu_28ca70):
// fn_1_28CA70: run fn_1_2B06A8(local, self[0x1E4], a, b) (third arg unused).
// fn_1_28CAB4: validate the three float rows at +0x120/+0x124/+0x128 of a
//   transform: when one is NaN/Inf copy lbl_1_bss_68C50 to +0x120..0x12C,
//   rescale the matrix at +0xF0.. via fn_1_2F1150 and lbl_1_rodata_1AE6C.
// fn_1_28CCD0: AABB of the +0x14 transformed points of self[0x1E0] via
//   fn_1_28AF00, stored as min.xyz/w and max.xyz/w at out.
// fn_1_28CE50: rebuild the box at +0x20/+0x30 from the vertex set, the
//   matrix at +0x40 from +0xE0 (or from the mesh at +0x60), then a
//   type-dependent refresh (0x400, 4).
// fn_1_28D1C0: deleting dtor (vtable chain data_3663C/data_33E84,
//   fn_1_2321F8 on +8, data_3CF0, free with 0x13 when the s16 flag > 0).
// fn_1_28D280: forward to fn_1_28D2D8 with fn_1_2665B4(self).
// fn_1_28D2D8: recursive walk of a node tree, appends node[0x70] into the
//   list when a node is empty, else ORs the children's results.
// fn_1_28D3E4: transform a point by self+0x20, build the +/- corner pair
//   and run fn_1_28D4B4.
// fn_1_28D4B4: segment (two points at b+0/+0x10) against the box at
//   a+0x40..0x68 with origin at a+0x10; returns whether the slab interval
//   is non-empty.

typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

extern f32 lbl_1_bss_68C50[4];
extern f32 lbl_1_bss_66CFC;
extern u8 lbl_1_data_36578[];
extern char lbl_1_data_3663C[];
extern char lbl_1_data_33E84[];
extern char lbl_1_data_33DF8[];
extern char lbl_1_data_3CF0[];
extern f32 lbl_1_rodata_1AE38;
extern f32 lbl_1_rodata_1AE58;
extern f32 lbl_1_rodata_1AE6C;
extern f32 lbl_1_rodata_1AE70;
extern f32 lbl_1_rodata_1AEE0;

extern "C" {
void fn_1_2B06A8(void* out, u32 a, void* b, void* c);
void fn_1_2A82BC(void* a, void* b, void* c, void* d, f32 e);
void fn_1_2F1150(void* m);
void fn_1_2F1884(void* out, void* src);
void fn_1_2F1DAC(void* out, void* a, void* b);
void fn_1_2F1E90(void* m, void* p);
void fn_1_28AF00(f32* out, void* obj, s32 i);
void fn_1_28AC68(f32* out, void* obj, s32 i);
void fn_1_28EE64(void* obj);
void fn_1_28B0CC(void* obj);
void fn_1_28B11C(void* obj);
void fn_1_28AFDC(void* obj);
void fn_1_28B02C(void* obj);
void fn_1_28B07C(void* obj);
void fn_1_2A6B1C(void* obj, int one);
void fn_1_2321F8(void* obj, int zero);
void fn_1_236F64(void* obj, u32 size, int n);
void* fn_1_2665B4(void* obj);
void fn_1_23A1C8(void* list, void* at, int n, void* item, ...);
void fn_1_28C830(void* out, void* a, void* b);
void fn_1_2EE878(void* a, void* b, void* c, void* d);
void* fn_1_264330(void* obj);
void fn_1_2659E8(void* a, void* b);
int fn_1_28D2D8(char* a, void* b, void* c, char* node);
int fn_1_28D3E4(char* self, f32* vec);
int fn_1_28D4B4(char* a, f32* b);
}

extern "C" void fn_1_28CA70(char* self, void* a, void* b, void* c) {
    char local[0x30];
    fn_1_2B06A8(local, *(u32*)(self + 0x1E4), a, b);
}

static int badFloat(f32 v) {
    return (v != v) || (v > 3.402823466e38f) || (v < -3.402823466e38f);
}

extern "C" s32 fn_1_28CAB4(char* self) {
    f32 scale = lbl_1_rodata_1AE6C;
    s32 i;
    fn_1_2A82BC(self, self + 0x120, self + 0xF0, self + 0x130,
                lbl_1_rodata_1AE58);
    if (badFloat(*(f32*)(self + 0x120)) ||
        badFloat(*(f32*)(self + 0x124)) ||
        badFloat(*(f32*)(self + 0x128))) {
        for (i = 0; i < 4; i++) {
            *(f32*)(self + 0x120 + i * 4) = lbl_1_bss_68C50[i];
        }
        fn_1_2F1150(self + 0xF0);
        for (i = 0; i < 3; i++) {
            *(f32*)(self + 0xF0 + i * 4) *= scale;
            *(f32*)(self + 0x100 + i * 4) *= scale;
            *(f32*)(self + 0x110 + i * 4) *= scale;
        }
    }
    return 1;
}

extern "C" void fn_1_28CCD0(f32* out, char* self) {
    f32 minX = lbl_1_bss_66CFC;
    f32 maxX = -lbl_1_bss_66CFC;
    f32 minY = lbl_1_bss_66CFC;
    f32 maxY = -lbl_1_bss_66CFC;
    f32 minZ = lbl_1_bss_66CFC;
    f32 maxZ = -lbl_1_bss_66CFC;
    f32 w;
    s32 count;
    s32 i;
    f32 p[3];
    count = *(s32*)(*(char**)(self + 0x1E0) + 0x14);
    for (i = 0; i < count; i++) {
        fn_1_28AF00(p, self, i);
        if (p[0] < minX) minX = p[0];
        if (p[1] < minY) minY = p[1];
        if (p[2] < minZ) minZ = p[2];
        if (p[0] > maxX) maxX = p[0];
        if (p[1] > maxY) maxY = p[1];
        if (p[2] > maxZ) maxZ = p[2];
    }
    out[0] = minX;
    out[1] = minY;
    out[2] = minZ;
    out[3] = w;
    out[4] = maxX;
    out[5] = maxY;
    out[6] = maxZ;
    out[7] = w;
}

extern "C" void fn_1_28CE50(char* self, f32 arg1) {
    f32 w;
    void* p = fn_1_264330(self);
    f32 minX, minY, minZ, maxX, maxY, maxZ;
    char* obj;
    s32 count;
    s32 i;
    f32 pts[4];
    f32 m[12];
    f32 v[4];
    f32 center[3];
    fn_1_2659E8(p, *(void**)(self + 0x1E0));
    obj = *(char**)(self + 0x18);
    if (obj != 0 && (*(u8*)(obj + 0x18) & 0x80)) {
        minX = lbl_1_bss_66CFC;
        minY = minX;
        minZ = minX;
        maxX = -minX;
        maxY = maxX;
        maxZ = maxX;
        count = *(s32*)(*(char**)(self + 0x1E0) + 0x14);
        for (i = 0; i < count; i++) {
            fn_1_28AC68(pts, self, i);
            if (pts[0] < minX) minX = pts[0];
            if (pts[1] < minY) minY = pts[1];
            if (pts[2] < minZ) minZ = pts[2];
            if (pts[0] > maxX) maxX = pts[0];
            if (pts[1] > maxY) maxY = pts[1];
            if (pts[2] > maxZ) maxZ = pts[2];
        }
        f32 pad = arg1 * lbl_1_rodata_1AE70;
        minX -= pad;
        maxX += pad;
        minY -= pad;
        maxY += pad;
        minZ -= pad;
        maxZ += pad;
        *(f32*)(self + 0x20) = minX;
        *(f32*)(self + 0x24) = minY;
        *(f32*)(self + 0x28) = minZ;
        *(f32*)(self + 0x2C) = w;
        *(f32*)(self + 0x30) = maxX;
        *(f32*)(self + 0x34) = maxY;
        *(f32*)(self + 0x38) = maxZ;
        *(f32*)(self + 0x3C) = w;
        center[0] = lbl_1_rodata_1AE70 * (maxX + minX);
        center[1] = lbl_1_rodata_1AE70 * (maxY + minY);
        center[2] = lbl_1_rodata_1AE70 * (maxZ + minZ);
        fn_1_2F1884(m, *(void**)(self + 0xE0));
        fn_1_2F1DAC(v, m, center);
        *(f32*)(self + 0x40) = v[0];
        *(f32*)(self + 0x44) = v[1];
        *(f32*)(self + 0x48) = v[2];
        *(f32*)(self + 0x4C) = v[3];
    } else {
        char* mesh = *(char**)(self + 0x1E0);
        f32 t;
        fn_1_2EE878(*(void**)(mesh + 0x18), *(void**)(mesh + 0x14),
                    v, center);
        fn_1_2F1DAC(pts, self + 0x60, v);
        *(f32*)(self + 0x40) = pts[0];
        *(f32*)(self + 0x44) = pts[1];
        *(f32*)(self + 0x48) = pts[2];
        *(f32*)(self + 0x4C) = pts[3];
        fn_1_28EE64(self);
        fn_1_2F1E90(self + 0x150, v);
        t = arg1 * lbl_1_rodata_1AE70 + center[0];
        center[0] = t;
        *(f32*)(self + 0x20) = v[0] - t;
        *(f32*)(self + 0x24) = v[1] - t;
        *(f32*)(self + 0x28) = v[2] - t;
        *(f32*)(self + 0x2C) = w;
        *(f32*)(self + 0x30) = v[0] + t;
        *(f32*)(self + 0x34) = v[1] + t;
        *(f32*)(self + 0x38) = v[2] + t;
        *(f32*)(self + 0x3C) = w;
    }
    if (*(s32*)(self + 0x14) == 0x400) {
        fn_1_28B0CC(self);
        fn_1_28B11C(self);
    }
    if (*(s32*)(self + 0x14) == 4) {
        char* o = *(char**)(self + 0x18);
        if (*(u8*)(o + 0x18) & 0x80) {
            if (lbl_1_data_36578[0] != 0) {
                fn_1_28AFDC(self);
            } else {
                fn_1_28B02C(self);
            }
        } else {
            fn_1_28B07C(self);
        }
    }
}

extern "C" void* fn_1_28D1C0(char* obj_, s16 flag) {
    char* obj = obj_;
    if (obj == 0) {
        return obj;
    }
    *(char**)(obj + 0) = lbl_1_data_3663C;
    fn_1_2A6B1C(obj, 1);
    if (obj != 0) {
        *(char**)(obj + 0) = lbl_1_data_33E84;
        fn_1_2A6B1C(obj, 1);
        if (obj + 8 != 0) {
            fn_1_2321F8(obj + 8, 0);
        }
        if (obj != 0) {
            *(char**)(obj + 0) = lbl_1_data_3CF0;
        }
    }
    if (flag > 0) {
        fn_1_236F64(obj, *(u32*)(obj + 4), 0x13);
    }
    return obj;
}

extern "C" int fn_1_28D280(char* self, void* a, void* b) {
    void* p = fn_1_2665B4(self);
    return fn_1_28D2D8(self, a, b, (char*)p);
}

#pragma dont_inline on
extern "C" int fn_1_28D2D8(char* a, void* b, void* c, char* node) {
    if (node == 0) {
        return 0;
    }
    if (!fn_1_28D3E4(node + 0x10, (f32*)b)) {
        return 0;
    }
    if (*(u32*)(node + 0) == 0 && *(u32*)(node + 4) == 0) {
        u32 v = *(u32*)(node + 0x70);
        fn_1_23A1C8(c, *(char**)((char*)c + 8) + *(s32*)((char*)c + 4) * 4, 1, &v);
        return 1;
    }
    {
        int r1 = fn_1_28D2D8(a, b, c, *(char**)(node + 0));
        int r2 = fn_1_28D2D8(a, b, c, *(char**)(node + 4));
        return (r1 != 0 || r2 != 0);
    }
}
#pragma dont_inline off

extern "C" int fn_1_28D3E4(char* self, f32* vec) {
    f32 m[12];
    char box[0x70];
    f32 corners[8];
    f32 w;
    fn_1_2F1884(m, self + 0x20);
    fn_1_28C830(box, vec, m);
    corners[0] = -*(f32*)(self + 0x10);
    corners[1] = -*(f32*)(self + 0x14);
    corners[2] = -*(f32*)(self + 0x18);
    corners[3] = w;
    corners[4] = *(f32*)(self + 0x10);
    corners[5] = *(f32*)(self + 0x14);
    corners[6] = *(f32*)(self + 0x18);
    corners[7] = *(f32*)(self + 0x1C);
    {
        int r = fn_1_28D4B4(box, corners);
        *(char**)(box + 0) = lbl_1_data_33DF8;
        *(char**)(box + 0) = lbl_1_data_3CF0;
        return r;
    }
}

extern "C" int fn_1_28D4B4(char* a, f32* b) {
    f32 tmin = -lbl_1_bss_66CFC;
    f32 tmax = lbl_1_bss_66CFC;
    f32 d, inv, t0, t1;
    if (!((b[0] <= *(f32*)(a + 0x60)) &&
          (b[0x10] >= *(f32*)(a + 0x50)) &&
          (b[1] <= *(f32*)(a + 0x64)) &&
          (b[0x14] >= *(f32*)(a + 0x54)) &&
          (b[2] <= *(f32*)(a + 0x68)) &&
          (b[0x18] >= *(f32*)(a + 0x58)))) {
        return 0;
    }
    d = *(f32*)(a + 0x40);
    inv = ((d < 0 ? -d : d) < lbl_1_rodata_1AEE0) ? lbl_1_bss_66CFC
                                                  : lbl_1_rodata_1AE58 / d;
    t0 = inv * (b[0] - *(f32*)(a + 0x10));
    t1 = inv * (b[0x10] - *(f32*)(a + 0x10));
    if (t0 > t1) {
        f32 tmp = t0;
        t0 = t1;
        t1 = tmp;
    }
    if (t1 < 0.0f) {
        return 0;
    }
    if (t0 > tmin) tmin = t0;
    if (t1 < tmax) tmax = t1;

    d = *(f32*)(a + 0x44);
    inv = ((d < 0 ? -d : d) < lbl_1_rodata_1AEE0) ? lbl_1_bss_66CFC
                                                  : lbl_1_rodata_1AE58 / d;
    t0 = inv * (b[1] - *(f32*)(a + 0x14));
    t1 = inv * (b[0x14] - *(f32*)(a + 0x14));
    if (t0 > t1) {
        f32 tmp = t0;
        t0 = t1;
        t1 = tmp;
    }
    if (t1 < 0.0f) {
        return 0;
    }
    if (t0 > tmin) tmin = t0;
    if (t1 < tmax) tmax = t1;
    if (tmax < tmin) {
        return 0;
    }

    d = *(f32*)(a + 0x48);
    inv = ((d < 0 ? -d : d) < lbl_1_rodata_1AEE0) ? lbl_1_bss_66CFC
                                                  : lbl_1_rodata_1AE58 / d;
    t0 = inv * (b[2] - *(f32*)(a + 0x18));
    t1 = inv * (b[0x18] - *(f32*)(a + 0x18));
    if (t0 > t1) {
        f32 tmp = t0;
        t0 = t1;
        t1 = tmp;
    }
    if (t1 < 0.0f) {
        return 0;
    }
    if (t0 > tmin) tmin = t0;
    if (t1 < tmax) tmax = t1;
    return tmin <= tmax;
}
