// main_rel unit .text 0x2B2008-0x2B3398: six cold Havok-physics functions.
// Equivalent C, not matching: offsets, callee arguments, vtable slot and branch
// structure follow the retail disassembly; struct and function names are
// placeholders. Constants come from the m2c rodata resolution: 0.0 (C328),
// 254.0f, 65536.0f, 1.0 (C334, C338), +-0.1f (C368, C36C), and the 2/3-axis
// factors sqrt(2)/0.5 and sqrt(3)/(1/3). The 2^52 magic is only used for
// int->double conversion in the asm, so plain casts are used here.

typedef unsigned char u8;
typedef signed char s8;
typedef int s32;
typedef unsigned int u32;

#define P(p, o) (*(void **)((u8 *)(p) + (o)))
#define W(p, o) (*(s32 *)((u8 *)(p) + (o)))
#define B(p, o) (*(u8 *)((u8 *)(p) + (o)))
#define F(p, o) (*(float *)((u8 *)(p) + (o)))

extern "C" {
double floor(double);
void *fn_1_2B2008(void *out, void *in, void *p);
void fn_1_2B22E0(void *unused, void *in, void *out, float f1, float f2, float f3);
void fn_1_2B19C8(void *w, s32 v);
void fn_1_2B12FC(void *w, s32 v);
void fn_1_2B1928(void *w, s32 tag, s32 v);
void fn_1_2B1814(void *w, s32 tag, s32 v);
void fn_1_2B1684(void *w, s32 tag, s32 v);
void fn_1_2B1484(void *w, s32 tag, s32 v);
void fn_1_2B108C(void *w, s32 tag, s32 v);
void fn_1_2B1CB4(void *dst, void *st, void *child, void *ctx30);
void fn_1_2B2384(void *self, void *in, void *ref, s32 *hi, s32 *lo);
s32 fn_1_2B2688(void *self, void *b);
void fn_1_2B277C(void *self, s32 a1, s32 a2, s32 arg3, s32 arg4, s32 arg5);
s32 fn_1_2B2A5C(void *ctx, void *node, void *ref, void *st);
}

// PowerPC sraw / slw: the shift amount is taken mod 64, >= 32 saturates.
static s32 sraw(s32 v, s32 sh) {
    u32 k = (u32)sh & 63;
    if (k >= 32) return v < 0 ? -1 : 0;
    return v >> k;
}

static s32 slw(s32 v, s32 sh) {
    u32 k = (u32)sh & 63;
    if (k >= 32) return 0;
    return (s32)((u32)v << k);
}

// Number of significant bits (the srwi loop in the asm).
static s32 bitlen(u32 v) {
    s32 n = 0;
    while (v != 0) {
        v >>= 1;
        n++;
    }
    return n;
}

// Copies a 0x48-byte state: word 0, byte 4, words 8..0x44.
static void copy_state(void *d, void *s) {
    s32 o;
    W(d, 0) = W(s, 0);
    B(d, 4) = B(s, 4);
    for (o = 8; o <= 0x44; o += 4) W(d, o) = W(s, o);
}

// Virtual slot at offset 8 of the object's vtable, one argument.
static void vcall2(void *obj, void *arg) {
    void **vt = *(void ***)obj;
    ((void (*)(void *, void *))vt[2])(obj, arg);
}

// Releases the two children of a node that is not flagged (node+0xEC, +0xF0).
static void release_child(void *ctx, void *ch) {
    vcall2(P(ctx, 8), P(ch, 0xec));
    vcall2(P(ctx, 8), P(ch, 0xf0));
    P(ch, 0xec) = 0;
    P(ch, 0xf0) = 0;
}

// Writes a variable-length value with tags 5..8 (thresholds 0xFF, 0xFFFF, 0xFFFFFF).
static void emit_len58(void *w, s32 v) {
    if (v < 0xff) fn_1_2B1814(w, 5, v);
    else if (v < 0xffff) fn_1_2B1684(w, 6, v);
    else if (v < 0xffffff) fn_1_2B1484(w, 7, v);
    else fn_1_2B108C(w, 8, v);
}

