// cri unit .text 0x801DE318-0x801DEDF4: word fill, rounding and 64-bit
// divide helpers, timebase and GQR access, and the Sofdec player state
// functions (mwPlyRelCurFrm, mwl_convPtypeFromSFD, fn_801DE9E8).
// Player fields are reached at their retail byte offsets (I32AT/U8AT), so the
// code does not depend on the struct layout of the CRI work area.

#pragma optimize_for_size off

#define I32AT(base, off) (*(int*)((char*)(base) + (off)))
#define PTRAT(base, off) (*(void**)((char*)(base) + (off)))
#define P2I(x) ((int)(unsigned long)(x))

extern "C" {
void* memset(void*, int, unsigned long);
void* memcpy(void*, const void*, unsigned long);
long long __div2i(long long a, long long b);
double floor(double x);
void fn_801DF184(const char* fmt, ...);
int fn_801E2BCC(void);
void MWSFCRE_SetSupplySj(void*);
int fn_801CE3F4(int);
void* fn_801DDFFC(int a, int b);
int fn_801DDD9C(void* p, int* flag);
int fn_801DDCAC(void* p, unsigned char c, int* out);
int fn_801DC418(void* p, unsigned char c, int* out);
void fn_801DDFD0(void* e);
int fn_801DD0D8(void* p, int* out);
int fn_801E3D28(void* self);
void* mwPlyGetSfdHn(void* self);
void fn_801D6288(void* sfd, int v);
void fn_801D62FC(void* sfd, void* out);
int fn_801D567C(void* sfd);
int fn_801D8510(int a, void* b, void* c);
int fn_801D8E18(int a, void* out);
void fn_801DFB00(void* self, int v);
void fn_801DF65C(void* self, int a, int b);
void fn_801DF80C(void* self);
int fn_801DF638(void* self);
void fn_801DFADC(void* self, int v);
int fn_801DF614(void* self);
void fn_801AEAB4(void* p, int n, void* a, void* b);
void fn_801D577C(int a, int b, int c, void* out);
void fn_801E3178(void* self, int v);
void fn_801E2EB4(void* self);
void fn_801A96F8(int h);
void fn_801A94E8(int h);
int fn_801A958C(void* self);
void fn_801A963C(int h);
int fn_801A9A48(int h, int v);
void fn_801A946C(int h, int v);
}

extern const double lbl_801EC348;        // rounding bias for fn_801DE3EC
extern const char lbl_801EC358[];
extern const char lbl_801EC3C0[];
extern const char lbl_801EC448[];
extern const char lbl_801EC470[];
extern unsigned int lbl_80294750[2];     // 64-bit timebase cache
extern int lbl_80294748[4];              // id, flag, value words

#if defined(__MWERKS__)
static unsigned int cri_tbu(void) {
    register unsigned int r = 0;
    asm { mfspr r, 269 }
    return r;
}
static unsigned int cri_tbl(void) {
    register unsigned int r = 0;
    asm { mfspr r, 268 }
    return r;
}
#endif

// fill n words at base with v, backwards from the end
extern "C" void fn_801DE318(unsigned int* base, unsigned int v, unsigned int n) {
    unsigned int* e = base + n;
    while (n--) {
        *--e = v;
    }
}

// (a * b) / c as a signed 64-bit divide, low word; c == 0 saturates by sign
extern "C" int fn_801DE390(int a, int b, int c) {
    if (c == 0) {
        return ((a ^ b) < 0) ? (int)0x80000000 : 0x7FFFFFFF;
    }
    return (int)__div2i((long long)a * (long long)b, (long long)c);
}

// round((a * b) / c) through doubles; c == 0 saturates as fn_801DE390
extern "C" int fn_801DE3EC(int a, int b, int c) {
    double q;
    if (c == 0) {
        return ((a ^ b) < 0) ? (int)0x80000000 : 0x7FFFFFFF;
    }
    q = ((double)a * (double)b) / (double)c;
    return (int)floor(lbl_801EC348 + q);
}

// the 64-bit word pair at lbl_80294750
extern "C" unsigned long long fn_801DE494(void) {
    return ((unsigned long long)lbl_80294750[0] << 32) | lbl_80294750[1];
}

