// Engine unit .text 0x800AD72C..0x800ADC58: vector math (cross products,
// component classification, lerp, 3x3/4x4 transforms with perspective
// divide), a cubic Bezier evaluation, a constant-table initializer, a strided
// copy through the global render object, one forwarding helper and the
// formatted string intern (11 functions, equivalent in docs/EQUIVALENT.md).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"
#include "ig/ig_vtable.h"

extern "C" {
extern igF32 lbl_801E7160;
extern igF32 lbl_801E7164;
extern igF32 lbl_801E7168;
extern igF32 lbl_80239AF0[];
extern void* lbl_80232FE4;
extern void* lbl_802333A8;

void fn_8003A334();
void fn_800A2AA4(void*, void*, igS32, igS32, igS32);
int sprintf(char* s, const char* format, ...);
void* fn_80046988(igS32 size);
void* fn_8004679C(void*);
igS32 fn_800468DC(void* table, char* s);
}

static void cross3(igF32* out, const igF32* a, const igF32* b) {
    out[0] = a[1] * b[2] - a[2] * b[1];
    out[1] = a[2] * b[0] - a[0] * b[2];
    out[2] = a[0] * b[1] - a[1] * b[0];
}

static void lerp3(igF32* out, const igF32* a, const igF32* b, igF32 t) {
    out[0] = a[0] + t * (b[0] - a[0]);
    out[1] = a[1] + t * (b[1] - a[1]);
    out[2] = a[2] + t * (b[2] - a[2]);
}

extern "C" void fn_800AD72C(igF32* out, igF32* a, igF32* b) {
    cross3(out, a, b);
}

extern "C" void fn_800AD76C(igF32* v, igF32* b) {
    igF32 y2;
    igF32 y0;
    igF32 x0;
    igF32 y1;
    igF32 x2;
    igF32 x1;
    x2 = v[2];
    y1 = b[1];
    x0 = v[0];
    y2 = b[2];
    igF32 p0 = x2 * y1;
    x1 = v[1];
    y0 = b[0];
    igF32 p1 = x0 * y2;
    v[0] = x1 * y2 - p0;
    igF32 p2 = x1 * y0;
    v[1] = x2 * y0 - p1;
    v[2] = x0 * y1 - p2;
}

// 3-bit octant index: bit 2/1 set when x/y are below the threshold, bit 0 when
// z is below it (nested tests, as retail).
extern "C" igS32 fn_800AD7AC(igF32* v) {
    igF32 t = lbl_801E7160;
    if (v[0] < t) {
        if (v[1] < t) {
            if (v[2] < t)
                return 7;
            return 6;
        }
        if (v[2] < t)
            return 5;
        return 4;
    }
    if (v[1] < t) {
        if (v[2] < t)
            return 3;
        return 2;
    }
    return v[2] < t;
}

static inline igF32 idF(igF32 v) { return v; }
static inline igF32 addT(igF32 a, igF32 t, igF32 d) { return a + t * d; }

extern "C" void fn_800AD840(igF32* out, igF32* a, igF32* b, igF32 t) {
    igF32 a1 = a[1];
    igF32 a2 = a[2];
    igF32 d0 = idF(b[0]) - a[0];
    igF32 d1 = idF(b[1]) - a1;
    igF32 d2 = idF(b[2]) - a2;
    igF32 x = addT(a[0], t, d0);
    igF32 y = addT(a1, t, d1);
    out[0] = x;
    out[1] = y;
    out[2] = addT(a2, t, d2);
}

// Row vector times a 3x3 matrix (columns at m[0..2], m[4..6], m[8..10]).
extern "C" void fn_800AD880(igF32* out, igF32* a, igF32* m) {
    igF32 x = a[0], y = a[1], z = a[2];
    out[0] = x * m[0] + y * m[4] + z * m[8];
    out[1] = x * m[1] + y * m[5] + z * m[9];
    out[2] = x * m[2] + y * m[6] + z * m[10];
}

// Row vector times a 4x4 matrix with translation, then the perspective
// divide by w (clamped to |eps|, the abs done by clearing the sign bit).
extern "C" void fn_800AD8E4(igF32* out, igF32* a, igF32* m) {
    igF32 x = a[0], y = a[1], z = a[2];
    igF32 o0 = x * m[0] + y * m[4] + z * m[8] + m[12];
    igF32 o1 = x * m[1] + y * m[5] + z * m[9] + m[13];
    igF32 o2 = x * m[2] + y * m[6] + z * m[10] + m[14];
    igF32 w = x * m[3] + y * m[7] + z * m[11] + m[15];
    out[0] = o0;
    out[1] = o1;
    out[2] = o2;
    if (w != lbl_801E7164) {
        igF32 aw = w < 0.0f ? -w : w;
        igF32 divisor = w;
        if (aw < lbl_801E7168)
            divisor = lbl_801E7168;
        igF32 s = lbl_801E7164 / divisor;
        out[0] *= s;
        out[1] *= s;
        out[2] *= s;
    }
}

// de Casteljau evaluation of the cubic Bezier a,b,c,d at t.
extern "C" void fn_800AD9F4(igF32* out, igF32* a, igF32* b, igF32* c,
                           igF32* d, igF32 t) {
    igF32 t1[3], t2[3], t3[3], t4[3], t5[3];
    lerp3(t1, a, b, t);
    lerp3(t2, b, c, t);
    lerp3(t3, c, d, t);
    lerp3(t4, t1, t2, t);
    lerp3(t5, t2, t3, t);
    lerp3(out, t4, t5, t);
}

extern "C" void fn_800ADAA8() {
    igF32 t = lbl_801E7160;
    igF32 e = lbl_801E7164;
    igF32* p = lbl_80239AF0;
    p[8] = t;  p[9] = t;  p[10] = t;
    p[11] = e; p[12] = e; p[13] = e;
    p[14] = e; p[15] = t; p[16] = t;
    p[17] = t; p[18] = e; p[19] = t;
    p[20] = t; p[21] = t; p[22] = e;
}

extern "C" void fn_800ADB14(void* self, void* dst, igU32 count) {
    igU32 stride = (*(igU16*)((char*)self + 0x14) >> 2) & 0x3FFF;
    if (lbl_80232FE4 == 0)
        fn_8003A334();
    void* g = lbl_80232FE4;
    ((igObjectVt2*)g)->v0x0C4(dst, (void*)(count * stride));
}

extern "C" void fn_800ADB88(void* a, void* b, void* c) {
    fn_800A2AA4(c, b, 3, 4, 1);
}

extern "C" void fn_800ADBB8(void** out, char* fmt, igF32* v) {
    char buf[0x400];
    sprintf(buf, fmt, v[0], v[1], v[2]);
    if (!lbl_802333A8) {
        void* p = fn_80046988(0x10);
        if (p)
            p = fn_8004679C(p);
        lbl_802333A8 = p;
    }
    *out = (void*)fn_800468DC(lbl_802333A8, buf);
}
