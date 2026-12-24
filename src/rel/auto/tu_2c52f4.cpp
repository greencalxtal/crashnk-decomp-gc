// REL unit .text 0x2C52F4..0x2C6A80 (auto/tu_2c52f4): qhull setup.
//
//  - fn_1_2C52F4 clears the global qhT (lbl_1_bss_673E0), fills in the
//    defaults and calls the option/flag interpreter fn_1_2C050C;
//  - fn_1_2C5474 parses the option flags (qh_initflags): it echoes the
//    option list, reports option errors and warnings, and derives the
//    dimension dependent constants.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail. Field access is by byte offset into the qhT block, as in the
// neighbouring qhull units.

typedef unsigned char u8;
typedef signed char s8;
typedef short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

extern "C" {
extern char lbl_1_bss_673E0[];
extern f32 __float_epsilon;
extern f32 __float_max;
extern f32 __float_min;
extern char lbl_1_rodata_1D538[];
extern char lbl_1_rodata_1D540[];
extern char lbl_1_rodata_1D54C[];
extern char lbl_1_rodata_1D6D0[];
extern char lbl_1_rodata_1D6D8[];
extern char lbl_1_rodata_1D6E4[];
extern char lbl_1_rodata_1D6F0[];
extern char lbl_1_rodata_1D75C[];
extern char lbl_1_rodata_1D76C[];
extern char lbl_1_rodata_1D788[];
extern char lbl_1_rodata_1D80C[];
extern char lbl_1_rodata_1D814[];
extern char lbl_1_rodata_1D824[];
extern char lbl_1_rodata_1D888[];
extern char lbl_1_rodata_1D8F4[];
extern char lbl_1_rodata_1D948[];
extern char lbl_1_rodata_1D9A4[];
extern char lbl_1_rodata_1D9EC[];
extern char lbl_1_rodata_1DA18[];
extern char lbl_1_rodata_1DA38[];
extern char lbl_1_rodata_1DA7C[];
extern char lbl_1_rodata_1DA8C[];
extern char lbl_1_rodata_1DAA0[];
extern char lbl_1_rodata_1DB14[];
extern char lbl_1_rodata_1DBD0[];
extern char lbl_1_rodata_1DC24[];
extern char lbl_1_rodata_1DC78[];
extern char lbl_1_rodata_1DCD0[];
extern char lbl_1_rodata_1DD30[];
extern char lbl_1_rodata_1DD7C[];
extern char lbl_1_rodata_1DD88[];
extern char lbl_1_rodata_1DD94[];
extern char lbl_1_rodata_1DE00[];
extern char lbl_1_rodata_1DE0C[];
extern char lbl_1_rodata_1DE84[];
extern char lbl_1_rodata_1DED0[];
extern char lbl_1_rodata_1DF08[];
extern char lbl_1_rodata_1DF50[];
extern char lbl_1_rodata_1DFD4[];

u32 fn_1_237358();
void fn_1_2EA86C();
void* memset(void*, int, unsigned long);
char* strcat(char* dst, const char* src);
char* strncat(char* dst, const char* src, unsigned long n);
unsigned long strlen(const char* s);
void fn_1_23939C(char* out, const char* fmt, ...);
s32 fn_1_2395CC(const char* s);
s32 fn_1_239768();
s32 fn_1_2C0550();
void fn_1_2C050C(s32 a, s32 b, s32 c, void* d, f32 e, f32 f);
void fn_1_2BB1B4(void* ctx, const char* fmt, ...);
void fn_1_2ED2D0(s32 code, void* a, void* b);
}

// qhT at lbl_1_bss_673E0, accessed by byte offset.
#define QI(o) (*(s32*)(lbl_1_bss_673E0 + (o)))
#define QU(o) (*(u32*)(lbl_1_bss_673E0 + (o)))
#define QF(o) (*(f32*)(lbl_1_bss_673E0 + (o)))
#define QP(o) (*(void**)(lbl_1_bss_673E0 + (o)))

