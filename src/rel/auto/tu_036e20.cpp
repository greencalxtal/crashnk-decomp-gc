// main_rel unit .text 0x36E20-0x37DF4 (carved from auto/tu_036e20).
//
// fn_1_36E20, fn_1_37264 and fn_1_37568 walk entry lists and emit four corner
// points per entry (oriented boxes: quaternion from an angle and axis, then
// fn_1_17E3C / fn_1_17D24 rotate the three axes). fn_1_37C78 normalizes a
// vector into the physics block. fn_1_37860 places an entry of lbl_1_bss_4A270
// along a heading and writes its result to the caller's buffers.
//
// Names are local placeholders: only offsets and call targets are verified.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#include "fake_tgmath.h"

typedef signed long s32;
typedef unsigned long u32;
typedef unsigned char u8;
typedef float f32;
typedef double f64;

#define AT(T, p, o) (*(T*)((char*)(p) + (o)))

extern "C" unsigned long strlen(const char* s);
extern "C" s32 fn_8003D900(const char* a, const char* b, int n);
extern "C" u8 fn_8005A5AC(void* obj, void* meta);
extern "C" void* fn_1_13A638(void* self, void* a, void* b, void* c, void* d, void* e);
extern "C" s32 fn_1_13B048(void* list, void* item);
extern "C" void fn_1_17E3C(float* out, float* q, float* v);
extern "C" void fn_1_17D24(float* q, float* v);
extern "C" double cos(double x);
extern "C" double sin(double x);

extern "C" float lbl_1_rodata_14260;
extern "C" float lbl_1_rodata_14264;
extern "C" void* lbl_1_bss_4A00C;
extern "C" void* lbl_1_bss_4A260;
extern "C" void* lbl_1_bss_4A268;
extern "C" void* lbl_1_bss_4A270;

typedef void* (*CbFn)(void* name, u8 flag);

// Points for an oriented box: centre c, half-size-like vector v, rotation from
// angle and axis (q = [cos, 0,0,0, sin*axis]); the four points are c, c+Y, c+X,
// c+Z, passed to fn_1_13A638 in that order (reversed argument order, as retail)
// with the extra argument extra; the result goes into list obj.
static void emitOriented(void* alloc, void* obj, const float* c, const float* v,
                         const float* axis, float angle, float k, void* extra) {
    float zero = lbl_1_rodata_14264;
    float sn = (float)sin(angle);
    float q[8];
    q[0] = (float)cos(angle);
    q[4] = axis[0] * sn;
    q[5] = axis[1] * sn;
    q[6] = axis[2] * sn;

    float out[4];
    fn_1_17E3C(out, q, (float*)v);
    float cx = c[0] - k * out[0];
    float cy = c[1] - k * out[1];
    float cz = c[2] - k * out[2];

    float X[4] = {v[0], zero, zero, zero};
    float Y[4] = {zero, v[1], zero, zero};
    float Z[4] = {zero, zero, v[2], zero};
    fn_1_17D24(q, X);
    fn_1_17D24(q, Y);
    fn_1_17D24(q, Z);

    float P0[3] = {cx + Z[0], cy + Z[1], cz + Z[2]};
    float P1[3] = {cx + Y[0], cy + Y[1], cz + Y[2]};
    float P2[3] = {cx + X[0], cy + X[1], cz + X[2]};
    float P3[3] = {cx, cy, cz};
    void* res = fn_1_13A638(alloc, P3, P2, P1, P0, extra);
    fn_1_13B048(obj, res);
}