// returns 0 while the cached word pair is (0, 1); otherwise a consistent
// timebase read (TBU, TBL), retried if TBU changed in between
extern "C" unsigned long long fn_801DE4A8(void) {
    unsigned int hi;
    unsigned int lo;
    unsigned int hi2;
    if (lbl_80294750[0] == 0 && lbl_80294750[1] == 1) {
        return 0;
    }
#if defined(__MWERKS__)
    do {
        hi = cri_tbu();
        lo = cri_tbl();
        hi2 = cri_tbu();
    } while (hi2 != hi);
#else
    hi = 0;   // shortcut: host builds have no timebase, reads 0
    lo = 0;
    hi2 = 0;
#endif
    return ((unsigned long long)hi << 32) | lo;
}

// latch the id and flag words; the value word is the bus clock / 4, or 1 for -1
extern "C" void fn_801DE4F4(int id) {
    if (lbl_80294748[1] != 0 && lbl_80294748[0] == id) {
        return;
    }
    lbl_80294748[1] = 1;
    lbl_80294748[0] = id;
    lbl_80294748[2] = 0;
    if (id == -1) {
        lbl_80294748[3] = 1;
    } else {
        lbl_80294748[3] = (int)(*(unsigned int*)0x800000F8 >> 2);
    }
}

// load the six GQR words (offsets 0x8..0x1C) into GQR2..GQR7
extern "C" void fn_801DE554(unsigned int* p) {
#if defined(__MWERKS__)
    register unsigned int r;
    r = p[2];
    asm { mtspr 914, r }
    r = p[3];
    asm { mtspr 915, r }
    r = p[4];
    asm { mtspr 916, r }
    r = p[5];
    asm { mtspr 917, r }
    r = p[6];
    asm { mtspr 918, r }
    r = p[7];
    asm { mtspr 919, r }
#else
    (void)p;   // shortcut: host builds have no GQR registers
#endif
}

// store GQR2..GQR7 into the six words at offsets 0x8..0x1C
extern "C" void fn_801DE588(unsigned int* p) {
#if defined(__MWERKS__)
    register unsigned int r = 0;
    asm { mfspr r, 914 }
    p[2] = r;
    asm { mfspr r, 915 }
    p[3] = r;
    asm { mfspr r, 916 }
    p[4] = r;
    asm { mfspr r, 917 }
    p[5] = r;
    asm { mfspr r, 918 }
    p[6] = r;
    asm { mfspr r, 919 }
    p[7] = r;
#else
    (void)p;   // shortcut: host builds have no GQR registers
#endif
}

// size >= 0x800 and base != 0: try the two 0x800 slots, keep the first one
// whose record reads back as valid; out[7] is -1 unless that record gives a value
extern "C" void fn_801DE5BC(unsigned char* base, unsigned int size, int* out) {
    int r30;
    out[7] = -1;
    if (size < 0x800 || base == 0) {
        return;
    }
    for (r30 = 2; r30 <= 3; r30++) {
        unsigned int off = (unsigned int)(r30 - 1) << 11;
        void* m = fn_801DDFFC(P2I(base + off), (int)(size - off));
        int flag = 0;
        int val = 0;
        int ok;
        if (m == 0) {
            continue;
        }
        ok = fn_801DDD9C(m, &flag);
        if (ok == 0 || flag == 0) {
            fn_801DDFD0(m);
            continue;
        }
        ok = fn_801DD0D8(m, &val);
        out[7] = (ok != 0) ? val : -1;
        fn_801DDFD0(m);
        break;
    }
}

// clear the play state of an SFD handle and bump its frame counter
extern "C" void mwPlyRelCurFrm(void* self) {
    int r31;
    int r30;
    int r29;
    void* sfd;
    if (fn_801E3D28(self) == 0) {
        fn_801DF184(lbl_801EC3C0);
        return;
    }
    r31 = I32AT(self, 0x78);
    r30 = I32AT(self, 0x7c);
    r29 = I32AT(self, 0x80);
    sfd = mwPlyGetSfdHn(self);
    if (r30 > r29) {
        fn_801D6288(sfd, r31);
        I32AT(self, 0x80) = I32AT(self, 0x80) + 1;
        I32AT(self, 0x7c) = I32AT(self, 0x80);
    }
}

