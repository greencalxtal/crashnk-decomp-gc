// main_rel unit .text 0x2B3398..0x2B3DA0: fn_1_2B3398 (cell-range propagation
// over a 3-axis node) and fn_1_2B38E8 (shift/bit-length search over the same
// node, recursing into its two children). Havok has no public source, so the
// struct and function names are placeholders; offsets and callee arguments
// follow the retail disassembly. Equivalent C, not matching: the retail loops
// are reproduced step by step, but the stack slots r1+0x18..0x2C that the asm
// writes and never reads are dropped, and the sign-extension and shift helpers
// model PowerPC sraw/slw (shift taken mod 64, >= 32 saturates).

typedef unsigned char u8;
typedef signed char s8;
typedef int s32;
typedef unsigned int u32;
typedef float f32;

#define W(p, o) (*(s32 *)((u8 *)(p) + (o)))
#define F(p, o) (*(f32 *)((u8 *)(p) + (o)))
#define B(p, o) (*(u8 *)((u8 *)(p) + (o)))
#define P(p, o) (*(void **)((u8 *)(p) + (o)))

extern "C" {
void fn_1_2B1C54(void *dst, void *a, void *src, void *sub);
void fn_1_2B1CB4(void *dst, void *st, void *child, void *ctx30);
void fn_1_2B2384(void *self, void *in, void *ref, s32 *hi, s32 *lo);
s32 fn_1_2B2688(void *self, void *b);
void fn_1_2B3398(void *self, void *node, void *ref, void *out);
s32 fn_1_2B38E8(void *self, void *node, void *ref, void *out);
}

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

// The six cell bounds of out (0x48..0x5C) from the shift at out+0x24 and the
// source bounds at out+0xC..0x20. Same block in both functions.
static void set_bounds(void *out) {
    s32 sh = W(out, 0x24);
    W(out, 0x48) = slw(sraw(W(out, 0xC), sh), sh);
    W(out, 0x54) = slw(sraw(W(out, 0x10), sh) + 1, sh);
    W(out, 0x4C) = slw(sraw(W(out, 0x14), sh), sh);
    W(out, 0x58) = slw(sraw(W(out, 0x18), sh) + 1, sh);
    W(out, 0x50) = slw(sraw(W(out, 0x1C), sh), sh);
    W(out, 0x5C) = slw(sraw(W(out, 0x20), sh) + 1, sh);
}

