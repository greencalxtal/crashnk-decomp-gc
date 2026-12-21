// CRI MPS demuxer pool and table setup (.text 0x801B1C04..0x801B2968): handle
// pool (0xC0-byte entries, state word 1 = free, 2 = in use), error callback,
// zigzag/scan tables and the per-picture context initialisers. Flags:
// cflags_engine in configure.py (GC/2.7).
//
// Contexts are reached by fixed byte offsets (layout not recovered).

extern "C" {
extern const char lbl_801EB8A8[];
extern const unsigned char lbl_801EB8E0[];
extern const double lbl_801EB9A0;
extern unsigned char lbl_8027DD98[0x40];
extern unsigned char lbl_8027DDD8[0x40];
extern int lbl_8027F8CC, lbl_8027F8D0, lbl_8027F8D4, lbl_8027F8D8,
    lbl_8027F8DC, lbl_8027F8E0;

void fn_801DE318(void* dst, int val, int words);
void fn_801DE254(void* dst, const void* src, int words);
void fn_801AFF9C(const unsigned char* in, unsigned char* out);
void fn_801B008C(void* p);
void fn_801B0438(void* p);
void fn_801B1878();
void fn_801B1BFC();
void fn_801B187C();
void fn_801B1C00();
void* memcpy(void*, const void*, unsigned);
}

struct Pool {
    void (*cb)(void*);
    void* cbArg;
    int err;
    int count;
    struct Ent { int state; int rest[0x2F]; } ent[1];  // 0xC0 bytes each, at +0x10
};

struct Ctx {
    int state;
    void (*cb)(void*);
    void* cbArg;
    int err;
};

extern "C" {
extern void* lbl_8027DD88;
extern const char* lbl_8027DD8C;
extern Pool* lbl_8027DD90;
}

static inline int invalid(Ctx* c) {
    lbl_8027DD88 = c;
    if (c == 0) return -1;
    if (c->state == 1) return -1;
    return 0;
}

static inline void raise(int code) {
    Pool* g = lbl_8027DD90;
    g->err = code;
    if (g->cb) g->cb(g->cbArg);
}