// Appends one line to the echoed option list at qhT+0x414; the column
// counter at qhT+0x614 wraps once it reaches 0x50.
static void qh_optAppend(const char* text) {
    s32 len = fn_1_2395CC(text);
    s32 room = 0x1FF - len;
    QI(0x614) = QI(0x614) + len;
    if (room < 0) {
        room = 0;
    }
    if (QI(0x614) >= 0x50 && room > 0) {
        QI(0x614) = len;
        strncat(lbl_1_bss_673E0 + 0x414, lbl_1_rodata_1D54C, room);
        room -= 1;
    }
    strncat(lbl_1_bss_673E0 + 0x414, text, room);
}

// Echoes one option name (lbl_1_rodata_1D538).
static void qh_optName(const char* name) {
    char buf[0x80];
    fn_1_23939C(buf, lbl_1_rodata_1D538, name);
    qh_optAppend(buf);
}

extern "C" void fn_1_2C52F4(s32 arg0, s32 arg1, s32 arg2) {
    f64 ratio;
    f64 minv;
    f32 sep;
    f32 zero;
    f32 big;

    fn_1_237358();
    memset(lbl_1_bss_673E0, 0, 0xB30);
    strcat(lbl_1_bss_673E0 + 0x680, lbl_1_rodata_1D6D0);
    fn_1_2EA86C();

    big = __float_max;
    zero = 0.0f;
    ratio = 1.0 / (f64)__float_max;
    minv = __float_min;
    if (!(ratio < minv)) {
        minv = ratio;
    }
    sep = (f32)minv;

    QI(0x4) = 1;
    QI(0x38) = -1;
    QI(0xA04) = arg2;
    QI(0x9FC) = arg0;
    QI(0xA00) = arg1;
    QI(0xA78) = -1;
    QF(0xA80) = big;
    QF(0x6C) = big;
    QF(0xB08) = big;
    QF(0xB0C) = big;
    QF(0xB10) = big;
    QF(0xA88) = zero;
    QF(0xA8C) = zero;
    QF(0x644) = zero;
    QF(0x64C) = zero;
    QF(0x650) = -big;
    QI(0x78) = 1;
    QF(0xC) = zero;
    QF(0x654) = sep;
    QF(0x8C) = big;
    QF(0x70) = big;
    QF(0x678) = big;
    QF(0x80) = zero;
    QF(0x28) = big;
    QI(0xD8) = 1;
    QF(0xAA8) = zero;
    QF(0x2C) = big;
    QF(0x84) = zero;
    QI(0x18C) = (s32)0x80000000u;
    QI(0x88) = 1;
    QF(0xABC) = zero;
    QF(0xAC0) = zero;
    QF(0x1C0) = big;
    QI(0x1BC) = -1;
    QI(0xA30) = -1;
    QI(0xA38) = -1;
    fn_1_2C050C(1, (s32)0x80000000u, 1, lbl_1_bss_673E0, 0.0f, sep);
}