// fn_1_36E20(self, obj, data, alloc, cb): self is unused. For every entry of
// the lbl_1_bss_4A268 table whose name matches data (fn_8003D900 == 0), emits
// points into obj. Lists at table+0x10 hold axis-aligned boxes (centre
// +0x0C..0x14, size +0x18..0x20); lists at table+0x8 hold oriented boxes.
// cb (may be null) is called with the entry name and a flag; its result is
// the extra argument of the point call. Returns the number of emitted entries.
extern "C" s32 fn_1_36E20(void* self, void* obj, void* data, void* alloc, void* cb) {
    void* table = lbl_1_bss_4A268;
    s32 count = 0;
    if (table == 0) {
        return 0;
    }

    void* list = AT(void*, table, 0x10);
    for (s32 j = 0; j < AT(s32, list, 0x8); j++) {
        void* item = AT(void**, list, 0x10)[j];
        if (fn_8003D900(AT(char*, item, 0x8), (char*)data, strlen((char*)data)) != 0) {
            continue;
        }
        float k = lbl_1_rodata_14260;
        float sx = AT(float, item, 0x18);
        float sy = AT(float, item, 0x1C);
        float sz = AT(float, item, 0x20);
        float lx = AT(float, item, 0xC) - k * sx;
        float ly = AT(float, item, 0x10) - k * sy;
        float lz = AT(float, item, 0x14) - k * sz;
        float hx = lx + sx;
        float hy = ly + sy;
        float hz = lz + sz;
        float A[3] = {lx, ly, lz};
        float B[3] = {hx, ly, lz};
        float C[3] = {lx, hy, lz};
        float D[3] = {lx, ly, hz};
        void* r8 = 0;
        if (cb != 0) {
            r8 = ((CbFn)cb)(AT(void*, item, 0x8), 0);
        }
        void* res = fn_1_13A638(alloc, A, B, C, D, r8);
        fn_1_13B048(obj, res);
        count++;
    }

    list = AT(void*, table, 0x8);
    for (s32 j = 0; j < AT(s32, list, 0x8); j++) {
        void* item = AT(void**, list, 0x10)[j];
        if (fn_8003D900(AT(char*, item, 0x8), (char*)data, strlen((char*)data)) != 0) {
            continue;
        }
        float k = lbl_1_rodata_14260;
        void* r8 = 0;
        if (cb != 0) {
            r8 = ((CbFn)cb)(AT(void*, item, 0x8), 1);
        }
        emitOriented(alloc, obj, (const float*)((char*)item + 0x1C),
                     (const float*)((char*)item + 0x28), (const float*)((char*)item + 0x0C),
                     k * AT(float, item, 0x18), k, r8);
        count++;
    }
    return count;
}

// fn_1_37264(self, obj, alloc): oriented-box entries of table lbl_1_bss_4A270
// whose filter fn_8005A5AC(item, lbl_1_bss_4A00C) is non-zero.
extern "C" void fn_1_37264(void* self, void* obj, void* alloc) {
    void* table = lbl_1_bss_4A270;
    if (table == 0) {
        return;
    }
    void* list = AT(void*, table, 0x8);
    for (s32 j = 0; j < AT(s32, list, 0x8); j++) {
        void* item = AT(void**, list, 0x10)[j];
        if (item == 0 || fn_8005A5AC(item, lbl_1_bss_4A00C) == 0) {
            continue;
        }
        float k = lbl_1_rodata_14260;
        emitOriented(alloc, obj, (const float*)((char*)item + 0x8),
                     (const float*)((char*)item + 0x14), (const float*)((char*)item + 0x20),
                     k * AT(float, item, 0x2C), k, item);
    }
}

// fn_1_37568(self, obj, alloc): like fn_1_37264, but the list at table+0x8
// holds 0x40-byte records stored inline (no pointer indirection).
extern "C" void fn_1_37568(void* self, void* obj, void* alloc) {
    void* table = lbl_1_bss_4A260;
    if (table == 0) {
        return;
    }
    void* list = AT(void*, table, 0x8);
    for (s32 j = 0; j < AT(s32, list, 0x8); j++) {
        char* item = (char*)AT(char*, list, 0x10) + j * 0x40;
        float k = lbl_1_rodata_14260;
        emitOriented(alloc, obj, (const float*)(item + 0x4),
                     (const float*)(item + 0x20), (const float*)(item + 0x10),
                     k * AT(float, item, 0x1C), k, item);
    }
}
// fn_1_37C78: stores the input vector (4 floats) into the physics block at
// body+0x94, copies it to body+0x40..0x5C, normalizes the xyz copy at
// body+0x50..0x58 and stores its length at body+0x60. If that length is at
// most lbl_1_rodata_14288, body+0x50..0x5C is reset to body+0x10..0x1C.
extern "C" float lbl_1_rodata_14264;
extern "C" float lbl_1_rodata_14268;
extern "C" float lbl_1_rodata_14288;

extern "C" void fn_1_37C78(void* body, float* in) {
    void* phys = AT(void*, body, 0x94);
    AT(float, phys, 0x60) = in[0];
    AT(float, phys, 0x64) = in[1];
    AT(float, phys, 0x68) = in[2];
    AT(float, phys, 0x6C) = in[3];
    AT(float, body, 0x40) = AT(float, phys, 0x60);
    AT(float, body, 0x44) = AT(float, phys, 0x64);
    AT(float, body, 0x48) = AT(float, phys, 0x68);
    AT(float, body, 0x4C) = AT(float, phys, 0x6C);
    AT(float, body, 0x50) = AT(float, body, 0x40);
    AT(float, body, 0x54) = AT(float, body, 0x44);
    AT(float, body, 0x58) = AT(float, body, 0x48);
    AT(float, body, 0x5C) = AT(float, body, 0x4C);

    float x = AT(float, body, 0x50);
    float y = AT(float, body, 0x54);
    float z = AT(float, body, 0x58);
    float len = z * z + (x * x + y * y);
    if (len > lbl_1_rodata_14264) {
        len = sqrtf(len);
    }
    if (len != lbl_1_rodata_14264) {
        float inv = lbl_1_rodata_14268 / len;
        AT(float, body, 0x50) = x * inv;
        AT(float, body, 0x54) = y * inv;
        AT(float, body, 0x58) = z * inv;
    }
    AT(float, body, 0x60) = len;
    if (len <= lbl_1_rodata_14288) {
        AT(float, body, 0x50) = AT(float, body, 0x10);
        AT(float, body, 0x54) = AT(float, body, 0x14);
        AT(float, body, 0x58) = AT(float, body, 0x18);
        AT(float, body, 0x5C) = AT(float, body, 0x1C);
    }
}

