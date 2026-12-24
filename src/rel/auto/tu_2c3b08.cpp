// main_rel unit .text 0x2C3B08-0x2C52F4
// qhull 2003.1 routines: ratio test (geom2), dot product, qh_detsimplex,
// qh_detroundoff, column maxima, qh_crossproduct, qh_copypoints, qh_strtol,
// qh_strtod, qh_option and the option-string parser (user.c).
// qhT (lbl_1_bss_673E0) and qhstat (lbl_1_bss_67F78) are read at raw offsets.

#include "fake_tgmath.h"

typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

#define NULL 0

#define QW(off) (*(s32*)(lbl_1_bss_673E0 + (off)))
#define QF(off) (*(f32*)(lbl_1_bss_673E0 + (off)))
#define QP(off) (*(void**)(lbl_1_bss_673E0 + (off)))
#define QFP(off) ((f32*)(lbl_1_bss_673E0 + (off)))
#define FLT_MAX_V (*(f32*)__float_max)
#define FLT_EPS_V (*(f32*)__float_epsilon)
#define FLT_NAN_V (*(f32*)__float_nan)
#define CTYPE(c) (__ctype_map[(u8)(c)])

struct QSet {
    s32 maxsize;
    void* e[1];  // NULL-terminated
};

extern "C" {
extern char lbl_1_bss_673E0[];  // qhT
extern char lbl_1_bss_67F78[];  // qhstat
extern int __float_max[];
extern int __float_epsilon[];
extern int __float_nan[];
extern unsigned char __ctype_map[];
extern char lbl_1_rodata_1CA20[];
extern char lbl_1_rodata_1CDC4[];
extern char lbl_1_rodata_1D08C[];
extern char lbl_1_rodata_1D358[];
extern char lbl_1_rodata_1D364[];
extern char lbl_1_rodata_1D374[];
extern char lbl_1_rodata_1D390[];
extern char lbl_1_rodata_1D3B0[];
extern char lbl_1_rodata_1D3D0[];
extern char lbl_1_rodata_1D3F0[];
extern char lbl_1_rodata_1D400[];
extern char lbl_1_rodata_1D410[];
extern char lbl_1_rodata_1D470[];
extern char lbl_1_rodata_1D484[];
extern char lbl_1_rodata_1D498[];
extern char lbl_1_rodata_1D4AC[];
extern char lbl_1_rodata_1D4B8[];
extern char lbl_1_rodata_1D538[];
extern char lbl_1_rodata_1D540[];
extern char lbl_1_rodata_1D544[];
extern char lbl_1_rodata_1D54C[];
extern char lbl_1_rodata_1D550[];
extern char lbl_1_rodata_1D59C[];
extern char lbl_1_rodata_1D5F0[];
extern char lbl_1_rodata_1D648[];
extern char lbl_1_rodata_1D68C[];

void* fn_1_236CD0(u32 size, s32 align);
void fn_1_23939C(char* out, const char* fmt, ...);
s32 fn_1_2395CC(u8* s);
void fn_1_2396A0(void* dst, void* src, s32 size);
void fn_1_2BB1B4(void* ctx, const char* fmt, ...);
void fn_1_2BD388(f32** rows, s32 dim, s32 ncols, s32* sign, u32* nearzero);
void fn_1_2ED2D0(s32 code, void* a, void* b);
f64 fn_8007CD74(const char* s, char** endptr);
f64 fn_80082268(f64 x);
unsigned long strlen(const char* s);
char* strncat(char* d, const char* s, unsigned long n);
long strtol(const char* str, char** end, int base);
}

extern "C" f32 fn_1_2C3B08(f32 x, f32 y, f32 lim, s32* flag);
extern "C" f32 fn_1_2C3BBC(s32 n, const f32* a, const f32* b, const f32* init);
extern "C" f32 fn_1_2C3C68(const f32* apex, QSet* points, s32 dim, u32* nearzero);
extern "C" void fn_1_2C3FD0(void);
extern "C" f32 fn_1_2C489C(f32* m, s32 nrows, s32 ncols);
extern "C" void fn_1_2C4A90(s32 dim, const f32* a, const f32* b, f32* out);
extern "C" void* fn_1_2C4AF0(const void* src, s32 numpoints, s32 dim);
extern "C" s32 fn_1_2C4B94(const char* s, char** end);
extern "C" f64 fn_1_2C4BF0(const char* s, char** end);
extern "C" void fn_1_2C4C48(const char* option, s32* ip, f32* fp);
extern "C" void fn_1_2C4D6C(char* cmd);