// Per-axis records: type 1 writes (hi+1, lo, i+0x26), type 2 writes (hi+1, lo, i+0x29).
static void emit_axes(void *C, void *node, void *st) {
    s32 i;
    for (i = 0; i < 3; i++) {
        s32 t = (s8)B(node, 0x38 + 3 + i);
        if (t == 1) {
            s32 base = W(st, 0x28 + 4 * i);
            s32 sh = W(st, 0x24);
            s32 x = sraw(W(st, 0xc + 8 * i) - base, sh);
            s32 y = sraw(W(st, 0x10 + 8 * i) - base, sh) + 1;
            fn_1_2B19C8(C, y);
            fn_1_2B19C8(C, x);
            fn_1_2B19C8(C, i + 0x26);
        } else if (t == 2) {
            s32 hi = W(st, 0x10 + 8 * i);
            s32 lo = W(st, 0xc + 8 * i);
            fn_1_2B12FC(C, hi + 1);
            fn_1_2B12FC(C, lo);
            fn_1_2B19C8(C, i + 0x29);
        }
    }
}

// Sets the flag at +0x39 along the +0 chain, stopping at the first flagged node.
static void mark_chain(void *node) {
    void *p = node;
    while (p != 0) {
        if (B(p, 0x39) != 0) break;
        B(p, 0x39) = 1;
        p = P(p, 0);
    }
}

// Builds the bounds header of out from in and the scale record p.
void *fn_1_2B2008(void *out, void *in, void *p) {
    s32 i;
    float scale = F(p, 0xc);

    for (i = 0; i < 3; i++) {
        float a = (F(in, 0xc + 8 * i) - F(p, 4 * i)) * scale;
        float b = (F(in, 0x10 + 8 * i) - F(p, 4 * i)) * scale;
        W(out, 0xc + 8 * i) = (s32)(float)floor((double)a);
        W(out, 0x10 + 8 * i) = (s32)(float)floor((double)b) + 1;
    }

    W(out, 0x24) = 0x10;
    W(out, 0x30) = 0;
    W(out, 0x2c) = 0;
    W(out, 0x28) = 0;
    W(out, 0) = -1;
    W(out, 0x34) = 0;
    B(out, 4) = 0;
    W(out, 0x38) = W(in, 0x28) - W(in, 0x24);
    W(out, 0x3c) = W(in, 0x2c);

    // out[0x40+4k] = in[0x30+4k] for k < n, and out[0x40+4n] = the last delta.
    {
        s32 n = W(in, 0x2c);
        if (n > 0) {
            for (i = 0; i < n; i++) W(out, 0x40 + 4 * i) = W(in, 0x30 + 4 * i);
            W(out, 0x40 + 4 * n) = W(in, 0x30 + 4 * n) - W(in, 0x30 + 4 * (n - 1));
        }
    }

    {
        s32 m = W(out, 0x10) - W(out, 0xc);
        s32 d1 = W(out, 0x18) - W(out, 0x14);
        s32 d2 = W(out, 0x20) - W(out, 0x1c);
        if (m < d1) m = d1;
        if (m < d2) m = d2;
        {
            s32 bl = bitlen((u32)m);
            s32 r5 = m + slw(1, bl - 4);
            s32 r3 = bitlen((u32)r5);
            W(out, 8) = r3 > 0x18 ? 0x18 : r3;
        }
    }
    return out;
}

// Scale record from the node's bounds: 65536 * 254 / max extent.
// f1 and f2 are placeholders so that f3 is the third float argument, as in retail.
void fn_1_2B22E0(void *unused, void *in, void *out, float f1, float f2, float f3) {
    float m = 0.0f;
    float d;
    (void)unused;
    (void)f1;
    (void)f2;

    F(out, 0) = F(in, 0xc);
    F(out, 4) = F(in, 0x14);
    F(out, 8) = F(in, 0x1c);
    F(out, 0xc) = f3;

    d = F(in, 0x10) - F(in, 0xc);
    if (!(m > d)) m = d;
    d = F(in, 0x18) - F(in, 0x14);
    if (!(m > d)) m = d;
    d = F(in, 0x20) - F(in, 0x1c);
    if (!(m > d)) m = d;

    F(out, 0xc) = 0.0f;
    F(out, 0xc) = (float)(65536.0f * (254.0f / m));
}

