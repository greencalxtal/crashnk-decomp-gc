// cri unit .text 0x801D1DA0-0x801D2DCC (CRI middleware, docs/CENSUS.md).
// Seven functions: fn_801D1DA0, fn_801D1E98 (callback), fn_801D1EDC,
// fn_801D2220 (setup), fn_801D2398, fn_801D25EC, fn_801D29F8.
// lbl_80282678 is a 0x70-byte work block in .bss. Work structures are not
// recovered: fields are reached at their retail byte offsets through
// unsigned char arithmetic. Pointers are stored as 32-bit words.
// The 0x8c-based slots (wk+0x8c) are the per-stream records.

extern char lbl_80282678[];

#define FW(p, o) (*(int*)((unsigned char*)(p) + (o)))
#define FP(p, o) (*(void**)((unsigned char*)(p) + (o)))
#define FH(p, o) (*(short*)((unsigned char*)(p) + (o)))

// Word copy that retail does inline with lwz/stw pairs (no memcpy call).
static void cri_words(void* dst, const void* src, int n) {
    int* d = (int*)dst;
    const int* s = (const int*)src;
    for (int i = 0; i < n; i++) d[i] = s[i];
}

extern "C" {
// Callees outside this unit.
int fn_801AA6F4(void* sj, int mode, int v);
void fn_801CCF94(void* self, int idx, int n);
int fn_801CFBFC(void* self, unsigned code);
void fn_801D5D88(void* self, int k);
int fn_801D862C(void* self, int k);
void fn_801D9264(int* w, int* lo, int* hi);
void fn_801D9604(void* self, int* a, int* b);
void fn_801DAC8C(void* p, int r4, int hi, int lo);
int fn_801DE1CC(int a, int b, int c, int d);
void fn_801DE318(void* dst, int val, int words);
unsigned long long fn_801DE4A8(void);
void* memcpy(void*, const void*, unsigned long);
void* fn_801B80A0(void);
int fn_801B7D3C(void* self);
int fn_801B585C(void* h, int (*cb)(void*, int), void* ctx);
void fn_801B7C58(void* h, int idx, int val);
int fn_801B54E8(void* a, int b, int c);
int fn_801B59CC(void* h, void* sj, void* out);
void fn_801B5B38(void* h, int* a, int* b);
void fn_801B7E24(void* h, int* o1, int* o2);
void* fn_801D5C70(void* self);
void fn_801D5BDC(void* p);
void fn_801D5C34(void* p);
void fn_801D5C48(void* p);
void fn_801D5C5C(void* p);
void fn_801D9C9C(void* self, int v);
int fn_801D9C64(void* self, int v);
int fn_801D89A4(void* self);
void fn_801D6B0C(void* self, int a, int b);
int fn_801D1E98(void* self, int code);
int fn_801D1EDC(void* self, void* out);
int fn_801D2398(void* self, void* a, void* dst, void** pp);
}

// Stub of the per-stream record at self+0x1b30 (wk), copied from the caller's
// argument block. wk+0x0 is the handle, wk+0x4..0x27 and wk+0x28..0x2f
// and wk+0x30..0x6f are the three copies made by fn_801D1DA0.
extern "C" int fn_801D1DA0(void* self) {
    unsigned char* wk = (unsigned char*)FP(self, 0x1b30);
    unsigned char* G = (unsigned char*)lbl_80282678;
    void* h = FP(wk, 0);
    if (h == 0) return 0;
    cri_words(G + 0x4C, wk + 0x4, 9);
    memcpy(G + 0x44, wk + 0x28, 8);
    memcpy(G + 0x04, wk + 0x30, 0x40);
    if (fn_801B7D3C(h) != 0) return fn_801CFBFC(self, 0xff000f0c);
    FW(wk, 0) = 0;
    return 0;
}

// Callback passed to fn_801B585C. Returns the self word when no error code is
// raised. The raise set is code == -1, code < -3, code >= 1.
extern "C" int fn_801D1E98(void* self, int code) {
    if (code == -1 || code < -3 || code >= 1) return fn_801CFBFC(self, (unsigned)code);
    return (int)self;
}