// fn_1_37860(unused, self, body, out1, out2): if self+0x30 is set, picks the
// entry of lbl_1_bss_4A270 at index fn_1_198504(self) (kept only if
// fn_8005A5AC accepts it), builds a quaternion from its angle (+0x2C) and axis
// (+0x20..0x28), rotates the up vector with it, and writes a point into out1
// and the quaternion into out2. Returns 1 on success, 0 when disabled.
// shortcut: retail reads the entry without a null check; this returns 0 for a
// missing entry, retail returns 1 with garbage. Revisit if a caller needs it.
extern "C" float lbl_1_rodata_14264;
extern "C" float lbl_1_rodata_14268;
extern "C" float lbl_1_rodata_14280;
extern "C" float lbl_1_rodata_14284;
extern "C" void* lbl_1_bss_60E68;
extern "C" s32 fn_1_198504(void* self);
extern "C" void fn_1_1983C0(void* self);
extern "C" void fn_1_37C78(void* body, float* in);

extern "C" s32 fn_1_37860(void* unused, void* self, void* body, float* out1, float* out2) {
    if (AT(u8, self, 0x30) == 0) {
        return 0;
    }
    s32 idx = fn_1_198504(self);
    fn_1_1983C0(self);
    void* list = AT(void*, lbl_1_bss_4A270, 0x8);
    void* item = AT(void**, list, 0x10)[idx];
    if (item == 0 || fn_8005A5AC(item, lbl_1_bss_4A00C) == 0) {
        return 0;
    }

    float zero = lbl_1_rodata_14264;
    float one = lbl_1_rodata_14268;
    float k = lbl_1_rodata_14260;

    // quaternion q: w at [0], xyz at [4..6] = axis * sin(angle)
    float q[8];
    float ang = k * AT(float, item, 0x2C);
    float v[3] = {AT(float, item, 0x20), AT(float, item, 0x24), AT(float, item, 0x28)};
    q[0] = (float)cos(ang);
    float sn = (float)sin(ang);
    q[4] = v[0] * sn;
    q[5] = v[1] * sn;
    q[6] = v[2] * sn;

    // rotated up vector; its length scales the vector handed to fn_1_37C78
    float up[3] = {zero, one, zero};
    float out4[4];
    fn_1_17E3C(out4, q, up);

    float bx = AT(float, body, 0x40);
    float by = AT(float, body, 0x44);
    float bz = AT(float, body, 0x48);
    float len = bz * bz + (bx * bx + by * by);
    if (len > zero) {
        len = sqrtf(len);
    }
    float vec[4] = {out4[0] * len, out4[1] * len, out4[2] * len, out4[3]};
    fn_1_37C78(body, vec);

    void* obj60 = lbl_1_bss_60E68;
    void* phys = AT(void*, body, 0x94);
    void* p2 = AT(void*, phys, 0x290);
    void* p3 = AT(void*, p2, 0x0);
    float t = AT(float, p3, 0x1E0) + AT(float, obj60, 0x50);
    t = t + lbl_1_rodata_14280;
    float yv = t + AT(float, item, 0x18);

    // the 90 vector (0, yv, 0) is rotated by q; a negative dot with the body
    // axis flips its y first
    float dir[4] = {zero, yv, zero, zero};
    float dot = AT(float, body, 0x50) * out4[0] + AT(float, body, 0x54) * out4[1] +
                AT(float, body, 0x58) * out4[2];
    if (!(dot >= zero)) {
        dir[1] = yv * lbl_1_rodata_14284;
    }
    fn_1_17D24(q, dir);

    out1[0] = dir[0] + AT(float, item, 0x8);
    out1[1] = dir[1] + AT(float, item, 0xC);
    out1[2] = dir[2] + AT(float, item, 0x10);
    out1[3] = dir[3];

    out2[0] = q[0];
    out2[4] = q[4];
    out2[5] = q[5];
    out2[6] = q[6];
    out2[7] = 0.0f;  // retail copies an unset stack word here
    return 1;
}