extern "C" void fn_1_2C5474(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    char buf[0x100];
    s32 seed;
    s32 value;
    s32 i;
    s32 dim;
    s32 nIn;
    s32 flagA;
    s32 flagB;
    s32 r4;
    s32 optCode;
    s32 dropDim;
    s32 wantFacets;
    s32 wantMath;
    s32 wantGeomview;
    s32 hasRound;
    f32 sum;
    f32 avg;
    f32 fdim;

    QI(0x208) = arg3;
    QI(0x204) = arg0;
    QI(0x200) = arg1;
    QI(0x1FC) = arg2;
    QI(0x1F8) = arg2;
    wantFacets = 0;
    wantMath = 0;
    wantGeomview = 0;
    hasRound = 0;

    // Prelude options: pre-merge / Qxact echo, Qbbound, zero-centrum, Pgood.
    if (QU(0x98) == 0 && QU(0x74) == 0 && QU(0xAC) == 0 && QF(0xA80) > __float_max * 0.5f) {
        QI(0x7C) = 1;
        if (arg2 <= 4) {
            QI(0xAC) = 1;
            qh_optName(lbl_1_rodata_1D6D8);
        } else {
            QI(0x74) = 1;
            qh_optName(lbl_1_rodata_1D6E4);
        }
    } else if (QU(0x74) != 0) {
        QI(0x7C) = 1;
    }
    if (QU(0x1C8) != 0 && QF(0xA80) < __float_max * 0.5f && QU(0xD8) != 0) {
        fn_1_2BB1B4(QP(0xA04), lbl_1_rodata_1D6F0);
    }
    if (QF(0xA80) < __float_max * 0.5f && QU(0x30) != 0 && QU(0x190) == 0 && QU(0x194) == 0) {
        QI(0x194) = 1;
        qh_optName(lbl_1_rodata_1D75C);
    }
    if (QU(0x7C) != 0 && QU(0xA8) == 0 && QF(0x28) > __float_max * 0.5f && QF(0x80) == 0.0f) {
        QI(0x620) = 1;
        QI(0xACC) = 1;
        qh_optName(lbl_1_rodata_1D76C);
    }
    if (QF(0xA80) < __float_max * 0.5f && (f64)__float_epsilon > 2e-08 && QU(0xD8) != 0) {
        fn_1_2BB1B4(QP(0xA04), lbl_1_rodata_1D788, (f64)__float_epsilon);
    }
    if (QU(0xC0) == 0 && QU(0xC8) == 0 &&
        (QI(0x5C) != 0 || QF(0x6C) < __float_max * 0.5f || QI(0x68) != 0 || QU(0x30) != 0 ||
         (QU(0x9C) == 0 && (QI(0x4C) != 0 || QI(0x40) != 0)))) {
        QI(0xC0) = 1;
        qh_optName(lbl_1_rodata_1D80C);
    }
    if (QU(0x30) != 0 && QU(0x60) != 0 && QU(0x64) == 0) {
        QI(0x64) = 1;
        qh_optName(lbl_1_rodata_1D814);
    }
    if (QU(0x30) != 0 && QU(0x54) != 0) {
        fn_1_2BB1B4(QP(0xA04), lbl_1_rodata_1D824);
        fn_1_2ED2D0(1, 0, 0);
    }
    if (QU(0x30) == 0 && (QU(0x1D0) != 0 || QU(0x10) != 0)) {
        fn_1_2BB1B4(QP(0xA04), lbl_1_rodata_1D888);
        fn_1_2ED2D0(1, 0, 0);
    }
    if (QU(0x1D0) != 0 && QU(0x10) != 0) {
        fn_1_2BB1B4(QP(0xA04), lbl_1_rodata_1D8F4);
        fn_1_2ED2D0(1, 0, 0);
    }
    if (QU(0x194) != 0 && QU(0x30) == 0 && QU(0xD8) != 0) {
        fn_1_2BB1B4(QP(0xA04), lbl_1_rodata_1D948);
    }

    flagA = 0;
    flagB = 0;
    if (QU(0x19C) == 0 && QU(0x7C) != 0) {
        flagA = 1;
    }
    QI(0x1E4) = flagA;
    if (flagA != 0 && (QU(0x64) == 0 || QU(0x60) == 0) && QU(0x94) == 0) {
        flagB = 1;
    }
    QI(0x1F4) = flagB;
    if (QU(0x7C) != 0) {
        QI(0xA74) = 2;
    } else if (QU(0x1DC) != 0) {
        QI(0xA74) = 1;
    }
    if (QU(0x1B0) != 0 && QU(0x7C) == 0) {
        fn_1_2BB1B4(QP(0xA04), lbl_1_rodata_1D9A4);
        fn_1_2ED2D0(1, 0, 0);
    }

    // Input dimension, less the coordinates dropped by 'GDn' (0x164),
    // plus one more for a paraboloid lift ('Qbb'-style, wantFacets).
    if (QI(0x164) != 0 || (QU(0x30) != 0 && QU(0x160) != 0)) {
        QI(0x1F8) = QI(0x1F8) - QI(0x164);
        if (QU(0x30) != 0) {
            wantFacets = 1;
            QI(0x1F8) = QI(0x1F8) + 1;
        }
    }
    dim = QI(0x1F8);
    if (dim <= 1) {
        fn_1_2BB1B4(QP(0xA04), lbl_1_rodata_1D9EC, QI(0x1F8));
        fn_1_2ED2D0(1, 0, 0);
    }

    // Simplex factor: (dim - 1)! as float; its reciprocal is kept at 0x1E0.
    fdim = 1.0f;
    for (i = 2; i < dim; i++) {
        fdim *= (f32)i;
    }
    QI(0xA0C) = dim * 4;
    nIn = dim + 1;
    QI(0xA10) = dim * 4 - 4;
    QF(0x1E0) = (f32)(1.0 / (f64)fdim);
    if (dim > 6) {
        QI(0x88) = 0;
        qh_optName(lbl_1_rodata_1DA18);
    }
    if (QI(0x40) != 0) {
        nIn += 1;
    }
    if (QI(0x58) != 0) {
        fn_1_2BB1B4(QP(0xA04), lbl_1_rodata_1DA38);
        fn_1_2ED2D0(5, 0, 0);
    }
    if (QI(0x188) > 1) {
        QI(0x1B8) = QI(0x58);
        if (QI(0x58) != -1) {
            QI(0x58) = 0;
        }
    } else if (QI(0x1BC) != -1 || QF(0x1C0) < __float_max * 0.5f || QI(0x1C4) != 0) {
        r4 = 3;
        if (QI(0x58) != 0) {
            r4 = QI(0x58);
        }
        QI(0x58) = 0;
        QI(0x1B4) = r4;
    }

    // Random seed: 0 asks for a fresh one, -1 for a fixed one (both echoed).
    if (QI(0x18C) == 0 || QI(0x18C) == -1) {
        seed = fn_1_239768();
        if (QI(0x18C) == -1) {
            seed = -seed;
            fn_1_23939C(buf, lbl_1_rodata_1D538, lbl_1_rodata_1DA7C);
        } else {
            fn_1_23939C(buf, lbl_1_rodata_1D538, lbl_1_rodata_1DA8C);
        }
        fn_1_23939C(buf + strlen(buf), lbl_1_rodata_1D540, seed);
        qh_optAppend(buf);
        QI(0x18C) = seed;
    }
    seed = QI(0x18C);
    if ((u32)(QI(0x18C) + 0x80000000u) == 0) {
        seed = 1;
    } else if (QI(0x18C) < 0) {
        seed = -QI(0x18C);
    }
    // Only r3 (seed) is set in retail; the other arguments are stale there.
    fn_1_2C050C(seed, 0, 0, 0, 0.0f, 0.0f);

    // Sample 1000 random integers to check the generator's range.
    sum = 0.0f;
    for (i = 999; i >= 0; i--) {
        value = fn_1_2C0550();
        sum += (f32)value;
        if ((f32)value > 2.1474836e9f) {
            fn_1_2BB1B4(QP(0xA04), lbl_1_rodata_1DAA0, value, 2147483646.0);
            fn_1_2ED2D0(1, 0, 0);
        }
    }
    fn_1_2C050C(seed, 0, 0, 0, 0.0f, 0.0f);
    avg = sum / 1000.0f;
    if (avg < 2.1474837e8f || avg > 1.0737418e10f) {
        fn_1_2BB1B4(QP(0xA04), lbl_1_rodata_1DB14, (f64)avg, 1073741823.0, 2147483646.0);
    }
    QF(0x174) = (f32)((2.0 * (f64)QF(0x170)) / 2147483646.0);
    QF(0x178) = (f32)(1.0 - (f64)QF(0x170));

    if ((s32)(arg1 + wantFacets) < nIn) {
        fn_1_2BB1B4(QP(0xA04), lbl_1_rodata_1DBD0, arg1, nIn);
        fn_1_2ED2D0(1, 0, 0);
    }
    if (QU(0x15C) != 0) {
        if (QI(0x1F8) != 4 || QU(0x30) == 0 || QU(0x1DC) != 0 || QI(0x38) >= 0) {
            fn_1_2BB1B4(QP(0xA04), lbl_1_rodata_1DC24);
            fn_1_2ED2D0(1, 0, 0);
        }
        QI(0x38) = 3;
        QI(0x14C) = 1;
    }

    // Option words at qhT+0xDC..0x14C, scanned from the highest down.
    for (i = 0; i < 28; i++) {
        optCode = QI(0x14C - 4 * i);
        switch (optCode) {
        case 7:
            wantGeomview = 1;
            break;
        case 14:
            wantMath = 1;
            break;
        case 3:
        case 19:
            hasRound = 1;
            break;
        case 18:
            if (QU(0x54) == 0) {
                fn_1_2BB1B4(QP(0xA04), lbl_1_rodata_1DC78);
                fn_1_2ED2D0(1, 0, 0);
            }
            break;
        case 24:
            if (QU(0x54) != 0 || QU(0x1DC) != 0) {
                fn_1_2BB1B4(QP(0xA04), lbl_1_rodata_1DCD0);
                fn_1_2ED2D0(1, 0, 0);
            }
            break;
        case 4:
            if (QU(0x1DC) != 0) {
                fn_1_2BB1B4(QP(0xA04), lbl_1_rodata_1DD30);
                fn_1_2ED2D0(1, 0, 0);
            }
            break;
        case 25:
            if (QU(0x1DC) != 0) {
                fn_1_23939C(buf, lbl_1_rodata_1D538, lbl_1_rodata_1DD7C);
            } else {
                fn_1_23939C(buf, lbl_1_rodata_1D538, lbl_1_rodata_1DD88);
            }
            qh_optAppend(buf);
            break;
        default:
            break;
        }
    }
    if (hasRound != 0 && QU(0x30) != 0 && QF(0xA80) < __float_max * 0.5f && QU(0xD8) != 0) {
        fn_1_2BB1B4(QP(0xA04), lbl_1_rodata_1DD94);
    }
    if (QU(0x60) == 0 && QU(0x64) == 0 && QU(0x9C) == 0 &&
        ((QU(0xB4) != 0 && QU(0x150) != 0) || hasRound != 0)) {
        QI(0x60) = 1;
        qh_optName(lbl_1_rodata_1DE00);
    }
    if (wantMath != 0 && (QI(0x1F8) > 3 || QU(0x1DC) != 0)) {
        fn_1_2BB1B4(QP(0xA04), lbl_1_rodata_1DE0C);
        fn_1_2ED2D0(1, 0, 0);
    }
    if (wantGeomview != 0) {
        if (QI(0x1F8) > 4) {
            fn_1_2BB1B4(QP(0xA04), lbl_1_rodata_1DE84);
            fn_1_2ED2D0(1, 0, 0);
        }
        if (QU(0xCC) != 0 && (QU(0xB4) + (QU(0xB0) + QU(0xBC) + QU(0x150) + QU(0x34) + QU(0x14C)) == 0)) {
            fn_1_2BB1B4(QP(0xA04), lbl_1_rodata_1DED0);
            fn_1_2ED2D0(1, 0, 0);
        }
        if (QU(0x1DC) != 0 && (QI(0x1F8) > 3 || QI(0x38) >= 0)) {
            fn_1_2BB1B4(QP(0xA04), lbl_1_rodata_1DF08);
            fn_1_2ED2D0(1, 0, 0);
        }
        if (QI(0x1F8) == 4 && QI(0x38) == -1 && (QU(0xB4) != 0 || QU(0x150) != 0 || QU(0xB0) != 0)) {
            fn_1_2BB1B4(QP(0xA04), lbl_1_rodata_1DF50);
            QI(0xB4) = 0;
            QI(0xB0) = 0;
            QI(0x150) = 0;
        }
    }
    QI(0xB8) = QI(0x1F8);
    if (QI(0x38) >= 0) {
        if (QI(0x38) < QI(0x1F8)) {
            QI(0xB8) = QI(0x1F8) - 1;
            if (wantGeomview == 0 || QI(0x1F8) < 3) {
                fn_1_2BB1B4(QP(0xA04), lbl_1_rodata_1DFD4, QI(0x38));
            }
        } else {
            QI(0x38) = -1;
        }
    } else if (QU(0x1DC) != 0) {
        dropDim = QI(0x1F8) - 1;
        QI(0x38) = dropDim;
        QI(0xB8) = dropDim;
    }
}