// Validates the G block and copies it into out, then builds 16 stream slots.
extern "C" int fn_801D1EDC(void* self, void* out) {
    unsigned char* G = (unsigned char*)lbl_80282678;
    unsigned char* o = (unsigned char*)out;
    int n = FW(G, 0x68);
    if (n <= 0 || n > 16) return fn_801CFBFC(self, 0xff000f15);
    int ok = FW(G, 0x5C) != 0 && FW(G, 0x6C) != 0;
    if (!ok) {
        ok = FW(G, 0x44) != 0 && FW(G, 0x48) != 0;
        for (int i = 0; ok && i < n; i++) {
            if (FW(G, 4 + 4 * i) == 0) ok = 0;
        }
    }
    if (!ok) return fn_801CFBFC(self, 0xff000f15);

    cri_words(o + 4, G + 0x4C, 9);
    memcpy(o + 0x28, G + 0x44, 8);
    memcpy(o + 0x30, G + 0x04, 0x40);

    FW(o, 0x00) = 0;
    FW(o, 0x70) = 0;
    FW(o, 0x74) = 5;
    FW(o, 0x78) = 0xc0;
    FW(o, 0x100) = 0;
    FW(o, 0x104) = 1;
    FW(o, 0x7c) = 0;
    FW(o, 0x80) = 0;
    FW(o, 0x128) = 0;
    FW(o, 0x12c) = 0;
    FW(o, 0x130) = 0;

    for (int k = 0; k < 16; k++) {
        unsigned char* e = o + 0x138 + 0x78 * k;
        FW(e, 0x00) = 0;
        FW(e, 0x04) = FW(o, 0x30 + 4 * k);
        FW(e, 0x08) = 0;
        FW(e, 0x0c) = 1;
        FW(e, 0x10) = 0;
        FW(e, 0x14) = 0;
        FW(e, 0x18) = 0;
        FW(e, 0x1c) = 0;
        FW(e, 0x20) = 0;
        fn_801DE318(e + 0x28, -1, 0x14);
    }

    FW(o, 0x84) = 0;
    FW(o, 0x88) = 0;
    fn_801DE318(o + 0x8c, -1, 0x14);

    FW(o, 0xdc) = -1;
    FW(o, 0xe0) = 0;
    FW(o, 0xe4) = 0x7fffffff;
    FW(o, 0xe8) = 0;
    FW(o, 0xec) = 0;
    FW(o, 0xf0) = 0;
    FW(o, 0xf4) = -1;
    FW(o, 0xf8) = 0;
    FW(o, 0xfc) = -1;
    for (int off = 0x8b8; off <= 0x948; off += 4) FW(o, off) = 0;
    for (int k = 0; k < 16; k++) {
        FP(o, 0x15c + 0x78 * k) = o + 0x8cc + 8 * k;
    }
    return 0;
}

// Opens the stream: handle lookup, fn_801D1EDC setup, then fills the handle
// with its parameter block.
extern "C" int fn_801D2220(void* self) {
    if (fn_801D862C(self, 5) == 0) return 0;
    unsigned char* wk = (unsigned char*)self + 0x1ec0;
    FP(self, 0x1b30) = wk;
    int r = fn_801D1EDC(self, wk);
    if (r != 0) return r;
    void* h = fn_801B80A0();
    if (h == 0) return fn_801CFBFC(self, 0xff000f0a);
    if (fn_801B585C(h, fn_801D1E98, self) != 0) {
        fn_801B7D3C(h);
        return fn_801CFBFC(self, 0xff000f0b);
    }
    fn_801B7C58(h, 1, fn_801D862C(self, 0));
    fn_801B7C58(h, 2, fn_801D862C(self, 1));
    fn_801B7C58(h, 3, 0);
    fn_801B7C58(h, 4, 0);
    fn_801B7C58(h, 5, 0);
    fn_801B7C58(h, 6, FW(self, 0x38));
    fn_801B7C58(h, 7, 0x7fffffff);
    fn_801B7C58(h, 8, 0);
    fn_801B7C58(h, 9, 0);
    FP(wk, 0) = h;
    return 0;
}