extern "C" void fn_1_2B3398(void *self, void *node, void *ref, void *out) {
    u8 *n38 = (u8 *)node + 0x38;
    if (B(node, 0x38) != 0) return;

    if (B(node, 0x4) != 0) {
        set_bounds(out);
        for (s32 i = 0; i < 3; i++) {
            s32 sh = W(out, 0x24);
            f32 q1 = (f32)slw(1, sh);
            f32 scale = F(self, 0x3C);
            f32 f4 = F(self, 0x48);
            f32 f3 = q1 / scale;
            if (!(f3 > f4)) f3 = f4;
            f32 lim = F(self, 0x50 + 4 * i);
            f32 span = F(node, 0x10 + 8 * i) - F(node, 0xC + 8 * i);
            if (span < lim) {
                if (!(f3 < lim)) f3 = lim;
            }
            s32 q = (s32)(f3 * scale);
            W(n38, 8 + 4 * i) = W(out, 0xC + 8 * i) - q;
            W(n38, 0x14 + 4 * i) = W(out, 0x10 + 8 * i) + (q + 1);
        }
        return;
    }

    if (B(n38, 2) == 1) {
        s32 n = (W(ref, 0x24) - W(out, 0x8)) + 8;
        if (n > 0) {
            s32 cnt = n >= 4 ? 4 : n;
            s32 r6 = W(ref, 0x24);
            for (;;) {
                W(out, 0x24) = r6 - cnt;
                s32 r4 = W(ref, 0x28);
                W(out, 0x28) = r4 + slw(sraw(W(out, 0xC) - r4, r6), r6);
                if (sraw(W(out, 0x10) - W(out, 0x28), W(out, 0x24)) >= 0xFF) {
                    cnt--;
                    continue;
                }
                r4 = W(ref, 0x2C);
                W(out, 0x2C) = r4 + slw(sraw(W(out, 0x14) - r4, r6), r6);
                if (sraw(W(out, 0x18) - W(out, 0x2C), W(out, 0x24)) >= 0xFF) {
                    cnt--;
                    continue;
                }
                r4 = W(ref, 0x30);
                W(out, 0x30) = r4 + slw(sraw(W(out, 0x1C) - r4, r6), r6);
                if (sraw(W(out, 0x20) - W(out, 0x30), W(out, 0x24)) >= 0xFF) {
                    cnt--;
                    continue;
                }
                break;
            }
        } else {
            W(out, 0x24) = W(ref, 0x24);
            W(out, 0x28) = W(ref, 0x28);
            W(out, 0x2C) = W(ref, 0x2C);
            W(out, 0x30) = W(ref, 0x30);
        }
    }

    set_bounds(out);
    s32 r29 = fn_1_2B2688(self, P(node, 0xB8));
    s32 hi = 0;
    s32 lo = 0;
    fn_1_2B2384(self, node, out, &hi, &lo);

    // Children: the two pointers at node+0xF0 (r25) and node+0xEC, in that order.
    void *arr[2] = { P(node, 0xF0), P(node, 0xEC) };
    W(n38, 0x8) = 0;
    W(n38, 0xC) = 0;
    W(n38, 0x10) = 0;
    W(n38, 0x14) = 0x7FFFFFFF;
    W(n38, 0x18) = 0x7FFFFFFF;
    W(n38, 0x1C) = 0x7FFFFFFF;

    s32 idx = (s32)((u32)r29 << 2);
    for (s32 j = 0; j < 2; j++) {
        void *child = arr[j];
        if (child == 0) continue;
        u8 *c38 = (u8 *)child + 0x38;
        u8 sp2C[0x60];
        fn_1_2B1C54(sp2C, out, child, (u8 *)self + 0x30);
        fn_1_2B3398(self, child, out, sp2C);
        if (child == P(node, 0xF0)) {
            if (r29 <= 2) W(child, idx + 0x40) = 0;
        } else if (r29 <= 2) {
            W(child, idx + 0x4C) = 0x7FFFFFFF;
        }

        for (s32 i = 0; i < 3; i++) {
            u8 *cc = c38 + 4 * i;
            s8 t8 = (s8)c38[i + 3];
            if (t8 == 1 && (u32)W(cc, 0x8) <= (u32)W(out, 0x48 + 4 * i) &&
                (u32)W(cc, 0x14) >= (u32)W(out, 0x54 + 4 * i)) {
                s8 v = (s8)n38[i + 3];
                if (t8 > v) v = t8;
                n38[i + 3] = (u8)v;
                c38[i + 3] = 0;
            }
            if (t8 == 2 && (u32)W(cc, 0x8) <= (u32)W(out, 0xC + 8 * i) &&
                (u32)W(cc, 0x14) >= (u32)W(out, 0x10 + 8 * i)) {
                n38[i + 3] = 2;
                c38[i + 3] = 0;
            }
            if ((s8)c38[i + 3] == 0) {
                u32 a = (u32)W(cc, 0x8);
                u32 b = (u32)W(n38, 0x8 + 4 * i);
                if (b > a) a = b;
                W(n38, 0x8 + 4 * i) = (s32)a;
                a = (u32)W(cc, 0x14);
                b = (u32)W(n38, 0x14 + 4 * i);
                if (b < a) a = b;
                W(n38, 0x14 + 4 * i) = (s32)a;
            }
        }
    }
}

