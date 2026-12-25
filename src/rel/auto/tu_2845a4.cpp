// REL unit .text 0x2845A4..0x285838: Havok box fitting and box overlap tests.
// Boxes: rotation at +0x20 (three axes of 3 floats), half extents at +0x10,
// center at +0x44. Names are placeholders.
//
// shortcut: retail writes unset registers into the w lanes of
// fn_1_2845A4's outputs and fn_1_28473C's half extents; we write 0.

typedef unsigned char u8;
typedef unsigned short u16;
typedef int s32;
typedef float f32;

#define ABSF(x) ((f32)__fabs(x))

extern "C" {
extern f32 lbl_1_bss_66CB4; // largest float, initial bound

int fn_1_2F0934(f32 (*m)[4], int maxIter);
void fn_1_2EDE8C(char* verts, void* tris, s32 ntri, f32* accum, f32* center,
                 u8 jitter);
void fn_1_2F2114(f32* m, const f32* q);
f32 fn_1_237474(void* reader);
}

// Principal axes of the 3x4 matrix m, made right handed.
extern "C" void fn_1_2845A4(void* self, f32 (*m)[4], f32* a, f32* b, f32* c) {
    if (!(u8)fn_1_2F0934(m, 0x14)) {
        a[0] = 1.0f;
        a[1] = 0.0f;
        a[2] = 0.0f;
        a[3] = 0.0f;
        b[0] = 0.0f;
        b[1] = 1.0f;
        b[2] = 0.0f;
        b[3] = 0.0f;
        c[0] = 0.0f;
        c[1] = 0.0f;
        c[2] = 1.0f;
        c[3] = 0.0f;
        return;
    }
    a[0] = m[0][0];
    a[1] = m[0][1];
    a[2] = m[0][2];
    a[3] = 0.0f;
    b[0] = m[1][0];
    b[1] = m[1][1];
    b[2] = m[1][2];
    b[3] = 0.0f;
    c[0] = m[2][0];
    c[1] = m[2][1];
    c[2] = m[2][2];
    c[3] = 0.0f;
    f32 y = a[2] * b[0] - a[0] * b[2];
    f32 x = a[1] * b[2] - a[2] * b[1];
    f32 z = a[0] * b[1] - a[1] * b[0];
    if (x * c[0] + y * c[1] + z * c[2] < 0.0f) {
        c[0] = -c[0];
        c[1] = -c[1];
        c[2] = -c[2];
        c[3] = 0.0f;
    }
}

struct Vec4 {
    f32 v[4];
};

// Fits a box with axes a, b, c around the triangles' vertices.
extern "C" void fn_1_28473C(f32* self, const Vec4* verts, const u16* tris,
                            s32 ntri, const Vec4* a, const Vec4* b,
                            const Vec4* c) {
    f32 big = lbl_1_bss_66CB4;
    f32 mn[3];
    f32 mx[3];
    Vec4 axis[3];
    for (int i = 0; i < 3; i++) {
        mn[i] = big;
        mx[i] = -big;
    }
    for (int i = 0; i < 3; i++) {
        self[8 + i] = a->v[i];
    }
    for (int i = 0; i < 3; i++) {
        self[11 + i] = b->v[i];
    }
    for (int i = 0; i < 3; i++) {
        self[14 + i] = c->v[i];
    }
    axis[0] = *a;
    axis[1] = *b;
    axis[2] = *c;
    for (s32 t = 0; t < ntri; t++) {
        for (int j = 0; j < 3; j++) {
            const Vec4* p = &verts[tris[j]];
            for (int k = 0; k < 3; k++) {
                f32 d = axis[k].v[0] * p->v[0] + axis[k].v[1] * p->v[1] +
                        axis[k].v[2] * p->v[2];
                if (d < mn[k]) {
                    mn[k] = d;
                }
                if (d > mx[k]) {
                    mx[k] = d;
                }
            }
        }
        tris += 3;
    }
    f32 sum0 = mx[0] + mn[0];
    f32 sum1 = mx[1] + mn[1];
    f32 sum2 = mx[2] + mn[2];
    f32 s0 = 0.5f * sum0;
    f32 s1 = 0.5f * sum1;
    f32 s2 = 0.5f * sum2;
    self[4] = 0.5f * (mx[0] - mn[0]);
    self[5] = 0.5f * (mx[1] - mn[1]);
    self[6] = 0.5f * (mx[2] - mn[2]);
    self[7] = 0.0f;
    self[17] = s0 * axis[0].v[0] + s1 * axis[1].v[0] + s2 * axis[2].v[0];
    self[18] = s0 * axis[0].v[1] + s1 * axis[1].v[1] + s2 * axis[2].v[1];
    self[19] = s0 * axis[0].v[2] + s1 * axis[1].v[2] + s2 * axis[2].v[2];
}

