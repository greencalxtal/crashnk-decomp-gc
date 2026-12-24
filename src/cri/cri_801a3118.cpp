// CRI ADXT (ADX transfer handle): pan, info getters, stop/start/destroy/create,
// exec and stat decode (.text 0x801A3118..0x801A4C94).
// Field offsets are read from the retail asm; see FLD(). Pool: lbl_8025F3B4,
// 16 slots of 0xC0 bytes, slot "used" byte at +0x00.

#define FLD(T, p, off) (*(T*)((char*)(p) + (off)))
#define VFN(obj, off) (((void**)(*(void***)(obj)))[(off) / 4])
#define ROD_F(off) (*(const float*)(lbl_801E90B0 + (off)))
#define ROD_D(off) (*(const double*)(lbl_801E90B0 + (off)))
#define POOL_SLOT(i) (lbl_8025F3B4 + (i) * 0xC0)

extern "C" {
void fn_8019E588(const char* msg);
void fn_8019E508(const char* msg, void* buf);
void fn_8019E02C(int a, int b, void* buf, int n);
void fn_8019D7C8(void);
void fn_8019D7E8(void);
void fn_8019D5B8(int v);
void fn_8019D5C0(void* o);
void fn_8019D5CC(void* o);
void fn_8019D784(void* o);
int fn_8019D8B4(int a, int b, short* out);
int fn_8019DDC8(int a, int b, short* out);
void* LSC_Create(void* p);
unsigned int __cvt_fp2unsigned(double v);
void* memset(void* p, int c, unsigned long n);
short fn_80198510(void* h, int ch);
int fn_80198508(void* h);
short fn_80198580(void* h);
unsigned int fn_801985E0(void* h);
int fn_80198604(void* h);
int fn_8019865C(void* h);
int fn_80198680(void* h);
int fn_801986A4(void* h);
int fn_801986C8(void* h);
int fn_801986EC(void* h);
int fn_80198710(void* h);
int fn_80198734(void* h);
int fn_80198758(void* h);
void fn_8019877C(void* h, int v);
void fn_80198784(void* h, int v);
void fn_8019878C(void* h, int v);
void fn_80198794(void* h, void (*trap)(void*), void* ctx);
int fn_801987A8(void* h);
void fn_80198A40(void* h);
void fn_801991A4(void* h);
void fn_801991DC(void* h);
void fn_8019921C(void* h);
void fn_80199220(void* h, int v);
void fn_80199248(void* h, void* sj);
int fn_80199270(void* h);
void fn_8019927C(void* o);
unsigned int fn_801992D8(void* h, int n, void* chans);
void fn_801A1650(void* stm, int a, int b);
void fn_801A1CEC(void* stm, int v);
void fn_801A1D34(void* stm, void (*cb)(void*), void* ctx);
void fn_801A1E6C(void* stm);
void fn_801A1F64(void* stm);
void fn_801A2004(void* stm, int v);
int fn_801A2054(void* stm);
void fn_801A225C(void* stm);
void fn_801A23AC(void* stm, int a, int b, int c, int d);
void fn_801A2408(void* stm);
void* fn_801A270C(void* p, int size);
void fn_801A2DB0(void* self, int* a, int* b);
void fn_801A2DB4(void* self, int a, int b);
void fn_801A4C94(void* self);
void fn_801A4EBC(void* self);
void fn_801A50C8(void* self);
void fn_801A5E74(void* c, int v);
void fn_801A5E98(void* c, int v);
void fn_801A5EBC(void* c, int v);
void fn_801A5EDC(void* c, int a, int b);
void fn_801A5EFC(void* c, int v);
void fn_801A5F1C(void* c, int v);
void fn_801A5F3C(void* c, int v);
int fn_801A5F7C(void* c);
int fn_801A5F9C(void* c);
void fn_801A5FBC(void* c, int v);
void fn_801A5FDC(void* c, int v);
void fn_801A5FFC(void* o);
void* fn_801A6040(void* chans, int n, void* buf);
int fn_801A958C(void* lsc);
void fn_801A963C(void* lsc);
void fn_801A9A78(void* lsc, void* stm);
void fn_801A9A80(void* lsc);
void* fn_801AAE04(void* buf, int size, int xsize);
void fn_801AB328(int* src, int n, int* dst, int* rest);
}