// fetch a record and store it as six words (the last two shorts repeat the
// 0x14 field, as in retail)
extern "C" void fn_801DE724(int a, int b, int c, int* out) {
    struct {
        int w8;
        int wc;
        int w10;
        short h14;
        short h16;
    } buf;
    fn_801D577C(a, b, c, &buf);
    out[0] = buf.w10;
    out[1] = buf.w8;
    out[2] = buf.wc;
    out[3] = buf.h16;
    out[4] = buf.h14;
    out[5] = buf.h14;
}

// clear the two words at 0xB4 and 0xB8, then reset with flag 0
extern "C" void fn_801DE784(void* self) {
    I32AT(self, 0xb4) = 0;
    I32AT(self, 0xb8) = 0;
    fn_801DFB00(self, 0);
}

// convert the SFD info at src into the playback record out
extern "C" void mwl_convPtypeFromSFD(void* self, void* src, void* outv) {
    int* out = (int*)outv;
    int r14 = I32AT(self, 0x40);
    int v = I32AT(src, 0x1c);
    int r26 = I32AT(src, 0x20);
    int r31;
    int r30;
    int r25 = I32AT(src, 0x00);
    int r24 = I32AT(src, 0x04);
    int r23 = I32AT(src, 0x08);
    int r22 = I32AT(src, 0x0c);
    int v2 = I32AT(src, 0x10);
    int l10 = I32AT(src, 0x24);
    int l0c = I32AT(src, 0x28);
    int r21 = I32AT(src, 0x34);
    int r20 = I32AT(src, 0x18);
    int r19 = I32AT(src, 0x30);
    int r18 = I32AT(src, 0x2c);
    int r29;
    long long div;
    long long q;
    unsigned int r16;
    int r15;
    void* ptr38;
    int l8 = 0;

    r31 = (v == 2) ? 2 : (v == 1) ? 1 : 3;
    if (v2 == 3) {
        r30 = 3;
    } else if (v2 == 1) {
        r30 = 1;
    } else if (v2 == 2) {
        r30 = 2;
    } else if (v2 == 4) {
        r30 = 4;
    } else {
        fn_801DF184(lbl_801EC448);
        r30 = 1;
    }

    if (fn_801D8E18(r14, &l8) != 0) {
        fn_801DF184(lbl_801EC470);
    }
    r29 = l8;

    div = (long long)r20 * 1000;
    q = __div2i((long long)r21 * (long long)r29, div);
    out[0] = r26;
    out[1] = r31;
    out[2] = r25;
    out[3] = r24;
    out[4] = r23;
    out[5] = r22;
    out[6] = r30;
    out[7] = r29;
    out[8] = (int)q;
    out[9] = r21;
    out[10] = r20;
    out[11] = r18;
    q = __div2i((long long)r29 * (long long)r19, div);
    out[12] = (int)q;
    out[13] = r19;
    out[14] = l10;
    out[15] = l0c;

    ptr38 = PTRAT(src, 0x38);
    r14 = I32AT(self, 0xd4);
    r16 = (unsigned int)I32AT(ptr38, 0);
    r15 = I32AT(ptr38, 4);
    if (fn_801E2BCC() == 1 && (unsigned int)r14 != (unsigned int)(P2I(self) + 0xbc)) {
        if (r16 != 0 && r15 > 4) {
            r16 += 4;
            r15 -= 4;
        }
        out[16] = (int)r16;
        out[17] = r15;
    } else {
        out[16] = 0;
        out[17] = 0;
    }
}