extern "C" void fn_1_284C00(void* made, void* verts, void* tris, void* ntri) {
    f32 m[3][4];
    Vec4 c;
    Vec4 b;
    Vec4 a;
    f32 center[4];
    fn_1_2EDE8C((char*)verts, tris, (s32)ntri, &m[0][0], center, 0);
    fn_1_2845A4(made, m, a.v, b.v, c.v);
    fn_1_28473C((f32*)made, (const Vec4*)verts, (const u16*)tris, (s32)ntri,
                &a, &b, &c);
}

// Separating axis test of box A (half extents ea) against box B (half extents
// eb). xf is B in A's frame: 3x3 then translation at xf[9..11].
// Nonzero when some axis separates them by more than tol.
extern "C" u8 fn_1_284CA0(void* shape, const f32* xf, const f32* ea,
                          const f32* eb, f32 tol) {
    f32 temp_f21 = xf[0x0];
    f32 temp_f23 = xf[0x3];
    f32 temp_f18 = ea[0x0] + tol;
    f32 temp_f24 = xf[0x6];
    f32 temp_f25 = xf[0x1];
    f32 temp_f29 = xf[0x7];
    f32 temp_f31 = xf[0x2];
    f32 temp_f10 = xf[0x8];
    f32 temp_f4 = 1e-6f + ABSF(temp_f21);
    f32 temp_f27 = xf[0x4];
    f32 temp_f12 = xf[0x5];
    f32 temp_f8 = xf[0x9];
    f32 temp_f2 = eb[0x1] + tol;
    f32 temp_f0 = eb[0x0] + tol;
    f32 temp_f5 = 1e-6f + ABSF(temp_f23);
    f32 temp_f3 = eb[0x2] + tol;
    f32 temp_f6 = 1e-6f + ABSF(temp_f24);
    f32 temp_f19 = ea[0x1] + tol;
    f32 temp_f20 = ea[0x2] + tol;
    f32 temp_f26 = 1e-6f + ABSF(temp_f25);
    f32 temp_f28 = 1e-6f + ABSF(temp_f27);
    f32 temp_f30 = 1e-6f + ABSF(temp_f29);
    f32 temp_f13 = 1e-6f + ABSF(temp_f31);
    f32 temp_f11 = 1e-6f + ABSF(temp_f12);
    f32 temp_f9 = 1e-6f + ABSF(temp_f10);
    if (ABSF(temp_f8) > ((temp_f6 * temp_f3) + ((temp_f5 * temp_f2) + ((temp_f4 * temp_f0) + temp_f18)))) {
        return 1;
    }
    f32 temp_f1 = xf[0xA];
    f32 temp_f7 = xf[0xB];
    if (ABSF((temp_f7 * temp_f31) + ((temp_f8 * temp_f21) + (temp_f1 * temp_f25))) > ((temp_f13 * temp_f20) + ((temp_f26 * temp_f19) + ((temp_f4 * temp_f18) + temp_f0)))) {
        return 1;
    }
    if (ABSF(temp_f1) > ((temp_f30 * temp_f3) + ((temp_f28 * temp_f2) + ((temp_f26 * temp_f0) + temp_f19)))) {
        return 1;
    }
    if (ABSF(temp_f7) > ((temp_f9 * temp_f3) + ((temp_f11 * temp_f2) + ((temp_f13 * temp_f0) + temp_f20)))) {
        return 1;
    }
    if (ABSF((temp_f7 * temp_f12) + ((temp_f8 * temp_f23) + (temp_f1 * temp_f27))) > ((temp_f11 * temp_f20) + ((temp_f28 * temp_f19) + ((temp_f5 * temp_f18) + temp_f2)))) {
        return 1;
    }
    if (ABSF((temp_f7 * temp_f10) + ((temp_f8 * temp_f24) + (temp_f1 * temp_f29))) > ((temp_f9 * temp_f20) + ((temp_f30 * temp_f19) + ((temp_f6 * temp_f18) + temp_f3)))) {
        return 1;
    }
    if (ABSF((temp_f7 * temp_f25) - (temp_f1 * temp_f31)) > ((temp_f5 * temp_f3) + ((temp_f6 * temp_f2) + ((temp_f13 * temp_f19) + (temp_f26 * temp_f20))))) {
        return 1;
    }
    if (ABSF((temp_f7 * temp_f27) - (temp_f1 * temp_f12)) > ((temp_f4 * temp_f3) + ((temp_f6 * temp_f0) + ((temp_f11 * temp_f19) + (temp_f28 * temp_f20))))) {
        return 1;
    }
    if (ABSF((temp_f7 * temp_f29) - (temp_f1 * temp_f10)) > ((temp_f4 * temp_f2) + ((temp_f5 * temp_f0) + ((temp_f9 * temp_f19) + (temp_f30 * temp_f20))))) {
        return 1;
    }
    if (ABSF((temp_f8 * temp_f31) - (temp_f7 * temp_f21)) > ((temp_f28 * temp_f3) + ((temp_f30 * temp_f2) + ((temp_f13 * temp_f18) + (temp_f4 * temp_f20))))) {
        return 1;
    }
    if (ABSF((temp_f8 * temp_f12) - (temp_f7 * temp_f23)) > ((temp_f26 * temp_f3) + ((temp_f30 * temp_f0) + ((temp_f11 * temp_f18) + (temp_f5 * temp_f20))))) {
        return 1;
    }
    if (ABSF((temp_f8 * temp_f10) - (temp_f7 * temp_f24)) > ((temp_f26 * temp_f2) + ((temp_f28 * temp_f0) + ((temp_f9 * temp_f18) + (temp_f6 * temp_f20))))) {
        return 1;
    }
    if (ABSF((temp_f1 * temp_f21) - (temp_f8 * temp_f25)) > ((temp_f11 * temp_f3) + ((temp_f9 * temp_f2) + ((temp_f26 * temp_f18) + (temp_f4 * temp_f19))))) {
        return 1;
    }
    return ABSF((temp_f1 * temp_f23) - (temp_f8 * temp_f27)) > ((temp_f13 * temp_f3) + ((temp_f9 * temp_f0) + ((temp_f28 * temp_f18) + (temp_f5 * temp_f19))));
}

