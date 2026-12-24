// cri unit .text 0x801DAC8C-0x801DB820: 64-bit running accumulator record (fn_801DAC8C, fn_801DAD20), fn_801DAD50
// Record: +0x00 sum (s64), +0x08 min (s64), +0x10 max (s64), +0x18 count.
// The s64 argument of fn_801DAC8C sits in r5:r6, so r4 is an unused slot.

#define CRI_AT(T, p, off) (*(T*)((unsigned char*)(p) + (off)))

static long long cri_rd64(void* p, int off) {
    unsigned long long hi = CRI_AT(unsigned int, p, off);
    unsigned long long lo = CRI_AT(unsigned int, p, off + 4);
    return (long long)((hi << 32) | lo);
}

static void cri_wr64(void* p, int off, long long v) {
    CRI_AT(unsigned int, p, off) = (unsigned int)((unsigned long long)v >> 32);
    CRI_AT(unsigned int, p, off + 4) = (unsigned int)v;
}

extern "C" {

void fn_801DAC8C(void* p, int unused, long long a) {
    (void)unused;
    cri_wr64(p, 0x00, cri_rd64(p, 0x00) + a);
    if (a < cri_rd64(p, 0x08)) cri_wr64(p, 0x08, a);
    if (cri_rd64(p, 0x10) < a) cri_wr64(p, 0x10, a);
    CRI_AT(int, p, 0x18) += 1;
}

void fn_801DAD20(void* p) {
    cri_wr64(p, 0x00, 0);
    CRI_AT(unsigned int, p, 0x08) = 0x7FFFFFFFu;
    CRI_AT(unsigned int, p, 0x0C) = 0xFFFFFFFFu;
    cri_wr64(p, 0x10, 0);
    CRI_AT(int, p, 0x18) = 0;
}

// unsigned wrap for the 64-bit helpers (the retail adds/subtracts/multiplies mod 2^64)
static long long cri_add(long long a, long long b) { return (long long)((unsigned long long)a + (unsigned long long)b); }
static long long cri_sub(long long a, long long b) { return (long long)((unsigned long long)a - (unsigned long long)b); }
static long long cri_mul(long long a, long long b) { return (long long)((unsigned long long)a * (unsigned long long)b); }

// the global name buffer (.bss 0x18), owner at +0x10
struct CriText {
    int size;      // +0x00
    char* ptr;     // +0x04
    char* end8;    // +0x08
    char* cur;     // +0x0C
    void* owner;   // +0x10
    int pad14;
};
extern CriText lbl_80294718;
extern unsigned int lbl_8027F960;

void* memset(void* dst, int val, unsigned long n);
char* strcpy(char* dst, const char* src);
int sprintf(char* dst, const char* fmt, ...);
long long __div2i(long long a, long long b);
double __cvt_sll_dbl(long long v);

// Clamp-and-log step of the 64-bit tracker: A/B are 2-value pairs, C the output pair, S the record.
void fn_801DAD50(void* S, void* A, void* B, void* C) {
    // early out: B.1 == 1, or S.0 == 0: C = A
    if (cri_rd64(B, 8) == 1 || CRI_AT(int, S, 0) == 0) {
        cri_wr64(C, 0, cri_rd64(A, 0));
        cri_wr64(C, 8, cri_rd64(A, 8));
        return;
    }

    // A.0 = max(A.0, S.188)
    if (cri_rd64(A, 0) < cri_rd64(S, 0x188)) cri_wr64(A, 0, cri_rd64(S, 0x188));

    if (CRI_AT(int, S, 4) == 1) {
        CRI_AT(int, S, 8) = 0;
    } else if (CRI_AT(int, S, 8) == 0) {
        if (cri_rd64(S, 0x188) < cri_rd64(A, 0)) {
            CRI_AT(int, S, 8) = 1;
            long long q;
            if (cri_rd64(S, 0x178) == -1) {
                q = __div2i(cri_mul(cri_rd64(A, 8), cri_rd64(S, 0x158)), cri_rd64(S, 0x160));
            } else {
                q = __div2i(cri_mul(cri_rd64(A, 8), cri_rd64(S, 0x168)), cri_rd64(S, 0x170));
            }
            cri_wr64(S, 0x178, cri_rd64(B, 0));
            cri_wr64(S, 0x180, cri_add(cri_rd64(A, 0), q));
            memset((char*)S + 0x18, 0, 0xF0);
            CRI_AT(int, S, 0x14) = 0;
            CRI_AT(int, S, 0x19c) += 1;
        } else if (CRI_AT(int, S, 0xc) == 0) {
            CRI_AT(int, S, 8) = 1;
        }
    }

    // S.188 = max(S.188, A.0)
    if (!(cri_rd64(A, 0) < cri_rd64(S, 0x188))) cri_wr64(S, 0x188, cri_rd64(A, 0));

    // W: 0 when S.178 == -1, else S.180 + (A.1 * (B.0 - S.178)) / B.1
    long long W = 0;
    if (cri_rd64(S, 0x178) != -1) {
        long long diff = cri_sub(cri_rd64(B, 0), cri_rd64(S, 0x178));
        long long q2 = __div2i(cri_mul(cri_rd64(A, 8), diff), cri_rd64(B, 8));
        W = cri_add(cri_rd64(S, 0x180), q2);
    }

    if (CRI_AT(int, S, 8) == 0) {
        if (cri_rd64(S, 0x188) < W) {
            cri_wr64(S, 0x178, cri_rd64(B, 0));
            if (CRI_AT(int, S, 0xc) != 0) {
                cri_wr64(S, 0x180, cri_rd64(S, 0x188));
            } else {
                cri_wr64(S, 0x180, cri_rd64(S, 0x128));
            }
            CRI_AT(int, S, 0x190) += 1;
        }
    } else if (CRI_AT(int, S, 0xc) == 1) {
        long long AW = cri_sub(cri_rd64(A, 0), W);
        long long absAW = AW < 0 ? cri_sub(0, AW) : AW;
        long long q3 = __div2i(cri_mul(cri_rd64(A, 8), cri_rd64(S, 0x148)), cri_rd64(S, 0x150));
        if (q3 < absAW) {
            cri_wr64(S, 0x178, cri_rd64(B, 0));
            cri_wr64(S, 0x180, cri_rd64(A, 0));
            memset((char*)S + 0x18, 0, 0xF0);
            CRI_AT(int, S, 0x14) = 0;
            CRI_AT(int, S, 0x19c) += 1;
            CRI_AT(int, S, 0x1a0) += 1;
        } else {
            // ring of N words at S+0x18, indexed by the old counter
            int N = CRI_AT(int, S, 0x10);
            int old = CRI_AT(int, S, 0x14);
            CRI_AT(int, S, 0x14) = old + 1;
            int idx = N > 0 ? old % N : 0;
            CRI_AT(int, S, 0x18 + idx * 4) = (int)AW;

            unsigned int us = 0;
            for (int i = 0; i < N; i++) us += CRI_AT(unsigned int, S, 0x18 + i * 4);
            int avg = N > 0 ? (int)us / N : 0;
            CRI_AT(int, S, 0x1a4) = avg;
            CRI_AT(int, S, 0x1a8) = avg;
            long long avg64 = avg;
            long long absavg = avg64 < 0 ? cri_sub(0, avg64) : avg64;

            long long q4 = __div2i(cri_mul(cri_rd64(A, 8), cri_rd64(S, 0x138)), cri_rd64(S, 0x140));
            if (q4 < absavg) {
                long long r2 = __div2i(cri_add(avg64, avg64), q4);
                long long V;
                if (q4 < avg64) {
                    V = cri_sub(r2, 1);
                    CRI_AT(int, S, 0x194) += (int)V;
                } else {
                    V = cri_add(r2, 1);
                    CRI_AT(int, S, 0x198) -= (int)V;
                }
                // tail: S.178 = B.0, S.180 = W + (V * Q4) / 2, every ring word -= R.lo
                cri_wr64(S, 0x178, cri_rd64(B, 0));
                long long R = cri_mul(V, q4) / 2;
                cri_wr64(S, 0x180, cri_add(W, R));
                for (int i = 0; i < N; i++) CRI_AT(int, S, 0x18 + i * 4) -= (int)R;
                unsigned int us2 = 0;
                for (int i = 0; i < N; i++) us2 += CRI_AT(unsigned int, S, 0x18 + i * 4);
                CRI_AT(int, S, 0x1a8) = N > 0 ? (int)us2 / N : 0;
            }
        }
    }

    // out = S.180 + (A.1 * (B.0 - S.178)) / B.1, 0 when S.178 == -1
    long long Wout = 0;
    if (cri_rd64(S, 0x178) != -1) {
        long long diff = cri_sub(cri_rd64(B, 0), cri_rd64(S, 0x178));
        long long q5 = __div2i(cri_mul(cri_rd64(A, 8), diff), cri_rd64(B, 8));
        Wout = cri_add(cri_rd64(S, 0x180), q5);
    }
    cri_wr64(C, 0, Wout);
    cri_wr64(C, 8, cri_rd64(A, 8));
    if (cri_rd64(C, 0) < cri_rd64(S, 0x128)) {
        cri_wr64(C, 0, cri_rd64(S, 0x128));
        cri_wr64(C, 8, cri_rd64(S, 0x130));
    }

    cri_wr64(S, 0x108, cri_rd64(A, 0));
    cri_wr64(S, 0x110, cri_rd64(A, 8));
    cri_wr64(S, 0x118, cri_rd64(B, 0));
    cri_wr64(S, 0x120, cri_rd64(B, 8));
    cri_wr64(S, 0x128, cri_rd64(C, 0));
    cri_wr64(S, 0x130, cri_rd64(C, 8));

    // running min/max of (A.lo - C.lo), split on S.8
    int d = (int)(CRI_AT(unsigned int, A, 4) - CRI_AT(unsigned int, C, 4));
    if (CRI_AT(int, S, 8) == 0) {
        int m = CRI_AT(int, S, 0x1ac);
        CRI_AT(int, S, 0x1ac) = m > d ? m : d;
        int mn = CRI_AT(int, S, 0x1b0);
        CRI_AT(int, S, 0x1b0) = mn < d ? mn : d;
    } else {
        int m = CRI_AT(int, S, 0x1b4);
        CRI_AT(int, S, 0x1b4) = m > d ? m : d;
        int mn = CRI_AT(int, S, 0x1b8);
        CRI_AT(int, S, 0x1b8) = mn < d ? mn : d;
    }

    // debug line into the name buffer
    CriText* lbl = &lbl_80294718;
    lbl->owner = S;
    if (lbl->ptr != 0) {
        double c1 = __cvt_sll_dbl(cri_rd64(S, 0x120));
        double c2 = __cvt_sll_dbl(cri_rd64(S, 0x118));
        double f3 = 1000.0 * (c2 / c1) + 0.5;
        int t = (int)f3;
        if ((double)t > f3) t -= 1;
        int qlo = (int)__div2i(cri_rd64(S, 0x118), cri_rd64(S, 0x120));
        char buf[0x80];
        int n = sprintf(buf,
                        "%08X, %d, %d, %08X%08X, %d, %d, %d, %d,   %d, %d,   %d, %d, %d, %d,   %d, %d,   %d, %d, %d, %d, %d,   %d, %d,   %d \n",
                        (unsigned int)S, qlo, t,
                        (unsigned int)(cri_rd64(S, 0x118) >> 32), (unsigned int)cri_rd64(S, 0x11c),
                        (int)(cri_rd64(S, 0x11c) & 0x7FFFFFFF),
                        CRI_AT(int, S, 0x18c), CRI_AT(int, S, 0x10c), CRI_AT(int, S, 0x12c),
                        CRI_AT(int, S, 0x10c) - CRI_AT(int, S, 0x12c),
                        CRI_AT(int, S, 0x18c) - CRI_AT(int, S, 0x12c),
                        CRI_AT(int, S, 0x1ac), CRI_AT(int, S, 0x1b0), CRI_AT(int, S, 0x1b4), CRI_AT(int, S, 0x1b8),
                        CRI_AT(int, S, 4), CRI_AT(int, S, 8),
                        CRI_AT(int, S, 0x19c), CRI_AT(int, S, 0x1a0), CRI_AT(int, S, 0x190), CRI_AT(int, S, 0x194),
                        CRI_AT(int, S, 0x198), CRI_AT(int, S, 0x1a4), CRI_AT(int, S, 0x1a8),
                        (int)lbl_8027F960);
        strcpy(lbl->cur, buf);
        char* cur = lbl->cur + n;
        if (cur >= lbl->ptr + (lbl->size - 0x400)) cur = lbl->end8;
        lbl->cur = cur;
    }
}

}