// Quantises a box against the node's bounds into the (lo, hi) pair.
void fn_1_2B2384(void *self, void *in, void *ref, s32 *hi, s32 *lo) {
    void *bp = P(in, 0xb8);
    s32 nz = 0, nneg = 0, axis = 0;
    s32 k;

    for (k = 0; k < 3; k++) {
        float v = F(bp, 4 * k);
        if (v != 0.0f) {
            axis = k;
            nz++;
            if (v < 0.0f) nneg++;
        }
    }

    if (nz == 1) {
        s32 off = axis * 4;
        float sc = F(self, 0x3c);
        float base = F(self, 0x30 + off);
        double fb = F(in, 0xbc);
        double fc = F(in, 0xc0);
        s32 a = (s32)floor((fb - (double)base) * (double)sc);
        s32 b = (s32)floor((fc - (double)base) * (double)sc);
        s32 rb = W(ref, 0x28 + off);
        s32 sh = W(ref, 0x24);
        *lo = sraw(a - rb, sh);
        *hi = sraw(b - rb, sh) + 1;
        return;
    }

    {
        float sc = F(self, 0x3c);
        float inv = 1.0f / sc;
        s32 sh = W(ref, 0x24);
        float shv = (float)slw(1, sh);
        float t2 = F(self, 0x34) + (float)((double)W(ref, 0x2c) * (double)inv);
        float t4 = F(self, 0x30) + (float)((double)W(ref, 0x28) * (double)inv);
        float t9 = F(self, 0x38) + (float)((double)W(ref, 0x30) * (double)inv);
        float b0 = F(bp, 0), b1 = F(bp, 4), b2 = F(bp, 8);
        float p = b1 * t2;
        double f6 = 1.0, f7 = 1.0;
        double lo_d, hi_d;

        p = b0 * t4 + p;
        p = b2 * t9 + p;

        lo_d = ((double)F(in, 0xbc) - (double)p) * (double)sc / (double)shv;
        hi_d = ((double)F(in, 0xc0) - (double)p) * (double)sc / (double)shv;

        if (nz == 2) {
            f6 = 1.4142135381698608;
            f7 = 0.5;
        } else if (nz == 3) {
            f6 = 1.7320507764816284;
            f7 = 0.3333333432674408;
        }

        lo_d *= f6;
        hi_d *= f6;
        if (nneg != 0) {
            double add = (double)(nneg * 255);
            lo_d += add;
            hi_d += add;
        }
        lo_d *= f7;
        hi_d *= f7;
        *lo = (s32)floor(lo_d);
        *hi = (s32)floor(hi_d) + 1;
    }
}

// Classifies a vector into one of 13 octant-like classes (thresholds +-0.1).
s32 fn_1_2B2688(void *self, void *b) {
    float x, y, z;
    (void)self;
    x = F(b, 0);
    y = F(b, 4);
    z = F(b, 8);

    if (x > 0.1f) {
        if (z > 0.1f) {
            if (y > 0.1f) return 9;
            return (y >= -0.1f) ? 5 : 0xb;
        }
        if (z >= -0.1f) {
            if (y > 0.1f) return 7;
            return (y >= -0.1f) ? 0 : 8;
        }
        if (y > 0.1f) return 0xa;
        return (y >= -0.1f) ? 6 : 0xc;
    }
    if (y > 0.1f) {
        if (z > 0.1f) return 3;
        return (z >= -0.1f) ? 1 : 4;
    }
    return 2;
}

// Emits one sub-record: either a compact 7-byte form, or the length-prefixed
// forms, followed by the delta and the two bounds (see the asm for the branches).
void fn_1_2B277C(void *self, s32 a1u, s32 a2u, s32 arg3, s32 arg4, s32 arg5) {
    void *w = P(self, 0xc);
    s32 a1 = a1u & 0xff;
    s32 a2 = a2u & 0xff;
    s32 cur = W(w, 4);
    s32 d24 = cur - arg5;
    s32 r30 = arg5;

    if (arg3 < 3) {
        s32 d31 = cur - arg4;
        if ((d31 > 0 || d24 > 0xf8) && d31 < 0x10000 && d24 < 0x10000) {
            fn_1_2B19C8(w, d24 & 0xff);
            fn_1_2B19C8(w, (d24 >> 8) & 0xff);
            fn_1_2B19C8(w, d31 & 0xff);
            fn_1_2B19C8(w, (d31 >> 8) & 0xff);
            fn_1_2B19C8(w, a1);
            fn_1_2B19C8(w, a2);
            fn_1_2B19C8(w, arg3 + 0x23);
            return;
        }
        if (a2 - a1 == 1) {
            if (d24 > 0xfb) {
                if (d24 > 0) emit_len58(w, d24);
                r30 = W(w, 4);
            }
            {
                s32 t = W(w, 4) - arg4;
                if (t > 0) emit_len58(w, t);
            }
            fn_1_2B19C8(w, W(w, 4) - r30);
            fn_1_2B19C8(w, a1);
            fn_1_2B19C8(w, arg3 + 0x20);
            return;
        }
    }

    if (d24 > 0xfb) {
        if (d24 > 0) emit_len58(w, d24);
        r30 = W(w, 4);
    }
    {
        s32 t = W(w, 4) - arg4;
        if (t > 0) emit_len58(w, t);
    }
    fn_1_2B19C8(w, W(w, 4) - r30);
    fn_1_2B19C8(w, a1);
    fn_1_2B19C8(w, a2);
    fn_1_2B19C8(w, arg3 + 0x10);
}