// Per-frame layout step. A is the stream record (wk+0x8c), dst the output
// record, pp receives the chosen buffer. Returns -1 when no buffer is free.
extern "C" int fn_801D2398(void* self, void* A, void* dst, void** pp) {
    unsigned char* wk = (unsigned char*)FP(self, 0x1b30);
    if (FW(wk, 0x130) != 0) {
        *pp = FP(wk, 0x130);
    } else {
        *pp = fn_801D5C70(self);
        if (*pp == 0) {
            FW(self, 0x970) = 1;
            return -1;
        }
    }
    unsigned char* P = (unsigned char*)*pp;
    cri_words(P + 0x28, A, 20);

    if (FW(self, 0x38) == 3) {
        int k = FW(A, 0x18);
        if (k == 1 || k == 2) {
            if (FW(wk, 0x130) == 0) {
                fn_801D5BDC(FP(wk, 0x128));
                FP(wk, 0x128) = FP(wk, 0x12c);
                FP(wk, 0x12c) = P;
            }
        }
        int a0 = FW(A, 0);
        int a1 = FW(A, 4);
        int q0 = (a0 + 15) / 16;
        int b0 = ((unsigned)q0 >> 27) & 1;
        int r5v = q0 * 16;
        int r4v = ((r5v + 31) / 32) * 32;
        int r3v = (((b0 + r5v) >> 1) + 31) / 32;
        int r5w = r3v * 32;
        FH(dst, 0x0e) = (short)r4v;
        FH(dst, 0x0c) = (short)r5w;
        int q1 = (a1 + 15) / 16;
        int r6v = q1 * 16;
        int b1 = ((unsigned)q1 >> 27) & 1;
        int r0v = (b1 + r6v) >> 1;
        int t = FW(FP(wk, 0x128), 4);
        FW(dst, 0x08) = t;
        FW(dst, 0x00) = t + r6v * r4v;
        int r7v = r0v * r5w;
        FW(dst, 0x04) = FW(dst, 0x00) + r7v;
        FH(dst, 0x1e) = (short)r4v;
        FH(dst, 0x1c) = (short)r5w;
        int u = FW(FP(wk, 0x12c), 4);
        FW(dst, 0x18) = u;
        FW(dst, 0x10) = u + r6v * r4v;
        FW(dst, 0x14) = FW(dst, 0x10) + r7v;
    } else {
        int k = FW(A, 0x18);
        if (k == 1 || k == 2) {
            FW(wk, 0x100) ^= 1;
            FW(wk, 0x104) ^= 1;
        }
        unsigned char* base = wk + 0x108;
        cri_words(dst, base + FW(wk, 0x100) * 16, 4);
        cri_words((unsigned char*)dst + 0x10, base + FW(wk, 0x104) * 16, 4);
    }
    FW(dst, 0x20) = FW(P, 4);
    FP(dst, 0x24) = P + 0x28;
    FW(dst, 0x28) = 0;
    FW(dst, 0x2c) = 0;
    FW(self, 0x970) = 0;
    return 0;
}