extern "C" char lbl_801E90B0[];
extern "C" char lbl_801E9350[];
extern "C" char lbl_801E9378[];
extern "C" char lbl_801E93A4[];
extern "C" char lbl_801E95A0[];
extern "C" char lbl_801E95CC[];
extern "C" char lbl_801E9650[];
extern "C" char lbl_801E96B4[];
extern "C" char lbl_801E96DC[];
extern "C" char lbl_801E9704[];
extern "C" char lbl_801E972C[];
extern "C" char lbl_801E9754[];
extern "C" char lbl_801E9758[];
extern "C" char lbl_801E9784[];
extern "C" int lbl_8025F3B0;
extern "C" char lbl_8025F3B4[];
extern "C" char lbl_80264C60[];
extern "C" char lbl_80264CA0[];
extern "C" void (*lbl_80264C84)(void*);  // called with self still in r3
extern "C" int lbl_8022D428;

extern "C" {

static void adxt_stat_decinfo(void* self);
static void fn_801A49B4(void* self);

void ADXT_Stop(void* self);
void ADXT_Destroy(void* self);
int ADXT_GetStat(void* self);

void ADXT_SetOutPan(void* self, int ch, int pan) {
    short v;
    if (self == 0) {
        fn_8019E588(lbl_801E95A0);
        return;
    }
    v = fn_80198510(FLD(void*, self, 0x4), ch);
    if (v == -0x80) {
        v = 0;
    }
    FLD(short, self, 0x42 + ch * 2) = (short)(pan + v);
    if (ch < FLD(signed char, self, 0x3)) {
        fn_801A5EDC(FLD(void*, self, 0xC), ch, pan);
        return;
    }
    fn_8019E588(lbl_801E95CC);
}

int ADXT_GetNumChan(void* self) {
    if (self == 0) {
        fn_8019E588(lbl_801E9378);
        return -1;
    }
    if (FLD(signed char, self, 0x1) >= 2) {
        return fn_80198710(FLD(void*, self, 0x4));
    }
    return 0;
}

int ADXT_GetSfreq(void* self) {
    if (self == 0) {
        fn_8019E588(lbl_801E93A4);
        return -1;
    }
    if (FLD(signed char, self, 0x1) >= 2) {
        return fn_80198734(FLD(void*, self, 0x4));
    }
    return 0;
}

int ADXT_GetNumSmpl(void* self) {
    if (self == 0) {
        fn_8019E588(lbl_801E9650);
        return -1;
    }
    if (FLD(signed char, self, 0x1) >= 2) {
        return fn_801986A4(FLD(void*, self, 0x4));
    }
    return 0;
}

void fn_801A32D0(void* self, int* outa, int* outb) {
    void* g = lbl_80264C60;
    void* h;
    void* c;
    void* o18;
    int st, r25, r26, f, lb8, loc_c, s1;
    float f3, q, v, fa, fb;

    if (self == 0 || outa == 0 || outb == 0) {
        fn_8019E588(lbl_801E90B0 + 0x5D0);
        return;
    }
    h = FLD(void*, self, 0x4);
    c = FLD(void*, self, 0xC);
    o18 = FLD(void*, self, 0x18);
    st = FLD(signed char, self, 0x1);

    if (FLD(int, g, 0) == 0) {
        if (st == 3 || st == 4) {
            *outb = fn_80198734(h);
            r26 = fn_801987A8(h);
            r25 = 0;
            if (o18 != 0) {
                r25 = ((int (*)(void*, int))VFN(o18, 0x24))(o18, 1) / 2;
            }
            f = fn_801A5F9C(c);
            *outa = FLD(int, self, 0xA4) + (r26 - (f + r25));
        } else if (st == 5) {
            *outa = fn_801986A4(h);
            *outb = fn_80198734(h);
            *outa = *outa * (16 / fn_801986EC(h)) + FLD(int, self, 0xA4);
        } else {
            *outa = 0;
            *outb = 1;
        }
        *outa += FLD(int, self, 0x88);
        return;
    }

    FLD(float, g, 0x28) = ROD_F(0x264);
    if (st == 3 || st == 4) {
        if (FLD(signed char, self, 0x72) == 0) {
            *outa = (lbl_8025F3B0 - FLD(int, self, 0xA0)) * 100 + FLD(int, self, 0x9C);
        } else {
            *outa = FLD(int, self, 0x9C);
        }
        lb8 = fn_80198734(h);
        r26 = fn_801987A8(h);
        r25 = 0;
        if (o18 != 0) {
            r25 = ((int (*)(void*, int))VFN(o18, 0x24))(o18, 1) / 2;
        }
        f = fn_801A5F9C(c);
        loc_c = FLD(int, self, 0xA4) + (r26 - (f + r25));
        s1 = loc_c + FLD(int, self, 0x88);
        f3 = (float)s1 / (float)lb8;
        fa = (float)*outa;
        fb = (float)FLD(int, g, 0x2C);
        q = fa / fb;
        v = ROD_F(0x5F8) * (f3 - q);
        FLD(float, g, 0x28) = v;
        if (v > ROD_F(0x5FC) || v < ROD_F(0x600)) {
            if (lbl_8022D428 == 1) {
                int sv = FLD(int, g, 0);
                FLD(int, g, 0) = 0;
                fn_801A32D0(self, &loc_c, &lb8);
                FLD(int, g, 0) = sv;
                FLD(int, g, 8) = FLD(int, g, 8) + 1;
            }
            q = (float)FLD(int, g, 0x2C) * ((float)loc_c / (float)lb8);
            FLD(unsigned int, self, 0x9C) = __cvt_fp2unsigned(q);
            FLD(int, self, 0xA0) = lbl_8025F3B0;
        }
        *outa += FLD(int, self, 0x88);
        *outb = FLD(int, g, 0x2C);
        return;
    }
    if (st == 5) {
        loc_c = fn_801986A4(h);
        lb8 = fn_80198734(h);
        r26 = fn_801986EC(h);
        q = (float)FLD(int, g, 0x2C) * ((float)(loc_c * (16 / r26)) / (float)lb8);
        *outa = (int)q + FLD(int, self, 0x9C) + 1;
        *outa += FLD(int, self, 0x88);
        *outb = FLD(int, g, 0x2C);
        return;
    }
    *outa = 0;
    *outa += FLD(int, self, 0x88);
    *outb = FLD(int, g, 0x2C);
}

static void adxt_stop_core(void* self) {
    void* c = FLD(void*, self, 0xC);
    if (FLD(void*, self, 0x8) != 0) {
        fn_801A225C(FLD(void*, self, 0x8));
    }
    fn_8019D7E8();
    if (FLD(signed char, self, 0x2) == 4) {
        fn_801A963C(FLD(void*, self, 0x94));
        if (FLD(void*, self, 0x14) != 0) {
            void* o = FLD(void*, self, 0x14);
            ((void (*)(void*))VFN(o, 0x14))(o);
        }
    }
    fn_8019D7E8();
    fn_801A5FDC(c, 0);
    fn_801A5FBC(c, 0);
    fn_801991A4(FLD(void*, self, 0x4));
    if (FLD(signed char, self, 0x2) == 2 && FLD(void*, self, 0x14) != 0) {
        void* o = FLD(void*, self, 0x14);
        FLD(void*, self, 0x14) = 0;
        ((void (*)(void*))VFN(o, 0xC))(o);
    }
    if (FLD(void*, self, 0x74) != 0) {
        fn_8019D5C0(FLD(void*, self, 0x74));
    }
    FLD(void*, self, 0x14) = 0;
    FLD(signed char, self, 0x1) = 0;
    FLD(signed char, self, 0xA8) = 0;
    fn_8019D7C8();
    fn_8019D7C8();
}

void ADXT_Stop(void* self) {
    if (self == 0) {
        fn_8019E588(lbl_801E96B4);
        return;
    }
    adxt_stop_core(self);
}

static void adxt_start_tail(void* self, void* sj) {
    int i;
    void* h = FLD(void*, self, 0x4);
    for (i = 0; i < FLD(signed char, self, 0x3); i++) {
        void* ch = FLD(void*, self, 0x18 + i * 4);
        ((void (*)(void*))VFN(ch, 0x14))(ch);
    }
    fn_80199248(h, sj);
    FLD(void*, self, 0x14) = sj;
    fn_801991DC(h);
    FLD(signed char, self, 0x1) = 1;
    FLD(int, self, 0x4C) = 0;
    FLD(signed char, self, 0x71) = 0;
    FLD(int, self, 0x8C) = 0x7FFFFFFF;
    FLD(int, self, 0x90) = -1;
    FLD(int, self, 0x9C) = 0;
    FLD(int, self, 0xA4) = 0;
    FLD(int, self, 0xA0) = lbl_8025F3B0;
    if (FLD(void*, self, 0x74) != 0) {
        fn_8019D5CC(FLD(void*, self, 0x74));
    }
}

void ADXT_StartSj(void* self, void* sj) {
    if (self == 0 || sj == 0) {
        fn_8019E588(lbl_801E96DC);
        return;
    }
    if (self == 0) {
        fn_8019E588(lbl_801E96B4);
    } else {
        adxt_stop_core(self);
    }
    fn_8019D7E8();
    adxt_start_tail(self, sj);
    FLD(signed char, self, 0x2) = 3;
    FLD(signed char, self, 0x98) = 1;
    fn_8019D7C8();
}

void fn_801A3AEC(void* self, int a1, int a2, int a3, int a4) {
    void* stm = FLD(void*, self, 0x8);
    fn_801A1650(stm, (int)FLD(short, self, 0x3E) << 11, (int)FLD(short, self, 0x3C) << 11);
    fn_801A1CEC(stm, 0x19);
    fn_801A1D34(stm, 0, 0);
    fn_801A2004(stm, 0);
    fn_801A1E6C(stm);
    fn_801A225C(stm);
    fn_801A23AC(stm, a1, a2, a3, a4);
    fn_801A1F64(stm);
    adxt_start_tail(self, FLD(void*, self, 0x10));
}

void ADXT_Destroy(void* self) {
    if (self == 0) {
        fn_8019E588(lbl_801E9704);
        return;
    }
    if (lbl_80264C84 != 0) {
        lbl_80264C84(self);
    }
    if (FLD(signed char, self, 0x0) == 1) {
        if (self == 0) {
            fn_8019E588(lbl_801E96B4);
        } else {
            adxt_stop_core(self);
        }
    }
    if (FLD(void*, self, 0xC) != 0) {
        void* o = FLD(void*, self, 0xC);
        FLD(void*, self, 0xC) = 0;
        fn_801A5FFC(o);
    }
    if (FLD(void*, self, 0x4) != 0) {
        void* o = FLD(void*, self, 0x4);
        FLD(void*, self, 0x4) = 0;
        fn_8019927C(o);
    }
    if (FLD(void*, self, 0x8) != 0) {
        void* stm = FLD(void*, self, 0x8);
        FLD(void*, self, 0x8) = 0;
        fn_801A1D34(stm, 0, 0);
        fn_801A2408(stm);
    }
    if (FLD(void*, self, 0x94) != 0) {
        void* lsc = FLD(void*, self, 0x94);
        FLD(void*, self, 0x94) = 0;
        fn_801A9A80(lsc);
    }
    fn_8019D7E8();
    if (FLD(void*, self, 0x10) != 0) {
        void* o = FLD(void*, self, 0x10);
        FLD(void*, self, 0x10) = 0;
        ((void (*)(void*))VFN(o, 0xC))(o);
    }
    {
        int i;
        for (i = 0; i < FLD(signed char, self, 0x3); i++) {
            void* o;
            o = FLD(void*, self, 0x18 + i * 4);
            if (o != 0) {
                FLD(void*, self, 0x18 + i * 4) = 0;
                ((void (*)(void*))VFN(o, 0xC))(o);
            }
            o = FLD(void*, self, 0x78 + i * 4);
            if (o != 0) {
                FLD(void*, self, 0x78 + i * 4) = 0;
                ((void (*)(void*))VFN(o, 0xC))(o);
            }
            o = FLD(void*, self, 0x80 + i * 4);
            if (o != 0) {
                FLD(void*, self, 0x80 + i * 4) = 0;
                ((void (*)(void*))VFN(o, 0xC))(o);
            }
        }
    }
    if (FLD(void*, self, 0x74) != 0) {
        void* o = FLD(void*, self, 0x74);
        FLD(void*, self, 0x74) = 0;
        fn_8019D784(o);
    }
    memset(self, 0, 0xC0);
    FLD(signed char, self, 0x0) = 0;
    fn_8019D7C8();
}

void* ADXT_Create(int nch, int size1, int size2) {
    int n = 0;
    int r30, r29, a, f20, f24, f28, f2c, f30, f34, t, q, i;
    void* self;
    void* f10;
    void* f8;

    r30 = (size1 + 0x3F) & ~0x3F;
    r29 = size2 - (r30 - size1);
    if (nch < 0 || size1 == 0 || size2 < 0) {
        fn_8019E588(lbl_801E972C);
        return 0;
    }
    while (n < 16 && FLD(signed char, POOL_SLOT(n), 0x0) != 0) {
        n++;
    }
    if (n == 16) {
        return 0;
    }
    self = POOL_SLOT(n);
    memset(self, 0, 0xC0);
    FLD(signed char, self, 0x3) = (signed char)nch;
    a = (nch * 0x3060) << 1;
    f20 = r30 + a;
    t = r29 - a - 0x124;
    q = t / 2048;
    f24 = q << 11;
    f28 = 0x24;
    FLD(int, self, 0x20) = f20;
    FLD(int, self, 0x24) = f24;
    FLD(int, self, 0x28) = f28;
    FLD(int, self, 0xAC) = f20 + f28 + f24;
    FLD(int, self, 0x2C) = r30;
    FLD(int, self, 0x30) = 0x2000;
    FLD(int, self, 0x34) = 0x2060;
    FLD(int, self, 0x14) = 0;
    f10 = fn_801AAE04((void*)(unsigned long)FLD(int, self, 0x20), FLD(int, self, 0x24), FLD(int, self, 0x28));
    FLD(void*, self, 0x10) = f10;
    if (f10 == 0) {
        ADXT_Destroy(self);
        return 0;
    }
    f8 = fn_801A270C(f10, 0);
    FLD(void*, self, 0x8) = f8;
    if (f8 == 0) {
        ADXT_Destroy(self);
        return 0;
    }
    /* retail re-reads +0x2C/+0x30/+0x34 each pass: the channel store to
       +0x18+4i aliases +0x2C at i=5 and +0x34 at i=7 */
    for (i = 0; i < nch; i++) {
        void* ch = fn_801AAE04((void*)(unsigned long)(FLD(int, self, 0x2C) + ((FLD(int, self, 0x34) * i) << 1)),
                               FLD(int, self, 0x30) << 1,
                               (FLD(int, self, 0x34) - FLD(int, self, 0x30)) << 1);
        FLD(void*, self, 0x18 + i * 4) = ch;
        if (ch == 0) {
            ADXT_Destroy(self);
            return 0;
        }
    }
    FLD(void*, self, 0x4) = (void*)(unsigned long)fn_801992D8(f10, nch, (char*)self + 0x18);
    if (FLD(void*, self, 0x4) == 0) {
        ADXT_Destroy(self);
        return 0;
    }
    FLD(void*, self, 0xC) = fn_801A6040((char*)self + 0x18, nch, (void*)(unsigned long)(r30 + nch * 0x40C0));
    if (FLD(void*, self, 0xC) == 0) {
        ADXT_Destroy(self);
        return 0;
    }
    FLD(void*, self, 0x94) = LSC_Create(f10);
    if (FLD(void*, self, 0x94) == 0) {
        ADXT_Destroy(self);
        return 0;
    }
    fn_801A9A78(FLD(void*, self, 0x94), f8);
    FLD(int, self, 0x38) = 0x3C;
    FLD(short, self, 0x3C) = (short)(f24 / 2048);
    FLD(short, self, 0x3E) = (short)(*(const float*)lbl_801E9754 * (float)FLD(short, self, 0x3C));
    FLD(short, self, 0x40) = 0;
    for (i = 0; i < nch; i++) {
        FLD(short, self, 0x42 + i * 2) = -0x80;
    }
    FLD(short, self, 0x46) = 0;
    FLD(signed char, self, 0x6C) = 1;
    FLD(int, self, 0x54) = 0;
    FLD(int, self, 0x58) = 0;
    FLD(int, self, 0x5C) = 0;
    FLD(short, self, 0x60) = 0;
    FLD(int, self, 0x64) = 0;
    FLD(short, self, 0x68) = 0;
    FLD(short, self, 0x6A) = 0;
    FLD(signed char, self, 0x6D) = 1;
    FLD(signed char, self, 0x72) = 0;
    FLD(int, self, 0x88) = 0;
    FLD(signed char, self, 0x98) = 0;
    FLD(signed char, self, 0x0) = 1;
    return self;
}

int ADXT_GetStat(void* self) {
    if (self == 0) {
        fn_8019E588(lbl_801E9350);
        return -1;
    }
    return FLD(signed char, self, 0x1);
}

void ADXT_ExecHndl(void* self) {
    void* h;
    void* c;
    char* g2 = lbl_80264CA0;
    int st;

    if (self == 0) {
        fn_8019E588(lbl_801E9758);
        return;
    }
    h = FLD(void*, self, 0x4);
    c = FLD(void*, self, 0xC);
    st = FLD(signed char, self, 0x1);

    if (st == 3) {
        if (fn_80199270(h) == 3) {
            int n = fn_80198710(h);
            int i = 0;
            FLD(int, g2, 0x8) = n;
            while (i < n) {
                void* ch = FLD(void*, self, 0x18 + i * 4);
                int ret = ((int (*)(void*, int))VFN(ch, 0x24))(ch, 1);
                FLD(int, g2, 0x4) = ret;
                if (ret >= 0x40) {
                    break;
                }
                i++;
            }
            if (i == n) {
                fn_801A5FDC(c, 0);
                FLD(signed char, self, 0x1) = 4;
            }
        }
    } else if (st == 1) {
        adxt_stat_decinfo(self);
    } else if (st == 2) {
        int r29 = fn_801A5F9C(c);
        int r30 = fn_801A5F7C(c);
        int go = 0;
        if (r29 >= FLD(int, self, 0x48) * 2) {
            go = 1;
        } else if (r30 <= fn_801986C8(h)) {
            go = 1;
        } else if (fn_80199270(h) == 3) {
            go = 1;
        }
        if (go) {
            if (FLD(signed char, self, 0x70) == 0) {
                if (FLD(signed char, self, 0x72) == 0) {
                    fn_801A5FBC(c, 1);
                    FLD(int, self, 0x9C) = 0;
                    FLD(int, self, 0xA0) = lbl_8025F3B0;
                }
                FLD(signed char, self, 0x1) = 3;
            }
            FLD(signed char, self, 0x71) = 1;
        }
        if (fn_80199270(h) == 3) {
            int n = ADXT_GetNumChan(self);
            int i;
            int size = (FLD(int, self, 0x48) * n) << 1;
            for (i = 0; i < n; i++) {
                void* ch = FLD(void*, self, 0x18 + i * 4);
                int t8[2];
                ((void (*)(void*, int, int, int*))VFN(ch, 0x18))(ch, 0, size, t8);
                memset((void*)(unsigned long)t8[0], 0, (unsigned long)t8[1]);
                ((void (*)(void*, int, int*))VFN(ch, 0x20))(ch, 1, t8);
            }
        }
    } else if (st == 4) {
        FLD(int, g2, 0x0) = fn_801A5F9C(c);
        if (fn_801A5F9C(c) <= 0) {
            fn_801A5FBC(c, 0);
            FLD(signed char, self, 0x1) = 5;
        }
    }

    if (FLD(void*, self, 0x8) != 0 && ADXT_GetStat(self) != 0) {
        int k = FLD(signed char, self, 0x2);
        if (k == 2) {
            fn_8019921C(h);
        } else if (k >= 0 && k < 2) {
            if (fn_801A2054(FLD(void*, self, 0x8)) == 3) {
                fn_8019921C(h);
            }
        }
    }
    if (FLD(void*, self, 0x8) != 0) {
        if (fn_801A2054(FLD(void*, self, 0x8)) == 4) {
            FLD(short, self, 0x60) = -1;
            FLD(signed char, self, 0x1) = 6;
        }
    }
    if (FLD(void*, self, 0x94) != 0) {
        if (fn_801A958C(FLD(void*, self, 0x94)) == 3) {
            FLD(short, self, 0x60) = -1;
            FLD(signed char, self, 0x1) = 6;
        }
    }
}

static void adxt_stat_decinfo(void* self) {
    void* h = FLD(void*, self, 0x4);
    int t8 = 0;
    int t12 = 0;
    int k = FLD(signed char, self, 0x2);
    void* stm = FLD(void*, self, 0x8);

    if ((k == 0 || k == 1) && FLD(signed char, self, 0xA8) == 1) {
        if (fn_801A2054(stm) == 2) {
            return;
        }
        if (FLD(void*, self, 0x10) != 0) {
            void* o = FLD(void*, self, 0x10);
            ((void (*)(void*))VFN(o, 0x14))(o);
        }
        fn_801A3AEC(self, FLD(int, self, 0xB0), FLD(int, self, 0xB4), FLD(int, self, 0xB8), FLD(int, self, 0xBC));
        FLD(signed char, self, 0xA8) = 0;
    }

    if (fn_80199270(h) != 2) {
        return;
    }
    if (fn_80198710(h) > (int)FLD(signed char, self, 0x3)) {
        char buf[0x10];
        fn_8019E02C(fn_80198710(h), FLD(signed char, self, 0x3), buf, 0x10);
        fn_8019E508(lbl_801E9784, buf);
        ADXT_Stop(self);
        return;
    }
    {
        int r28 = fn_80198734(h);
        int r29 = fn_80198680(h);
        int r;
        int r4v;
        int f48;
        int t;
        t = (r28 / FLD(int, self, 0x38)) * 3;
        if (r29 > 0) {
            f48 = t;
        } else {
            f48 = t / 2;
        }
        r = fn_801986C8(h);
        r4v = r << 1;
        f48 = ((f48 + r4v) / r4v) * r4v;
        FLD(int, self, 0x48) = f48;
        fn_80199220(h, f48);

        if (r29 > 0) {
            if (k != 2) {
                unsigned int x = fn_801985E0(h);
                unsigned int s = x >> 31;
                unsigned int a = (x << 21) - s;
                unsigned int f50u = 0x800u - (((a << 11) | (a >> 21)) + s);
                int r4c;
                int f50;
                unsigned int a2;
                unsigned int s2;
                r4c = ((int)(x + 0x7FF)) / 2048;
                FLD(int, self, 0x8C) = r4c;
                FLD(int, self, 0x50) = (int)f50u;
                a2 = (f50u << 21) - (f50u >> 31);
                s2 = f50u >> 31;
                f50 = (int)(((a2 << 11) | (a2 >> 21)) + s2);
                FLD(int, self, 0x50) = f50;
                fn_801A1CEC(stm, r4c);
                fn_801A1D34(stm, fn_801A4EBC, self);
            } else {
                FLD(int, self, 0x50) = 0;
            }
            fn_80198604(h);
            {
                int f90 = fn_8019865C(h);
                FLD(int, self, 0x90) = f90;
                fn_8019878C(h, f90);
            }
            fn_8019877C(h, 0);
            fn_80198784(h, 0);
            fn_80198794(h, fn_801A50C8, self);
        } else {
            if (stm != 0) {
                fn_801A1CEC(stm, 0x7FFFFFFF);
            }
            fn_8019878C(h, fn_801986A4(h));
            fn_8019877C(h, 0);
            fn_80198784(h, 0);
            fn_80198794(h, fn_801A49B4, self);
        }
    }

    {
        int r29 = fn_80198734(h);
        int r28 = fn_80198710(h);
        int r27 = fn_801986A4(h);
        int r0v = fn_801986EC(h);
        void* c = FLD(void*, self, 0xC);
        fn_801A5EBC(c, r0v);
        fn_801A5F1C(c, r29);
        fn_801A5F3C(c, r28);
        fn_801A5E98(c, r27);
        fn_801A5EFC(c, (int)FLD(short, self, 0x40) + (int)fn_80198580(h));
        fn_801A2DB0(self, &t12, &t8);
        if (t12 != 0 || t8 != 0) {
            fn_801A2DB4(self, t12, t8);
        }
        fn_801A4C94(self);
        if (FLD(void*, self, 0x74) != 0) {
            fn_8019D5B8(r29);
        }
        if (fn_80198758(h) == 2) {
            fn_801A5E74(c, fn_80198508(h));
        }
        fn_801A5FDC(c, 1);
        FLD(signed char, self, 0x1) = 2;
    }
}

static void vt_call_int_ptr(void* o, int off, int a, void* p) {
    ((void (*)(void*, int, void*))VFN(o, off))(o, a, p);
}

static void fn_801A49B4(void* self) {
    void* h;
    void* o;
    int a24[2];
    int a14[2];
    short sa = 0;
    short sb = 0;
    int tc = 0;
    int t1c = 0;
    int a;
    int b;
    int s;
    int ret;

    if (FLD(signed char, self, 0x98) == 0) {
        return;
    }
    h = FLD(void*, self, 0x4);
    o = FLD(void*, self, 0x14);
    ((void (*)(void*, int, int, int*))VFN(o, 0x18))(o, 1, 0x7FFFFFFF, a24);
    ((void (*)(void*, int, int, int*))VFN(o, 0x18))(o, 1, 0x7FFFFFFF, a14);
    ret = fn_8019D8B4(a24[0], a24[1], &sa);
    if (ret == 0) {
        s = sa;
        a = fn_8019DDC8(a24[0] + s, a24[1] - s, &sa);
        if (a == 0) {
            b = -1;
        } else {
            b = fn_8019DDC8(a14[0], a14[1], &sb);
        }
        s += sa;
        if (a != 0 && b != 0) {
            vt_call_int_ptr(o, 0x1C, 1, a14);
            vt_call_int_ptr(o, 0x1C, 1, a24);
            FLD(signed char, self, 0x98) = 0;
            return;
        }
        if (a == 0) {
            vt_call_int_ptr(o, 0x1C, 1, a14);
            fn_801AB328(a24, s, a24, &t1c);
            vt_call_int_ptr(o, 0x20, 0, a24);
            vt_call_int_ptr(o, 0x1C, 1, &t1c);
        } else {
            vt_call_int_ptr(o, 0x20, 0, a24);
            fn_801AB328(a14, sb, a14, &tc);
            vt_call_int_ptr(o, 0x20, 0, a14);
            vt_call_int_ptr(o, 0x1C, 1, &tc);
        }
        FLD(int, self, 0xA4) += fn_801987A8(h);
        fn_801991A4(h);
        fn_801991DC(h);
        fn_80198A40(h);
        if (fn_80199270(h) == 2) {
            fn_80199220(h, FLD(int, self, 0x48));
            fn_8019878C(h, fn_801986A4(h));
            fn_8019877C(h, 0);
            fn_80198784(h, 0);
        } else {
            FLD(signed char, self, 0x98) = 0;
        }
    } else {
        FLD(signed char, self, 0x98) = 0;
        vt_call_int_ptr(o, 0x1C, 1, a14);
        vt_call_int_ptr(o, 0x1C, 1, a24);
    }
}

}