extern "C" s32 fn_1_2B38E8(void *self, void *node, void *ref, void *out) {
    u8 *n38 = (u8 *)node + 0x38;
    s32 k = W(out, 0x8);

    if (B(node, 0x4) != 0) {
        s32 lim = slw(1, k);
        f32 f2 = F(self, 0x48);
        for (s32 i = 0; i < 3; i++) {
            if (B(n38, 1) == 0) n38[i + 3] = 1;
            f32 span = F(node, 0x10 + 8 * i) - F(node, 0xC + 8 * i);
            f32 f3 = F(self, 0x50 + 4 * i);
            if (span < f3 && f3 < f2) {
                s32 r0 = (s32)(f3 * F(self, 0x3C));
                r0 = (s32)((u32)r0 << 7);
                if (r0 < lim) {
                    if (B(n38, 1) == 0) n38[i + 3] = 2;
                } else {
                    f2 = f3;
                }
            }
        }
        f32 t = 0.9f * F(self, 0x3C);
        t = f2 * t;
        s32 r0 = (s32)t;
        s32 res = bitlen((u32)r0) + 6;
        return res > k ? res : k;
    }

    if (B(n38, 1) == 0) {
        if (W(out, 0x0) < W(self, 0x14) && (W(ref, 0x24) - k + 8) > 2) n38[2] = 1;
    }

    if (B(n38, 2) == 1) {
        s32 n = (W(ref, 0x24) - k) + 8;
        if (n > 0) {
            s32 cnt = n >= 4 ? 4 : n;
            s32 r7 = W(ref, 0x24);
            for (;;) {
                W(out, 0x24) = r7 - cnt;
                s32 r6 = W(ref, 0x28);
                W(out, 0x28) = r6 + slw(sraw(W(out, 0xC) - r6, r7), r7);
                if (sraw(W(out, 0x10) - W(out, 0x28), W(out, 0x24)) >= 0xFF) {
                    cnt--;
                    continue;
                }
                r6 = W(ref, 0x2C);
                W(out, 0x2C) = r6 + slw(sraw(W(out, 0x14) - r6, r7), r7);
                if (sraw(W(out, 0x18) - W(out, 0x2C), W(out, 0x24)) >= 0xFF) {
                    cnt--;
                    continue;
                }
                r6 = W(ref, 0x30);
                W(out, 0x30) = r6 + slw(sraw(W(out, 0x1C) - r6, r7), r7);
                if (sraw(W(out, 0x20) - W(out, 0x30), W(out, 0x24)) >= 0xFF) {
                    cnt--;
                    continue;
                }
                break;
            }
        } else {
            W(out, 0x24) = W(ref, 0x24);
            W(out, 0x28) = W(ref, 0x28);
            W(out, 0x2C) = W(ref, 0x2C);
            W(out, 0x30) = W(ref, 0x30);
        }
    }

    // Two children, visited node+0xF0 first (its result goes to res[1]).
    void *ch[2] = { P(node, 0xEC), P(node, 0xF0) };
    s32 res[2] = { 0, 0 };
    s32 r29 = 0x7FFFFFFF;
    for (s32 j = 1; j >= 0; j--) {
        void *child = ch[j];
        if (child == 0) continue;
        u8 sp2C[0x60];
        fn_1_2B1CB4(sp2C, out, child, (u8 *)self + 0x30);
        res[j] = fn_1_2B38E8(self, child, out, sp2C);
        s32 o8 = W(sp2C, 0x8);
        if (o8 < r29) r29 = o8;
    }

    // t = min(k + 2, r29 + 2), with the +2 wrapping like the integer add.
    f32 fa = (f32)(s32)((u32)k + 2u);
    f32 fb = (f32)(s32)((u32)r29 + 2u);
    f32 m = (fa >= fb) ? fb : fa;
    s32 t = (s32)m;

    for (s32 j = 0; j < 2; j++) {
        void *child = ch[j];
        s32 rv = res[j];
        if (child == 0) continue;
        u8 *c38 = (u8 *)child + 0x38;
        if (B(n38, 1) == 0) {
            if (rv < k) c38[2] = 1;
        } else {
            if (c38[1] == 0 && rv < t) c38[2] = 1;
        }
        if (c38[2] == 0) t = (t >= rv) ? rv : t;
    }
    return t;
}