extern "C" {

int fn_801B1C04(Ctx* c) {
    if (invalid(c)) {
        raise(0xFF020103);
        return 0xFF020103;
    }
    c->state = 1;
    return 0;
}

int* fn_801B1C9C() {
    Pool* g = lbl_8027DD90;
    int n = g->count;
    int* e = (int*)g->ent;
    int i;
    for (i = 0; i < n; i++, e += 0x30)
        if (e[0] == 1) goto found;
    return 0;
found:
    fn_801DE318(e, 0, 0x30);
    e[0] = 2;
    e[1] = 0;
    e[2] = 0;
    e[3] = 0;
    e[4] = 2;
    for (i = 5; i < 0x30; i++) e[i] = -1;
    return e;
}

int fn_801B1DEC(Ctx* c) {
    lbl_8027DD88 = c;
    if (c == 0) return -1;
    return c->state == 1 ? -1 : 0;
}

int fn_801B1E1C(Ctx* c, void (*cb)(void*), void* arg) {
    if (c == 0) {
        lbl_8027DD90->cb = cb;
        lbl_8027DD90->cbArg = arg;
    } else {
        if (invalid(c)) {
            raise(0xFF020101);
            return 0xFF020101;
        }
        c->cb = cb;
        c->cbArg = arg;
    }
    return 0;
}

int fn_801B1ED0(Ctx* c, int code) {
    if (c == 0) {
        Pool* g = lbl_8027DD90;
        g->err = code;
        if (code && g->cb) g->cb(g->cbArg);
    } else {
        c->err = code;
        if (code && c->cb) c->cb(c->cbArg);
    }
    return code;
}

// destroy every live entry
void fn_801B1F5C() {
    Pool* g = lbl_8027DD90;
    int n = g->count;
    int* e = (int*)g->ent;
    int i;
    for (i = 0; i < n; i++, e += 0x30) {
        if (e[0] != 1) fn_801B1C04((Ctx*)e);
    }
    fn_801B1878();
    fn_801B1BFC();
}

int fn_801B2040(int n, void* buf) {
    lbl_8027DD8C = lbl_801EB8A8;
    lbl_8027DD90 = (Pool*)buf;
    fn_801DE318(buf, 0, ((n - 1) * 0xC0 + 0xD0) >> 2);
    lbl_8027DD90->cb = 0;
    lbl_8027DD90->cbArg = 0;
    lbl_8027DD90->err = 0;
    lbl_8027DD90->count = n;
    Pool::Ent* e = lbl_8027DD90->ent;
    for (int i = 0; i < n; i++) e[i].state = 1;
    fn_801B187C();
    fn_801B1C00();
    return 0;
}

#define F(o) (*(int*)((char*)ctx + (o)))
#define CB(o) (*(int (**)(void*, void*))((char*)ctx + (o)))

// scan tables and constants
void fn_801B2160(char* ctx) {
    unsigned char idx[0x40];
    unsigned char out[0x40];
    int i;
    for (i = 0; i < 0x40; i++) idx[i] = i;
    fn_801AFF9C(idx, out);
    for (i = 0; i < 0x40; i++) {
        lbl_8027DDD8[i] = out[(signed char)lbl_801EB8E0[0x20 + i]];
        lbl_8027DD98[(signed char)out[i]] = lbl_801EB8E0[0x60 + i];
    }
    if (ctx + 0x20) fn_801DE254(ctx + 0x20, lbl_8027DDD8, 0x10);
    if (ctx) fn_801DE254(ctx, lbl_801EB8E0, 8);
    memcpy(ctx + 0x160, lbl_801EB8E0 + 0xA0, 0x20);
    F(0x180) = lbl_8027F8CC - 0x10;
    F(0x184) = 0x15;
    F(0x188) = lbl_8027F8D0 - 0x20;
    F(0x18C) = 0x13;
    F(0x190) = lbl_8027F8D4 - 0x20;
    F(0x194) = 0x12;
    F(0x198) = lbl_8027F8D8 - 0x20;
    F(0x19C) = 0x11;
    F(0x1A0) = lbl_8027F8DC - 0x20;
    F(0x1A4) = 0x10;
    F(0x1A8) = lbl_8027F8E0 - 0x20;
    F(0x1AC) = 0xF;
}

// six block decodes: block i uses the 0x100-byte buffer at 0x640 + 0x100 * i
int fn_801B2468(char* ctx) {
    char* arg = ctx + 0x44;
    unsigned char* res = (unsigned char*)ctx + 0x78;
    int i;
    int bits;
    F(0x68) = F(0x2BC);
    F(0x64) = (int)(ctx + 0xC80);
    F(0x74) = 1;
    bits = F(0x314) << 2;
    F(0xA0) = bits;
    for (i = 0; i < 6; i++) {
        if (bits < 0) {
            F(0x60) = (int)(ctx + i * 0x100 + 0x640);
            res[i] = CB(0x12EC)(ctx, arg);
        }
        bits <<= 1;
    }
    fn_801B008C(res);
    return 0;
}

int fn_801B2514(char* ctx) {
    char* arg = ctx + 0x44;
    unsigned char* res = (unsigned char*)ctx + 0x78;
    double* d = (double*)(ctx + 0x640);
    int i;
    for (i = 0; i < 192; i++) d[i] = lbl_801EB9A0;
    F(0x68) = F(0x2BC);
    F(0x64) = (int)(ctx + 0xC40);
    F(0x74) = 0;
    F(0x70) = F(0x12F8);
    F(0x6C) = (int)(ctx + 0x318);
    F(0x60) = (int)(ctx + 0x640);
    res[0] = CB(0x12E8)(ctx, arg);
    F(0x60) = (int)(ctx + 0x740);
    res[1] = CB(0x12E8)(ctx, arg);
    F(0x60) = (int)(ctx + 0x840);
    res[2] = CB(0x12E8)(ctx, arg);
    F(0x60) = (int)(ctx + 0x940);
    res[3] = CB(0x12E8)(ctx, arg);
    F(0x70) = F(0x12FC);
    F(0x6C) = (int)(ctx + 0x31C);
    F(0x60) = (int)(ctx + 0xA40);
    res[4] = CB(0x12E8)(ctx, arg);
    F(0x6C) = (int)(ctx + 0x320);
    F(0x60) = (int)(ctx + 0xB40);
    res[5] = CB(0x12E8)(ctx, arg);
    fn_801B0438(res);
    return 0;
}

}