// Ratio test of two floats against lim (qh_sethalfspace style): x / y with
// *flag = 0, or 0.0 with *flag = 1 when the pair is within lim.
extern "C" f32 fn_1_2C3B08(f32 x, f32 y, f32 lim, s32* flag) {
    f32 ax;
    f32 ay;
    f32 q;
    if (x < lim && x > -lim) {
        ax = (x < 0.0f) ? -x : x;
        ay = (y < 0.0f) ? -y : y;
        if (ax < ay) {
            *flag = 0;
            return x / y;
        }
        *flag = 1;
        return 0.0f;
    }
    q = y / x;
    if (q > lim || q < -lim) {
        *flag = 0;
        return x / y;
    }
    *flag = 1;
    return 0.0f;
}

// Dot product of n floats accumulated onto *init.
extern "C" f32 fn_1_2C3BBC(s32 n, const f32* a, const f32* b, const f32* init) {
    f32 sum = *init;
    s32 i;
    s32 blocks;
    if (n == 0) {
        return sum;
    }
    blocks = (u32)n >> 3;
    for (i = 0; i < blocks; i++) {
        sum = a[0] * b[0] + sum;
        sum = a[1] * b[1] + sum;
        sum = a[2] * b[2] + sum;
        sum = a[3] * b[3] + sum;
        sum = a[4] * b[4] + sum;
        sum = a[5] * b[5] + sum;
        sum = a[6] * b[6] + sum;
        sum = a[7] * b[7] + sum;
        a += 8;
        b += 8;
    }
    for (i = 0; i < (n & 7); i++) {
        sum = a[i] * b[i] + sum;
    }
    return sum;
}

// qh_detsimplex: rows = points - apex in the gm matrix, then the determinant
// (explicit for dim 2 and 3, qh_gausselim for dim >= 4).
extern "C" f32 fn_1_2C3C68(const f32* apex, QSet* points, s32 dim, u32* nearzero) {
    f32* store;
    f32** rows;
    f32 det;
    s32 sign;
    s32 cnt;
    s32 i;
    s32 k;
    void** pp;
    f32* pt;

    *(s32*)(lbl_1_bss_67F78 + 0xBC) += 1;  // zinc_
    store = (f32*)QP(0xAE8);
    rows = (f32**)QP(0xAEC);
    cnt = 0;
    if (points != NULL) {
        for (pp = points->e; (pt = (f32*)*pp) != NULL; pp++) {
            if (cnt == dim) {
                break;
            }
            rows[cnt] = store;
            for (k = 0; k < dim; k++) {
                store[k] = pt[k] - apex[k];
            }
            store += dim;
            cnt++;
        }
    }
    if (cnt < dim) {
        fn_1_2BB1B4(QP(0xA04), lbl_1_rodata_1D08C, cnt, dim);
        fn_1_2ED2D0(5, NULL, NULL);
    }

    sign = 0;
    det = 0.0f;
    *nearzero = 0;
    if (dim < 2) {
        fn_1_2BB1B4(QP(0xA04), lbl_1_rodata_1CA20);
        fn_1_2ED2D0(5, NULL, NULL);
        return det;
    }
    if (dim == 2) {
        f32 absdet;
        det = rows[0][0] * rows[1][1] - rows[0][1] * rows[1][0];
        absdet = (det < 0.0f) ? -det : det;
        if (absdet < ((f32*)QP(0x66C))[1]) {
            *nearzero = 1;
        }
        return det;
    }
    if (dim == 3) {
        f32* a = rows[0];
        f32* b = rows[1];
        f32* c = rows[2];
        f32 x1 = a[1] * c[2] - a[2] * c[1];
        f32 x2 = b[1] * c[2] - b[2] * c[1];
        f32 x3 = a[1] * b[2] - a[2] * b[1];
        f32 absdet;
        det = c[0] * x3 + (a[0] * x2 - b[0] * x1);
        absdet = (det < 0.0f) ? -det : det;
        if (absdet < ((f32*)QP(0x66C))[2]) {
            *nearzero = 1;
        }
        return det;
    }
    fn_1_2BD388(rows, dim, dim, &sign, nearzero);
    det = 1.0f;
    for (i = dim - 1; i >= 0; i--) {
        det *= rows[i][i];
    }
    if (sign != 0) {
        det = -det;
    }
    return det;
}