// Same test from two transforms (3x3 then translation); writes B relative to A
// into out as it goes, only as far as the axes it reaches.
extern "C" u8 fn_1_285138(void* shape, const f32* xa, const f32* xb, f32* out,
                          const f32* ea, const f32* eb, f32 tol) {
    f32 temp_f6 = xa[0x3];
    f32 temp_f2 = xb[0xA];
    f32 temp_f28 = xb[0x1];
    f32 temp_f7 = xa[0x0];
    f32 temp_f25 = xb[0x9];
    f32 temp_f8 = xa[0x6];
    f32 temp_f24 = xb[0xB];
    f32 temp_f31 = xb[0x4];
    f32 temp_f27 = xb[0x0];
    f32 temp_f30 = xb[0x3];
    f32 temp_f11 = xb[0x7];
    f32 temp_f26 = xb[0x2];
    f32 temp_f12 = xb[0x6];
    f32 temp_f29 = xb[0x5];
    out[0x9] = (xa[0x9] + ((temp_f8 * temp_f24) + ((temp_f7 * temp_f25) + (temp_f6 * temp_f2))));
    f32 temp_f13 = xb[0x8];
    out[0x0] = ((temp_f8 * temp_f26) + ((temp_f7 * temp_f27) + (temp_f6 * temp_f28)));
    f32 temp_f18 = eb[0x2] + tol;
    out[0x3] = ((temp_f8 * temp_f29) + ((temp_f7 * temp_f30) + (temp_f6 * temp_f31)));
    f32 temp_f23 = ea[0x0] + tol;
    out[0x6] = ((temp_f8 * temp_f13) + ((temp_f7 * temp_f12) + (temp_f6 * temp_f11)));
    f32 temp_f19 = eb[0x1] + tol;
    f32 temp_f20 = eb[0x0] + tol;
    f32 temp_f17 = 1e-6f + ABSF(out[0x0]);
    f32 temp_f16 = 1e-6f + ABSF(out[0x3]);
    f32 temp_f22 = ea[0x1] + tol;
    f32 temp_f15 = 1e-6f + ABSF(out[0x6]);
    f32 temp_f21 = ea[0x2] + tol;
    if (ABSF(out[0x9]) > ((temp_f15 * temp_f18) + ((temp_f16 * temp_f19) + ((temp_f17 * temp_f20) + temp_f23)))) {
        return 1;
    }
    f32 temp_f6_2 = xa[0x4];
    f32 temp_f1 = xa[0x5];
    f32 temp_f7_2 = xa[0x1];
    f32 temp_f8_2 = xa[0x7];
    f32 temp_f2_2 = xa[0x2];
    f32 temp_f3 = xa[0x8];
    out[0xA] = (xa[0xA] + ((temp_f8_2 * temp_f24) + ((temp_f7_2 * temp_f25) + (temp_f6_2 * temp_f2))));
    out[0x1] = ((temp_f8_2 * temp_f26) + ((temp_f7_2 * temp_f27) + (temp_f6_2 * temp_f28)));
    out[0xB] = (xa[0xB] + ((temp_f3 * temp_f24) + ((temp_f2_2 * temp_f25) + (temp_f1 * temp_f2))));
    out[0x2] = ((temp_f3 * temp_f26) + ((temp_f2_2 * temp_f27) + (temp_f1 * temp_f28)));
    f32 temp_f5 = out[0x1];
    f32 temp_f25_2 = out[0x2];
    f32 temp_f4 = 1e-6f + ABSF(temp_f5);
    f32 temp_f5_2 = 1e-6f + ABSF(temp_f25_2);
    if (ABSF((out[0xB] * temp_f25_2) + ((out[0x9] * out[0x0]) + (out[0xA] * temp_f5))) > ((temp_f5_2 * temp_f21) + ((temp_f4 * temp_f22) + ((temp_f17 * temp_f23) + temp_f20)))) {
        return 1;
    }
    out[0x4] = ((temp_f8_2 * temp_f29) + ((temp_f7_2 * temp_f30) + (temp_f6_2 * temp_f31)));
    out[0x7] = ((temp_f8_2 * temp_f13) + ((temp_f7_2 * temp_f12) + (temp_f6_2 * temp_f11)));
    f32 temp_f0 = 1e-6f + ABSF(out[0x4]);
    f32 temp_f6_3 = 1e-6f + ABSF(out[0x7]);
    if (ABSF(out[0xA]) > ((temp_f6_3 * temp_f18) + ((temp_f0 * temp_f19) + ((temp_f4 * temp_f20) + temp_f22)))) {
        return 1;
    }
    out[0x5] = ((temp_f3 * temp_f29) + ((temp_f2_2 * temp_f30) + (temp_f1 * temp_f31)));
    out[0x8] = ((temp_f3 * temp_f13) + ((temp_f2_2 * temp_f12) + (temp_f1 * temp_f11)));
    f32 temp_f25_3 = out[0x5];
    f32 temp_f24_2 = out[0x8];
    f32 temp_f13_2 = out[0xB];
    f32 temp_f14 = 1e-6f + ABSF(temp_f25_3);
    f32 temp_f26_2 = 1e-6f + ABSF(temp_f24_2);
    if (ABSF(temp_f13_2) > ((temp_f26_2 * temp_f18) + ((temp_f14 * temp_f19) + ((temp_f5_2 * temp_f20) + temp_f21)))) {
        return 1;
    }
    f32 temp_f10 = out[0xA];
    f32 temp_f9 = out[0x4];
    f32 temp_f12_2 = out[0x9];
    f32 temp_f11_2 = out[0x3];
    if (ABSF((temp_f13_2 * temp_f25_3) + ((temp_f12_2 * temp_f11_2) + (temp_f10 * temp_f9))) > ((temp_f14 * temp_f21) + ((temp_f0 * temp_f22) + ((temp_f16 * temp_f23) + temp_f19)))) {
        return 1;
    }
    f32 temp_f7_3 = out[0x7];
    f32 temp_f8_3 = out[0x6];
    if (ABSF((temp_f13_2 * temp_f24_2) + ((temp_f12_2 * temp_f8_3) + (temp_f10 * temp_f7_3))) > ((temp_f26_2 * temp_f21) + ((temp_f6_3 * temp_f22) + ((temp_f15 * temp_f23) + temp_f18)))) {
        return 1;
    }
    f32 temp_f2_3 = out[0x2];
    f32 temp_f3_2 = out[0x1];
    if (ABSF((temp_f13_2 * temp_f3_2) - (temp_f10 * temp_f2_3)) > ((temp_f16 * temp_f18) + ((temp_f15 * temp_f19) + ((temp_f5_2 * temp_f22) + (temp_f4 * temp_f21))))) {
        return 1;
    }
    if (ABSF((temp_f13_2 * temp_f9) - (temp_f10 * temp_f25_3)) > ((temp_f17 * temp_f18) + ((temp_f15 * temp_f20) + ((temp_f14 * temp_f22) + (temp_f0 * temp_f21))))) {
        return 1;
    }
    if (ABSF((temp_f13_2 * temp_f7_3) - (temp_f10 * temp_f24_2)) > ((temp_f17 * temp_f19) + ((temp_f16 * temp_f20) + ((temp_f26_2 * temp_f22) + (temp_f6_3 * temp_f21))))) {
        return 1;
    }
    f32 temp_f1_2 = out[0x0];
    if (ABSF((temp_f12_2 * temp_f2_3) - (temp_f13_2 * temp_f1_2)) > ((temp_f0 * temp_f18) + ((temp_f6_3 * temp_f19) + ((temp_f5_2 * temp_f23) + (temp_f17 * temp_f21))))) {
        return 1;
    }
    if (ABSF((temp_f12_2 * temp_f25_3) - (temp_f13_2 * temp_f11_2)) > ((temp_f4 * temp_f18) + ((temp_f6_3 * temp_f20) + ((temp_f14 * temp_f23) + (temp_f16 * temp_f21))))) {
        return 1;
    }
    if (ABSF((temp_f12_2 * temp_f24_2) - (temp_f13_2 * temp_f8_3)) > ((temp_f4 * temp_f19) + ((temp_f0 * temp_f20) + ((temp_f26_2 * temp_f23) + (temp_f15 * temp_f21))))) {
        return 1;
    }
    if (ABSF((temp_f10 * temp_f1_2) - (temp_f12_2 * temp_f3_2)) > ((temp_f14 * temp_f18) + ((temp_f26_2 * temp_f19) + ((temp_f4 * temp_f23) + (temp_f17 * temp_f22))))) {
        return 1;
    }
    return ABSF((temp_f10 * temp_f11_2) - (temp_f12_2 * temp_f9)) > ((temp_f5_2 * temp_f18) + ((temp_f26_2 * temp_f20) + ((temp_f0 * temp_f23) + (temp_f16 * temp_f22))));
}

// Reads a box from the stream: half extents, rotation quaternion, center.
extern "C" void fn_1_285740(f32* self, void* reader) {
    f32 q[8];
    self[4] = fn_1_237474(reader);
    self[5] = fn_1_237474(reader);
    self[6] = fn_1_237474(reader);
    f32 w = fn_1_237474(reader);
    f32 x = fn_1_237474(reader);
    f32 y = fn_1_237474(reader);
    f32 z = fn_1_237474(reader);
    f32 cx = fn_1_237474(reader);
    f32 cy = fn_1_237474(reader);
    f32 cz = fn_1_237474(reader);
    q[0] = w;
    q[4] = x;
    q[5] = y;
    q[6] = z;
    fn_1_2F2114(self + 8, q);
    self[17] = cx;
    self[18] = cy;
    self[19] = cz;
}
