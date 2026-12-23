// REL unit .text 0x21B16C..0x21BB64: render-node registration (fn_1_21B16C),
// its registrar (fn_1_21B350) and the basis builder fn_1_21B3B8 that turns an
// up vector and a direction into a 4x4 frame.
#include "fake_tgmath.h"

typedef unsigned long u32;
typedef signed long s32;
typedef unsigned char u8;
typedef float f32;

#define FIELD_PTR(p, off) (*(char**)((char*)(p) + (off)))
#define FIELD_S32(p, off) (*(s32*)((char*)(p) + (off)))
#define FIELD_F32(p, off) (*(f32*)((char*)(p) + (off)))

extern "C" {
void fn_1_21A398(void);
void fn_1_21BB64(char* self, void* out, const void* world, const char* camera);
void fn_800590E4(void* p);
void fn_800A66FC(void* m);
void fn_800A8804(const void* in, void* out, u8 reset);
void fn_800A67F4(void* out, const void* a, const void* b);
void fn_800A68D8(void* dst, const void* m);
void fn_800AD72C(f32* out, const f32* a, const f32* b);
void fn_800F77D4(void* mgr, void* elem);
void fn_800F787C(void* mgr, void* elem);
s32 fn_801362B8(void* a, void* b);
void fn_8012E2EC(void* pool, void* callback);
void fn_80093924(void);
void fn_801361E0(void* p, void* value, void* fn, void* ref);
extern char lbl_802399F0;
extern void* lbl_80239590;
extern void* lbl_8023F720;
extern void* lbl_1_bss_5D958;
}

static void ref_release(char* o) {
    s32 rc = FIELD_S32(o, 4) - 1;
    FIELD_S32(o, 4) = rc;
    if (!(rc & 0x7FFFFF)) {
        fn_800590E4(o);
    }
}

// Unit-length scale of a 3-vector (length 0 is left unscaled by the sqrt test).
static void normalize3(f32* a) {
    f32 s = a[2] * a[2] + (a[0] * a[0] + a[1] * a[1]);
    f32 len = s;
    if (s > 0.0f) {
        len = sqrtf(s);
    }
    f32 inv = 1.0f / len;
    a[0] *= inv;
    a[1] *= inv;
    a[2] *= inv;
}

// Registers one render node: builds its world matrix from the node's matrix
// and the camera at self+0xA4, stores it in the node's +0xC slot and hands the
// node to the list at self+0x34. Returns 2 when the list reports 2, else 0.
extern "C" s32 fn_1_21B16C(char* self, char* param) {
    char* A = FIELD_PTR(self, 0x34);
    char* meta = (char*)lbl_80239590;
    char* cam = self + 0xA4;
    s32 I = FIELD_S32(meta, 8);
    s32 K = ((s32*)FIELD_PTR(A, 0x44))[I];
    char* E = ((char**)FIELD_PTR(FIELD_PTR(A, 0x10), 0x10))[K];
    s32 n = FIELD_S32(E, 8);
    char* node = (n != 0) ? ((char**)FIELD_PTR(E, 0x10))[n - 1] : 0;

    f32 m8[16];
    f32 world[16];
    f32 out88[16];
    fn_800A66FC(m8);
    if (node != 0) {
        fn_800A8804(node + 0xC, m8, 0);
        fn_800A67F4(world, node + 0xC, cam);
        fn_1_21BB64(param, out88, world, cam);
    } else {
        fn_1_21BB64(param, out88, &lbl_802399F0, cam);
    }

    // pick a node from the pool at self+0x48, growing it when full
    char* Q = FIELD_PTR(self, 0x48);
    if (FIELD_S32(Q, 0x14) >= FIELD_S32(Q, 0x8)) {
        fn_8012E2EC(Q, (void*)fn_80093924);
    }
    s32 idx = FIELD_S32(Q, 0x14);
    FIELD_S32(Q, 0x14) = idx + 1;
    char* elem = ((char**)FIELD_PTR(Q, 0x10))[idx];
    if (elem != 0) {
        FIELD_S32(elem, 4) += 1;
    }

    char* old = FIELD_PTR(param, 0x3C);
    if (old != 0) {
        ref_release(old);
    }
    *(char**)(param + 0x3C) = elem;

    fn_800A67F4(elem + 0xC, out88, self + 0x64);
    fn_800A68D8(elem + 0xC, m8);
    fn_800F77D4(FIELD_PTR(self, 0x34), elem);
    s32 state = fn_801362B8(self, param);
    fn_800F787C(FIELD_PTR(self, 0x34), elem);
    return (state == 2) ? 2 : 0;
}

// Same shape as fn_1_21B09C: registers fn_1_21B16C with the list at lbl_1_bss_5D958.
extern "C" void fn_1_21B350(void) {
    void* f = lbl_8023F720;
    void* d = lbl_1_bss_5D958;
    if (d == 0 || !(FIELD_S32(d, 0x24) & 4)) {
        fn_1_21A398();
    }
    fn_801361E0(f, lbl_1_bss_5D958, (void*)fn_1_21B16C, &lbl_1_bss_5D958);
}

// Writes a 4x4 frame whose rows are: side (row 0), the normalised `v` (row 1)
// and the third axis (row 2); translation zero, w = 1. `w` is only the
// direction hint; when it is (nearly) parallel to `v` the fallbacks below apply.
extern "C" void fn_1_21B3B8(f32* out, const f32* v, const f32* w) {
    const f32 eps = 0.000001f;
    f32 vn[3] = {v[0], v[1], v[2]};
    normalize3(vn);
    f32 wn[3] = {w[0], w[1], w[2]};
    normalize3(wn);

    f32 d = vn[2] * wn[2] + (vn[0] * wn[0] + vn[1] * wn[1]);
    if (d < 0.0f) {
        d = -d;
    }
    f32 t = d - 1.0f;
    if (t < 0.0f) {
        t = -t;
    }

    f32 row0[3];
    f32 row2[3];
    if (t >= eps) {
        // w is not parallel to v: side = v x w, third = side x v
        fn_800AD72C(row0, vn, wn);
        normalize3(row0);
        fn_800AD72C(row2, row0, v);
        normalize3(row2);
    } else {
        f32 xaxis[3] = {1.0f, 0.0f, 0.0f};
        f32 vx = vn[0];
        if (vx < 0.0f) {
            vx = -vx;
        }
        f32 t2 = vx - 1.0f;
        if (t2 < 0.0f) {
            t2 = -t2;
        }
        if (t2 >= eps) {
            // v is not along X: third = X x v, side = v x third
            fn_800AD72C(row2, xaxis, vn);
            normalize3(row2);
            fn_800AD72C(row0, vn, row2);
            normalize3(row0);
        } else {
            // v is along X: side = v x Z, third = side x v
            f32 zaxis[3] = {0.0f, 0.0f, 1.0f};
            fn_800AD72C(row0, vn, zaxis);
            normalize3(row0);
            fn_800AD72C(row2, row0, vn);
            normalize3(row2);
        }
    }

    out[0] = row0[0];
    out[1] = row0[1];
    out[2] = row0[2];
    out[3] = 0.0f;
    out[4] = vn[0];
    out[5] = vn[1];
    out[6] = vn[2];
    out[7] = 0.0f;
    out[8] = row2[0];
    out[9] = row2[1];
    out[10] = row2[2];
    out[11] = 0.0f;
    out[12] = 0.0f;
    out[13] = 0.0f;
    out[14] = 0.0f;
    out[15] = 1.0f;
}