// qh_detroundoff: DISTround and the derived tolerances in qhT, traced through
// fn_1_2C4C48 when the trace flags are set.
extern "C" void fn_1_2C3FD0(void) {
    s32 dim;
    f32 hm;
    f32 f30;
    f32 t;

    fn_1_2C4C48(lbl_1_rodata_1D358, NULL, QFP(0x650));
    if (QW(0x198) == 0) {
        dim = QW(0x1F8);
        f32 f3 = (f32)((f64)QF(0x644) * fn_80082268((f64)dim));
        if (f3 > QF(0x64C)) {
            f3 = QF(0x64C);
        }
        t = (f32)dim * f3;
        QF(0x640) = (f32)((f64)FLT_EPS_V * (1.01 * (f64)t + (f64)QF(0x644)));
        if (QW(0x16C) != 0) {
            QF(0x640) = QF(0x170) * QF(0x644) + QF(0x640);
        }
        fn_1_2C4C48(lbl_1_rodata_1D364, NULL, QFP(0x640));
    }

    dim = QW(0x1F8);
    QF(0x658) = QF(0x654) * QF(0x644);
    f32 p = QF(0x654) * (f32)dim;
    f32 s;
    if (p > 0.0f) {
        s = sqrtf(p);
    } else if (p >= 0.0f) {
        s = p;
    } else {
        s = FLT_NAN_V;
    }
    QF(0x65C) = s;
    QF(0x660) = s * QF(0x644);
    QF(0x634) = (f32)((1.01 * (f64)dim) * (f64)FLT_EPS_V);
    if (QW(0x16C) != 0) {
        QF(0x634) = QF(0x170) + QF(0x634);
    }

    hm = FLT_MAX_V * 0.5f;
    if (!(QF(0x28) >= hm)) {
        QF(0x28) = QF(0x28) - QF(0x634);
        if (QW(0x16C) != 0) {
            fn_1_2C4C48(lbl_1_rodata_1D374, NULL, QFP(0x28));
        }
    }
    if (!(QF(0x2C) >= hm)) {
        QF(0x2C) = QF(0x2C) - QF(0x634);
        if (QW(0x16C) != 0) {
            fn_1_2C4C48(lbl_1_rodata_1D390, NULL, QFP(0x2C));
        }
    }

    QF(0x80) = 2.0f * QF(0x640) + QF(0x80);
    QF(0x84) = 2.0f * QF(0x640) + QF(0x84);
    if (QW(0x16C) != 0) {
        if (QW(0x74) != 0 || QW(0xAC) != 0) {
            fn_1_2C4C48(lbl_1_rodata_1D3B0, NULL, QFP(0x80));
        }
        if (QW(0xA8) != 0) {
            fn_1_2C4C48(lbl_1_rodata_1D3D0, NULL, QFP(0x84));
        }
    }

    f30 = 1.0f;
    if (f30 > QF(0x28)) {
        f30 = QF(0x28);
    }
    if (f30 > QF(0x2C)) {
        f30 = QF(0x2C);
    }
    {
        f64 sq = fn_80082268((f64)dim);
        f64 sq2 = fn_80082268(1.0 - (f64)(f30 * f30));
        QF(0x674) = (f32)((f64)QF(0x650) * sq * sq2 + (f64)QF(0x640));
        f32 yy = (f32)dim * QF(0x80) + QF(0x640);
        if (!(QF(0x674) >= yy)) {
            QF(0x674) = yy;
        }
        yy = (f32)dim * QF(0x84) + QF(0x640);
        if (!(QF(0x674) >= yy)) {
            QF(0x674) = yy;
        }
    }
    if (QW(0x7C) != 0) {
        fn_1_2C4C48(lbl_1_rodata_1D3F0, NULL, QFP(0x674));
    }

    hm = FLT_MAX_V * 0.5f;
    QF(0x670) = 5.0f * QF(0x674);
    if (!(QF(0xA80) >= hm)) {
        if (QW(0x60) != 0 || QW(0x64) != 0) {
            f32 w;
            QW(0x1F4) = 1;
            f64 sq = fn_80082268((f64)dim);
            w = (f32)((f64)QF(0xA80) * sq + (f64)QF(0x640));
            w = 2.0f * w;
            if (!(QF(0x670) >= w)) {
                QF(0x670) = w;
            }
        }
    }
    if (QW(0x1F4) != 0) {
        fn_1_2C4C48(lbl_1_rodata_1D400, NULL, QFP(0x670));
    }
    if (QF(0xA80) < QF(0x640)) {
        fn_1_2BB1B4(QP(0xA04), lbl_1_rodata_1D410, (f64)QF(0xA80));
        fn_1_2ED2D0(1, NULL, NULL);
    }

    if (QF(0x8C) > hm) {
        if (QW(0x7C) == 0) {
            QF(0x8C) = QF(0x640);
        } else if (dim <= 3) {
            QF(0x8C) = QF(0x80);
        } else {
            QF(0x8C) = 3.0f * QF(0x80);
        }
        if (QW(0x8) != 0 && QF(0x8C) > QF(0xC)) {
            QF(0x8C) = QF(0xC);
        }
        fn_1_2C4C48(lbl_1_rodata_1D470, NULL, QFP(0x8C));
    }

    if (QF(0x70) > hm) {
        QF(0x70) = QF(0x8C);
        fn_1_2C4C48(lbl_1_rodata_1D484, NULL, QFP(0x70));
    }

    if (QW(0x8) == 0) {
        QF(0xC) = 2.0f * QF(0x8C);
        if (!(QF(0x28) >= hm)) {
            f32 t2 = (1.0f - QF(0x28)) * QF(0x644);
            if (!(QF(0xC) >= t2)) {
                QF(0xC) = t2;
            }
        }
        fn_1_2C4C48(lbl_1_rodata_1D498, NULL, QFP(0xC));
    }

    QF(0x67C) = QF(0xC);
    t = 6.0f * QF(0x70);
    if (!(QF(0xC) >= t)) {
        QF(0x67C) = t;
    }
    t = 6.0f * QF(0x8C);
    if (!(QF(0x67C) >= t)) {
        QF(0x67C) = t;
    }
    fn_1_2C4C48(lbl_1_rodata_1D4AC, NULL, QFP(0x67C));

    {
        f32 lim = 3.0f * FLT_EPS_V + QF(0xC);
        if (QF(0x8C) > lim) {
            if (QW(0x18) == 0 && QW(0x3C) == 0) {
                fn_1_2BB1B4(QP(0xA04), lbl_1_rodata_1D4B8);
            }
        }
    }

    QF(0xA8C) = QF(0x640);
    QF(0xA90) = -QF(0x640);
}