// Per-frame stream update. Returns 0 on success, or the error code from
// fn_801CFBFC when the stream fails.
extern "C" int fn_801D25EC(void* self, void* sj) {
    unsigned char fr[0x60];
    unsigned char* A = fr + 0x30;
    void* P = 0;
    unsigned char* wk = (unsigned char*)FP(self, 0x1b30);
    unsigned char* S = wk + 0x8c;
    void* h = FP(wk, 0);

    if (fn_801D2398(self, S, A, &P) != 0) return 0;

    int sz = FW(wk, 0x8c8);
    if (sz > 0) {
        void* Q = FP(P, 0x24);
        memcpy(FP(Q, 0), FP(wk, 0x8c4), (unsigned long)sz);
        FW(FP(P, 0x24), 4) = sz;
    }

    unsigned char* D = (unsigned char*)self + 0xda4;
    unsigned char* C = (unsigned char*)self + 0xcdc;
    unsigned char* N = (unsigned char*)self + 0xd54;
    if (FW(self, 0xda4) == 0) {
        cri_words(fr + 0x14, N + 4, 7);
        int mode = FW(wk, 0x74);
        int f = (mode == 2 || mode == 3);
        if (!f && FW(self, 0x9b0) != 0) FW(fr, 0x2c) = 0;
        fn_801D9264((int*)(fr + 0x14), (int*)(fr + 0x08), (int*)(fr + 0x0c));
        FW(D, 0x04) = FW(fr, 0x14);
        FW(D, 0x08) = FW(fr, 0x18);
        FW(D, 0x0c) = FW(fr, 0x1c);
        FW(D, 0x10) = FW(fr, 0x20);
        FW(D, 0x14) = FW(fr, 0x24);
        FW(D, 0x18) = FW(fr, 0x28);
        FW(D, 0x1c) = FW(fr, 0x2c);
        FW(D, 0x20) = FW(fr, 0x08) - FW(C, 0x20);
        FW(D, 0x24) = FW(fr, 0x0c);
        FW(D, 0x00) = 1;
    }

    unsigned long long t0 = fn_801DE4A8();
    int a = fn_801AA6F4(sj, 0, 1);
    int r31v = fn_801B59CC(h, sj, A);
    int r30v = fn_801AA6F4(sj, 0, 1) - a;
    unsigned long long t1 = fn_801DE4A8();
    unsigned lo_now = (unsigned)t1;
    unsigned long long dd = t1 - t0;
    fn_801DAC8C((unsigned char*)self + 0x2918 + FW(S, 0x18) * 32, (int)lo_now,
                (int)(unsigned)(dd >> 32), (int)(unsigned)dd);
    FW(self, 0x998) += FW(A, 0x28);
    FW(self, 0x99c) += FW(A, 0x2c);

    int r23;
    if (r31v == 0) {
        r23 = 0;
    } else if (r31v == -2 || r31v == -3) {
        r23 = (r30v > 0) ? 0 : fn_801CFBFC(self, (unsigned)r31v);
    } else {
        r23 = fn_801CFBFC(self, 0xff000f06);
    }
    fn_801CCF94(self, FW(self, 0x1b38), r30v);
    if (r23 != 0) {
        fn_801D5C5C(P);
        return r23;
    }

    if (r30v <= 0) {
        if (FW(wk, 0x130) == 0) fn_801D5C5C(P);
        return 0;
    }

    unsigned char* Pb = (unsigned char*)P;
    fn_801D5D88(self, 0);
    FW(Pb, 0x0c) = FW(self, 0xd78);
    FW(Pb, 0x08) = FW(self, 0xde0) + (FW(self, 0xd74) - FW(self, 0xdc4));
    FW(Pb, 0x1c) = FW(self, 0xd74);
    FW(Pb, 0x20) = FW(self, 0xd74) + FW(self, 0xde0);
    if (FW(self, 0xf00) < FW(Pb, 0x08)) {
        FW(self, 0xf00) = FW(Pb, 0x08);
        FW(self, 0xf04) = FW(Pb, 0x0c);
    }
    FW(Pb, 0x18) = FW(wk, 0x88);
    FW(Pb, 0x10) = FW(A, 0x28);
    FW(Pb, 0x14) = FW(A, 0x2c);
    if (FW(S, 0x34) != 3 && FW(wk, 0x130) == 0) {
        FP(wk, 0x130) = P;
    } else {
        FW(wk, 0x130) = 0;
    }
    if (FW(wk, 0x130) == 0) {
        if (FW(self, 0x38) == 3 && (FW(S, 0x18) == 1 || FW(S, 0x18) == 2)) {
            fn_801D5C34(P);
        } else {
            fn_801D5C48(P);
        }
        fn_801B7E24(h, (int*)((unsigned char*)self + 0x954), (int*)((unsigned char*)self + 0x958));
        fn_801D6B0C(self, 1, FW(S, 0x18));
        FW(wk, 0x84) = 0;
    }
    return 0;
}