// Recursive state walk over the node tree; returns the number of bytes emitted
// (or -1 / 3 on refusal). Matches the retail control flow, not its registers.
s32 fn_1_2B2A5C(void *ctx, void *node, void *ref, void *st) {
    u8 cpA[0x48], cpB[0x48], cpC[0x48];
    s32 hi = 0, lo = 0;
    s32 sp10 = 0, sp14 = 0, sp18 = 0, sp1C = 0, sp20 = 0;
    s32 r21 = -1, r22 = -1, r23 = -1, r30 = -1, r31 = -1;
    s32 r24 = 0, r25 = 0;
    void *C;

    if (B(node, 0x38) != 0) return 3;

    // Fast path: st0 a multiple of the step, under the limit, st4 clear.
    if (W(st, 0) <= W(ctx, 0x10) && B(st, 4) == 0 && W(st, 0) % W(ctx, 0x60) == 0) {
        s32 ret = -1;
        r21 = W(ctx, 0x10);
        B(st, 4) = 1;
        while (B(node, 0x38) == 0) {
            r25 = W(P(ctx, 0xc), 4);
            copy_state(cpA, st);
            ret = fn_1_2B2A5C(ctx, node, ref, cpA);
            if (W(ctx, 0x20) > W(ctx, 0x1c)) break;
            if (W(P(ctx, 0xc), 4) != r25) continue;
            if (W(ctx, 0x10) < 0) break;
            W(ctx, 0x10) = W(ctx, 0x10) - W(ctx, 0x60);
        }
        W(ctx, 0x10) = r21;
        B(st, 4) = 0;
        return ret;
    }

    if (B(node, 4) != 0) {
        s32 i;
        u32 v;
        s32 t;
        mark_chain(node);
        t = (W(node, 8) < 0x16) ? 1 : (W(st, 0) > W(ctx, 0x10));
        if (!t) return -1;

        W(ctx, 0x20) = W(ctx, 0x20) + 1;
        C = P(ctx, 0xc);
        r25 = W(C, 4);
        v = (u32)(W(P(node, 0xb8), 0) - W(st, 0x34));
        if (v < 0x20) fn_1_2B1928(C, 0x30, (s32)v);
        else if (v < 0x100) fn_1_2B1814(C, 0x50, (s32)v);
        else if (v < 0x10000) fn_1_2B1684(C, 0x51, (s32)v);
        else if (v < 0x1000000) fn_1_2B1484(C, 0x52, (s32)v);
        else fn_1_2B108C(C, 0x53, (s32)v);

        for (i = 0; i < W(node, 0x2c); i++) {
            if (W(node, 0x30 + 4 * i) != 0 && W(ref, 0x44 + 4 * i) != 0)
                fn_1_2B1814(C, 0x60 + i, W(node, 0x30 + 4 * i));
        }

        emit_axes(C, node, st);

        W(node, 0x58) = W(C, 4);
        B(node, 0x38) = 1;
        return W(C, 4) - r25;
    }

    // Unflagged node.
    sp10 = 0;
    if (B(node, 0x3a) == 1) {
        s32 t = W(ref, 0x24) - W(st, 0x8) + 8;
        if (t > 0) {
            s32 n = t >= 4 ? 4 : t;
            s32 sh = W(ref, 0x24);
            for (;;) {
                s32 base, b2, b3;
                W(st, 0x24) = sh - n;
                base = W(ref, 0x28);
                sp18 = sraw(W(st, 0xc) - base, sh);
                W(st, 0x28) = base + slw(sp18, sh);
                if (sraw(W(st, 0x10) - W(st, 0x28), W(st, 0x24)) >= 0xff) {
                    n--;
                    continue;
                }
                b2 = W(ref, 0x2c);
                sp1C = sraw(W(st, 0x14) - b2, sh);
                W(st, 0x2c) = b2 + slw(sp1C, sh);
                if (sraw(W(st, 0x18) - W(st, 0x2c), W(st, 0x24)) >= 0xff) {
                    n--;
                    continue;
                }
                b3 = W(ref, 0x30);
                sp20 = sraw(W(st, 0x1c) - b3, sh);
                W(st, 0x30) = b3 + slw(sp20, sh);
                if (sraw(W(st, 0x20) - W(st, 0x30), W(st, 0x24)) >= 0xff) {
                    n--;
                    continue;
                }
                sp14 = n;
                sp10 = 1;
                break;
            }
        } else {
            W(st, 0x24) = W(ref, 0x24);
            W(st, 0x28) = W(ref, 0x28);
            W(st, 0x2c) = W(ref, 0x2c);
            W(st, 0x30) = W(ref, 0x30);
        }
    }

    W(st, 0x34) = W(ref, 0x34);
    {
        s32 v0 = W(node, 0x24) - W(ref, 0x34) + W(st, 0x38);
        u32 u38 = (u32)W(st, 0x38);
        u32 r38 = (u32)W(ref, 0x38);
        if (v0 >= 0x20 && (u38 > 2 || v0 >= 0x100) &&
            ((u38 < 0x20 && r38 >= 0x20) || (u38 < 0x100 && r38 >= 0x100) ||
             (u38 < 0x10000 && r38 >= 0x10000)))
            W(st, 0x34) = W(node, 0x24);
    }

    r21 = fn_1_2B2688(ctx, P(node, 0xb8));
    fn_1_2B2384(ctx, node, st, &hi, &lo);

    {
        void *ch = P(node, 0xf0);
        if (ch != 0) {
            fn_1_2B1CB4(cpB, st, ch, (u8 *)ctx + 0x30);
            r31 = fn_1_2B2A5C(ctx, ch, st, cpB);
            if (r31 >= 0) {
                r22 = W(ch, 0x58);
                if (B(ch, 4) == 0) release_child(ctx, ch);
            }
        }
    }
    {
        void *ch = P(node, 0xec);
        if (ch != 0) {
            fn_1_2B1CB4(cpC, st, ch, (u8 *)ctx + 0x30);
            r30 = fn_1_2B2A5C(ctx, ch, st, cpC);
            if (r30 >= 0) {
                r23 = W(ch, 0x58);
                if (B(ch, 4) == 0) release_child(ctx, ch);
            }
        }
    }

    if (r30 < 0 || r31 < 0) return -1;
    {
        s32 t = (W(node, 8) < 0x16) ? 1 : (W(st, 0) > W(ctx, 0x10));
        if (!t) return -1;
    }

    mark_chain(node);

    W(ctx, 0x20) = W(ctx, 0x20) + 1;
    C = P(ctx, 0xc);
    r24 = W(C, 4);
    fn_1_2B277C(ctx, lo, hi, r21, r23, r22);

    {
        s32 d = W(st, 0x34) - W(ref, 0x34);
        if (d != 0) {
            if (d < 0x100) fn_1_2B1814(C, 9, d);
            else if (d < 0x10000) fn_1_2B1684(C, 0xa, d);
            else fn_1_2B108C(C, 0xb, d);
        }
    }

    if (P(node, 0) != 0) {
        if (W(st, 0x44) == 0 && W(ref, 0x44) != 0) fn_1_2B1814(C, 0x60, W(st, 0x40));
    } else {
        if (W(st, 0x44) == 0 && W(st, 0x40) != 0) fn_1_2B1814(C, 0x60, W(st, 0x40));
    }

    emit_axes(C, node, st);

    if (sp10 != 0) {
        fn_1_2B19C8(C, sp20);
        fn_1_2B19C8(C, sp1C);
        fn_1_2B19C8(C, sp18);
        fn_1_2B19C8(C, sp14);
    }

    W(node, 0x58) = W(C, 4);
    B(node, 0x38) = 1;
    return r30 + (r31 + (W(C, 4) - r24));
}