// Largest absolute column sum/range of an nrows x ncols matrix with row
// stride dim (qh_maxouter), with the qhT tolerance (30000 * eps) floor.
extern "C" f32 fn_1_2C489C(f32* m, s32 nrows, s32 ncols) {
    s32 dim = QW(0x1F8);
    f32 maxabs = -FLT_MAX_V;
    f32 sumabs = 0.0f;
    f32 maxrange = 0.0f;
    s32 i;
    s32 r;

    for (i = 0; i < ncols; i++) {
        f32 f0;
        if (QW(0x194) != 0 && i == ncols - 1) {
            f0 = maxrange;
        } else if (QW(0x30) != 0 && i == ncols - 1) {
            f0 = 2.0f * maxabs;
            f0 = f0 * maxabs;
        } else {
            f32 colmax = -FLT_MAX_V;
            f32 colmin = FLT_MAX_V;
            for (r = 0; r < nrows; r++) {
                f32 v = m[r * dim + i];
                if (colmax < v) {
                    colmax = v;
                }
                if (colmin > v) {
                    colmin = v;
                }
            }
            {
                f32 range = colmax - colmin;
                if (maxrange < range) {
                    maxrange = range;
                }
            }
            f0 = (colmax >= -colmin) ? colmax : -colmin;
        }
        sumabs += f0;
        if (maxabs < f0) {
            maxabs = f0;
        }
    }

    {
        f32 t1 = (f32)((f64)maxabs * fn_80082268((f64)dim));
        f64 lo = 30000.0 * (f64)FLT_EPS_V;
        f32 t2;
        f32 res;
        if (t1 > sumabs) {
            t1 = sumabs;
        }
        t2 = (f32)((f64)FLT_EPS_V * (1.01 * (f64)((f32)dim * t1) + (f64)maxabs));
        res = (f32)(30000.0 * (f64)t2);
        if (res < lo) {
            res = (f32)lo;
        }
        return res;
    }
}