// Stream state machine. Returns 1 when a stream is ready to advance, else 0.
extern "C" int fn_801D29F8(void* self, void* rect) {
    unsigned char* wk = (unsigned char*)FP(self, 0x1b30);
    unsigned char* C = (unsigned char*)self + 0xd54;
    unsigned char* A = (unsigned char*)self + 0xda4;
    int mode = FW(wk, 0xa4);
    int r27 = 0;
    int r3;

    if (fn_801D862C(self, 0x2f) == 1) return 1;
    if (fn_801D862C(self, 0x27) == 1) return 0;
    if (FW(wk, 0x130) != 0) return 0;

    int flag1 = 0;
    if (FW(self, 0x2910) >= 0 && FW(A, 0) == 0) {
        flag1 = fn_801DE1CC(FW(self, 0x2910), FW(self, 0x2914), FW(C, 0x20), FW(C, 0x24)) == 0;
    }
    if (flag1) { r27 = 1; goto post; }

    int flag2;
    if (mode == 0 || mode >= 4) {
        flag2 = 1;
    } else {
        int v = (mode == 1) ? FW(self, 0x9a8) : (mode == 2) ? FW(self, 0x9ac) : FW(self, 0x9b0);
        flag2 = (v == 0);
    }
    if (flag2) { r27 = 1; goto post; }

    if (mode == 3) {
        if (fn_801D862C(self, 7) != 0) {
            r3 = 0;
        } else {
            r3 = fn_801B54E8(FP(rect, 0), FW(rect, 4), FW(self, 0x914) * FW(self, 0x918));
            if (r3 != 0) FW(self, 0x95c) += 1;
        }
    } else {
        r3 = 0;
    }
    if (r3 != 0) { r27 = 1; goto post; }

    {
        int s74 = FW(wk, 0x74);
        int flag3 = 0;
        if (s74 == 2 && (mode == 2 || mode == 3)) flag3 = 1;
        if (s74 == 3 && mode == 3) flag3 = 1;
        if (flag3) { r27 = 1; goto post; }
    }

    {
        unsigned char* Q = (unsigned char*)self + 0xcc0;
        int lag;
        if (FW(self, 0xda4) == 0) {
            lag = 0;
        } else {
            lag = FW(Q, 0x120) + (FW(Q, 0xb4) - FW(Q, 0x104));
        }
        void* fp = FP(Q, 0x18);
        int r26v = FW(Q, 0xb8);
        int res;
        if (fp != 0) {
            res = ((int (*)(void*, int, int, int))fp)(self, mode, lag, r26v);
        } else {
            if (mode == 1) fn_801D9C9C(Q, lag);
            if (mode == 1 || mode == 2) lag = fn_801D9C64(Q, lag);
            int t = fn_801D89A4(self);
            if (t <= 1000 && FW(wk, 0x84) >= FW(self, 0xa38)) {
                res = 0;
            } else {
                int t10, t14;
                fn_801D9604(self, &t10, &t14);
                if (t10 < 0) {
                    res = 0;
                } else {
                    int d = (r26v * FW(self, 0xa48)) / FW(self, 0xa4c);
                    lag = lag - d;
                    if (fn_801DE1CC(t10, t14, lag, r26v) == 0) {
                        FW(wk, 0x84) += 1;
                        res = 1;
                    } else {
                        res = 0;
                    }
                }
            }
        }
        r3 = res;
        r27 = (r3 != 0);
    }

post:
    {
        int s25 = FW(wk, 0x74);
        if (FW(wk, 0xe0) != 0) {
            int a8 = 0, ac = 0;
            fn_801B5B38(FP(wk, 0), &a8, &ac);
            if (a8 == 0 && ac == 1) s25 = 2;
            if (a8 == 1) s25 = 5;
        }
        if (r27 == 1) {
            int m = FW(wk, 0xa4);
            if (m == 1 || m == 2) s25 = 2;
        } else {
            if (s25 == 2) {
                s25 = 3;
            } else if (s25 == 3) {
                s25 = 5;
            }
        }
        FW(wk, 0x74) = s25;
    }
    return r27;
}