// first player state of an SFD: fetch frames and link the stream
extern "C" void fn_801DE9E8(void* self, int* out) {
    char* f24 = 0;
    int l20 = 0;
    int l1c = 0;
    int r26;
    int r28;
    void* sfd;
    if (fn_801E3D28(self) == 0) {
        fn_801DF184(lbl_801EC358 + 0x138);
        out[0] = 0;
        return;
    }
    sfd = mwPlyGetSfdHn(self);
    fn_801D62FC(sfd, &f24);
    if (f24 != 0 && I32AT(self, 0x54) == 0) {
        r26 = I32AT(self, 0x1c);
        r28 = 0;
        while (r28 < r26) {
            int ok;
            if (fn_801E3D28(self) == 0) {
                fn_801DF184(lbl_801EC358 + 0x34);
                ok = 0;
            } else {
                ok = fn_801D567C(mwPlyGetSfdHn(self));
            }
            if (ok != 1) {
                break;
            }
            fn_801D6288(sfd, P2I(f24));
            I32AT(self, 0x84) = I32AT(self, 0x84) + 1;
            fn_801D62FC(sfd, &f24);
            r28++;
        }
    }

    if (f24 == 0) {
        out[0] = 0;
        return;
    }

    if (I32AT(self, 0xb4) != 1) {
        I32AT(self, 0xb8) = 0;
        I32AT(self, 0xb4) = 1;
        if (fn_801D8510(I32AT(self, 0x40), &l20, &l1c) == 0 &&
            (unsigned int)l1c >= 0x800 && l20 != 0) {
            int l8 = 0;
            int lc = 0;
            int l10 = 0;
            void* e = fn_801DDFFC(l20, l1c);
            if (e != 0) {
                if (fn_801DDD9C(e, &l8) != 0 && l8 != 0 &&
                    fn_801DDCAC(e, 0xe0, &lc) != 0 && lc != 0 &&
                    fn_801DC418(e, 0xe0, &l10) != 0) {
                    if (l10 == 3) {
                        I32AT(self, 0xb8) = 1;
                        fn_801DFB00(self, 1);
                    } else {
                        fn_801DFB00(self, 0);
                    }
                }
                fn_801DDFD0(e);
            }
        }
    }

    I32AT(self, 0x7c) = I32AT(self, 0x7c) + 1;
    I32AT(self, 0x78) = P2I(f24);
    I32AT(self, 0x88) = I32AT(f24, 0x3c);
    I32AT(self, 0x8c) = I32AT(f24, 0x40);
    I32AT(self, 0x90) = I32AT(f24, 0x44);
    I32AT(self, 0x94) = I32AT(f24, 0x48);
    I32AT(self, 0x98) = I32AT(f24, 0x4c);
    I32AT(self, 0x9c) = I32AT(f24, 0x50);
    I32AT(self, 0xa0) = I32AT(f24, 0x54);
    I32AT(self, 0xa4) = 0;
    mwl_convPtypeFromSFD(self, f24, out);

    {
        char* p38 = (char*)PTRAT(f24, 0x38);
        int r27 = I32AT(p38, 0);
        int r28b = I32AT(p38, 4);
        if (fn_801E2BCC() == 1 && I32AT(self, 0xd8) != 0) {
            void* l14 = 0;
            int l18 = 0;
            if (r27 != 0 && r28b > 4) {
                fn_801AEAB4((char*)r27 + 4, r28b - 4, &l14, &l18);
            } else {
                l14 = 0;
                l18 = 0;
            }
            if (l14 != 0 && l18 > 0) {
                if (l18 > I32AT(self, 0xdc)) {
                    l18 = I32AT(self, 0xdc);
                }
                memset(PTRAT(self, 0xd8), 0, (unsigned long)I32AT(self, 0xdc));
                memcpy(PTRAT(self, 0xd8), l14, (unsigned long)l18);
                PTRAT(self, 0xe0) = PTRAT(self, 0xd8);
                I32AT(self, 0xe4) = l18;
            } else {
                I32AT(self, 0xe0) = 0;
                I32AT(self, 0xe4) = 0;
            }
            fn_801DF65C(self, I32AT(self, 0xe0), I32AT(self, 0xe4));
        }
    }

    if (I32AT(self, 0xfc) < out[11]) {
        fn_801DF80C(self);
    }
    I32AT(self, 0xfc) = out[11];
    if (I32AT(self, 0xe0) != 0) {
        if (fn_801DF638(self) == 1) {
            fn_801DFADC(self, 1);
        } else {
            fn_801DFADC(self, 0);
        }
    }

    {
        int r27b = 0;
        int kind = I32AT(f24, 0x3c);
        if (kind == 3) {
            if (I32AT(f24, 0x44) == 0) {
                r27b = 2;
            }
        } else if (kind == 1 || kind == 2) {
            r27b = 2;
        } else {
            fn_801DF184(lbl_801EC358 + 0xbc);
        }
        if (fn_801E2BCC() == 1 && fn_801DF614(self) == 1) {
            r27b = 2;
        }
        out[18] = r27b;
    }
}