// qh_crossproduct for dim 3; other dimensions leave out untouched.
extern "C" void fn_1_2C4A90(s32 dim, const f32* a, const f32* b, f32* out) {
    if (dim != 3) {
        return;
    }
    out[0] = a[1] * b[2] - a[2] * b[1];
    out[1] = a[2] * b[0] - a[0] * b[2];
    out[2] = a[0] * b[1] - a[1] * b[0];
}

// qh_copypoints: copy numpoints * dim floats into fresh qhull memory.
extern "C" void* fn_1_2C4AF0(const void* src, s32 numpoints, s32 dim) {
    u32 size = (u32)(numpoints * dim) * 4;
    void* p = fn_1_236CD0(size, 0x12);
    if (p == NULL) {
        fn_1_2BB1B4(QP(0xA04), lbl_1_rodata_1CDC4, numpoints);
        fn_1_2ED2D0(4, NULL, NULL);
    }
    fn_1_2396A0(p, (void*)src, (s32)size);
    return p;
}

// qh_strtol: strtol base 10 that drops one trailing space from *end.
extern "C" s32 fn_1_2C4B94(const char* s, char** end) {
    s32 v = (s32)strtol(s, end, 10);
    if (s < *end && (*end)[-1] == ' ') {
        (*end)--;
    }
    return v;
}

// qh_strtod: strtod with the same trailing-space trim.
extern "C" f64 fn_1_2C4BF0(const char* s, char** end) {
    f64 v = fn_8007CD74(s, end);
    if (s < *end && (*end)[-1] == ' ') {
        (*end)--;
    }
    return v;
}

// qh_option: appends "  option [int] [%2.2g]" to the qhT option line buffer.
extern "C" void fn_1_2C4C48(const char* option, s32* ip, f32* fp) {
    char buf[0xd0];
    s32 n;
    s32 left;

    fn_1_23939C(buf, lbl_1_rodata_1D538, option);
    if (ip != NULL) {
        fn_1_23939C(buf + strlen(buf), lbl_1_rodata_1D540, *ip);
    }
    if (fp != NULL) {
        fn_1_23939C(buf + strlen(buf), lbl_1_rodata_1D544, (f64)*fp);
    }
    n = fn_1_2395CC((u8*)buf);
    left = 0x1ff - n;
    QW(0x614) += n;
    if (left < 0) {
        left = 0;
    }
    if (QW(0x614) >= 0x50 && left > 0) {
        QW(0x614) = n;
        strncat((char*)(lbl_1_bss_673E0 + 0x414), lbl_1_rodata_1D54C, left);
        left--;
    }
    strncat((char*)(lbl_1_bss_673E0 + 0x414), buf, left);
}

// Option-string parser (user.c): P section sets dimension distances (d/D),
// Q section sets bounds (b/B) and the bB shortcut. Warnings go through ferr.
extern "C" void fn_1_2C4D6C(char* cmd) {
    char* cur = cmd;
    s32 numdim = QW(0x1FC);
    s32 hd;
    s32 c;
    s32 dim;
    f32 v;
    s32 i;

    if (QW(0x30) != 0) {
        if (QW(0x160) != 0 || QW(0x164) != 0) {
            numdim++;
        }
    }

    while (*cur != 0) {
        if (*cur == '-') {
            cur++;
        }
        if (*cur == 'P') {
            cur++;
            for (;;) {
                if (*cur == 0) {
                    break;
                }
                c = *cur++;
                if (CTYPE(c) & 6) {
                    while (CTYPE(*cur) & 6) {
                        cur++;
                    }
                    break;
                }
                if (c != 'd' && c != 'D') {
                    continue;
                }
                if (!(CTYPE(*cur) & 0x10)) {
                    fn_1_2BB1B4(QP(0xA04), lbl_1_rodata_1D550, c, cur - 1);
                    continue;
                }
                {
                    char* st = cur;
                    dim = (s32)strtol(st, &cur, 10);
                    if (st < cur && cur[-1] == ' ') {
                        cur--;
                    }
                }
                hd = QW(0x1F8);
                if (dim >= hd) {
                    fn_1_2BB1B4(QP(0xA04), lbl_1_rodata_1D59C, dim, c);
                    continue;
                }
                if (*cur == ':') {
                    cur++;
                    v = (f32)fn_1_2C4BF0(cur, &cur);
                } else {
                    v = 0.0f;
                }
                {
                    f32 av = (v < 0.0f) ? -v : v;
                    if (av > 1.0f) {
                        fn_1_2BB1B4(QP(0xA04), lbl_1_rodata_1D5F0, c, (f64)v);
                        continue;
                    }
                }
                if (c == 'd') {
                    ((f32*)QP(0x628))[dim] = v;
                } else {
                    ((f32*)QP(0x624))[dim] = v;
                }
            }
        } else if (*cur == 'Q') {
            cur++;
            for (;;) {
                if (*cur == 0) {
                    break;
                }
                c = *cur++;
                if (CTYPE(c) & 6) {
                    while (CTYPE(*cur) & 6) {
                        cur++;
                    }
                    break;
                }
                if (c == 'b' && *cur == 'B') {
                    cur++;
                    for (i = numdim; i > 0; i--) {
                        ((f32*)QP(0x630))[i - 1] = -0.5f;
                        ((f32*)QP(0x62C))[i - 1] = 0.5f;
                    }
                    continue;
                }
                if (c == 'b' && *cur == 'b') {
                    cur++;
                    continue;
                }
                if (c != 'b' && c != 'B') {
                    continue;
                }
                if (!(CTYPE(*cur) & 0x10)) {
                    fn_1_2BB1B4(QP(0xA04), lbl_1_rodata_1D648, c);
                    continue;
                }
                {
                    char* st = cur;
                    dim = (s32)strtol(st, &cur, 10);
                    if (st < cur && cur[-1] == ' ') {
                        cur--;
                    }
                }
                if (dim >= numdim) {
                    fn_1_2BB1B4(QP(0xA04), lbl_1_rodata_1D68C, dim, c, numdim);
                    continue;
                }
                if (*cur == ':') {
                    cur++;
                    v = (f32)fn_1_2C4BF0(cur, &cur);
                } else {
                    v = (c == 'b') ? -0.5f : 0.5f;
                }
                if (c == 'b') {
                    ((f32*)QP(0x630))[dim] = v;
                } else {
                    ((f32*)QP(0x62C))[dim] = v;
                }
            }
        } else {
            while (*cur != 0 && !(CTYPE(*cur) & 6)) {
                cur++;
            }
            while (CTYPE(*cur) & 6) {
                cur++;
            }
        }
    }

    {
        s32 n = QW(0x1F8);
        f32 maxv = FLT_MAX_V;
        f32 negh = -maxv * 0.5f;
        f32 halfmax = maxv * 0.5f;
        for (i = n - 1; i >= 0; i--) {
            if (((f32*)QP(0x628))[i] > negh) {
                QW(0x48) = 1;
                if (((f32*)QP(0x624))[i] >= halfmax) {
                    continue;
                }
                QW(0x48) = 0;
                QW(0x1A4) = 1;
                return;
            }
            if (((f32*)QP(0x624))[i] < halfmax) {
                QW(0x48) = 1;
            }
        }
    }
}
