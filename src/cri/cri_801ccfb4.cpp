// CRI stream slots (DOL .text 0x801CCFB4..0x801CE128). `self` is the slot
// table: 0x74-byte slots (SLOT), the per-slot fields sit at 0x1140..0x1178
// with the stream object (Sj*) at 0x1154. Lock/unlock are fn_801CFAE4 /
// fn_801CFAC4 (forward to the CRI critical section). fn_801CFBFC reports an
// error code and returns it. Vtable slots 0x18/0x1C/0x20/0x24 are called with
// (obj, mode, ...) exactly as the retail code does.

struct Sj;
struct SjIf {
    void* pad[3];
    void (*Destroy)(Sj* sj);                          // +0x0C
    void* m10;
    void* m14;
    void (*m18)(Sj* sj, int mode, int v, int* out);   // +0x18
    void (*m1c)(Sj* sj, int mode, int* out);          // +0x1C
    void (*m20)(Sj* sj, int mode, int* out);          // +0x20
    int (*m24)(Sj* sj, int mode);                     // +0x24
};
struct Sj {
    SjIf* vtbl;
};

#define SLOT(self, i) ((char*)(self) + (i) * 0x74)
#define FI(p, off) (*(int*)((char*)(p) + (off)))
#define FP(p, off) (*(void**)((char*)(p) + (off)))

extern "C" {
void fn_801CFAE4(int* lk);
void fn_801CFAC4(int* lk);
int fn_801CFBFC(void* self, unsigned code);
int fn_801DA0A4(void* self, int k);
void fn_801D808C(void* p);
Sj* fn_801AAE04(void* buf, int size, int xsize);
}

// Shared body of fn_801CD504 (mode 1) and fn_801CD670 (mode 0): reads the
// two (offset, size) pairs of the stream into out[0..3].
static int range_get(void* self, int idx, int* out, int mode) {
    char* e = SLOT(self, idx);
    Sj* obj;
    int o0c[2], o14[2], lk, n;
    out[0] = out[1] = out[2] = out[3] = out[4] = out[5] = out[6] = 0;
    obj = (Sj*)FP(e, 0x1154);
    if (FI(e, 0x1144) == 0 || obj == 0) return 0;
    fn_801CFAE4(&lk);
    n = obj->vtbl->m24(obj, mode);
    obj->vtbl->m18(obj, mode, 0x7FFFFFFF, o0c);
    if (o0c[1] < n) {
        obj->vtbl->m18(obj, mode, 0x7FFFFFFF, o14);
        obj->vtbl->m1c(obj, mode, o14);
    } else {
        o14[0] = 0;
        o14[1] = 0;
    }
    obj->vtbl->m1c(obj, mode, o0c);
    out[0] = o0c[0];
    out[1] = o0c[1];
    out[2] = o14[0];
    out[3] = o14[1];
    fn_801CFAC4(&lk);
    return 0;
}

// Fills one stream block at b (+0x38 is the sub-record fn_801D808C sets up).
static void blk_fill(char* b, void* res, int p, int sz, int xs) {
    int lk;
    fn_801CFAE4(&lk);
    FI(b, 0x4) = 1;
    FI(b, 0x10) = 0;
    FP(b, 0x14) = res;
    FI(b, 0x18) = p;
    FI(b, 0x1C) = sz;
    FI(b, 0x20) = xs;
    FI(b, 0x24) = 0;
    FI(b, 0x28) = 0;
    FI(b, 0x2C) = 0;
    FI(b, 0x30) = 0;
    FI(b, 0x34) = 0;
    fn_801D808C(b + 0x38);
    fn_801CFAC4(&lk);
}

// The 16-entry table at self+0x14E0, stride 0x5C.
static void clear_table(char* t) {
    for (int i = 0; i < 16; i++) FI(t, i * 0x5C) = 0;
}

extern "C" int fn_801CCFB4(void* self, int idx, int* out) {
    char* e = SLOT(self, idx);
    *out = 0;
    if (FI(e, 0x1144) == 0) return fn_801CFBFC(self, 0xFF000401);
    *out = FI(e, 0x1154);
    return 0;
}

extern "C" int fn_801CD008(void* self, int idx) {
    char* e = SLOT(self, idx);
    int lk;
    int pos, len;
    fn_801CFAE4(&lk);
    pos = FI(e, 0x1170);
    len = FI(e, 0x1174);
    if (pos == 0 && len != 0) {
        Sj* o = (Sj*)FP(e, 0x1154);
        pos = len + o->vtbl->m24(o, 1);
    }
    if (pos < 0) pos = 0x7FFFFFFF;
    fn_801CFAC4(&lk);
    return pos;
}

extern "C" int fn_801CD09C(void* self, int idx) {
    return FI(SLOT(self, idx), 0x1174);
}

extern "C" int fn_801CD0AC(void* self, int idx) {
    return FI(SLOT(self, idx), 0x115C);
}

extern "C" void fn_801CD0BC(void* self, int idx, int v1, int v2) {
    char* e = SLOT(self, idx);
    int lk;
    fn_801CFAE4(&lk);
    FI(e, 0x1168) = v1;
    FI(e, 0x116C) = v2;
    fn_801CFAC4(&lk);
}

extern "C" void fn_801CD118(void* self, int idx, int* o1, int* o2) {
    char* e = SLOT(self, idx);
    int lk;
    fn_801CFAE4(&lk);
    *o1 = FI(e, 0x1168);
    *o2 = FI(e, 0x116C);
    fn_801CFAC4(&lk);
}

extern "C" int fn_801CD17C(void* self, int idx, int size) {
    char* e = SLOT(self, idx);
    Sj* obj = (Sj*)FP(e, 0x1154);
    int ret = 0;
    int lk;
    int o24[2], o1c[2], o0c[2], o14[2];
    if (size == 0) return 0;
    if (FI(e, 0x1144) == 0 || obj == 0) return 0;
    fn_801CFAE4(&lk);
    obj->vtbl->m18(obj, 1, size, o24);
    obj->vtbl->m20(obj, 0, o24);
    if (o24[1] < size) {
        int r25 = size - o24[1];
        obj->vtbl->m18(obj, 1, r25, o1c);
        obj->vtbl->m20(obj, 0, o1c);
        if (o1c[1] < r25) ret = fn_801CFBFC(self, 0xFF00040B);
    }
    if (idx == 1) {
        int n = obj->vtbl->m24(obj, 1);
        unsigned lo;
        int inside;
        obj->vtbl->m18(obj, 1, 0x7FFFFFFF, o0c);
        if (o0c[1] < n) {
            obj->vtbl->m18(obj, 1, 0x7FFFFFFF, o14);
            obj->vtbl->m1c(obj, 1, o14);
        } else {
            o14[0] = 0;
            o14[1] = 0;
        }
        obj->vtbl->m1c(obj, 1, o0c);
        lo = (unsigned)FI(e, 0x1168);
        inside = (lo >= (unsigned)o0c[0] && lo < (unsigned)(o0c[0] + o0c[1])) ||
                 (lo >= (unsigned)o14[0] && lo < (unsigned)(o14[0] + o14[1]));
        if (!inside) {
            FI(e, 0x1168) = 0;
            FI(e, 0x116C) = 0;
        }
    }
    if (FI(e, 0x1174) >= 0) FI(e, 0x1174) += size;
    FI(self, 0x44) = 1;
    fn_801CFAC4(&lk);
    return ret;
}

extern "C" int fn_801CD3C8(void* self, int idx, int v) {
    char* e = SLOT(self, idx);
    Sj* obj = (Sj*)FP(e, 0x1154);
    int ret = 0;
    int lk;
    int o14[2], o0c[2];
    if (v == 0) return 0;
    if (FI(e, 0x1144) == 0 || obj == 0) return 0;
    fn_801CFAE4(&lk);
    obj->vtbl->m18(obj, 0, v, o14);
    obj->vtbl->m20(obj, 1, o14);
    if (o14[1] < v) {
        int r26 = v - o14[1];
        obj->vtbl->m18(obj, 0, r26, o0c);
        obj->vtbl->m20(obj, 1, o0c);
        if (o0c[1] < r26) ret = fn_801CFBFC(self, 0xFF00040B);
    }
    if (FI(e, 0x1170) >= 0) FI(e, 0x1170) += v;
    FI(self, 0x44) = 1;
    fn_801CFAC4(&lk);
    return ret;
}

extern "C" int fn_801CD504(void* self, int idx, int* out) {
    return range_get(self, idx, out, 1);
}

extern "C" int fn_801CD670(void* self, int idx, int* out) {
    return range_get(self, idx, out, 0);
}

extern "C" void fn_801CD7DC(void* self, int idx, int slot, int* out) {
    char* p = SLOT(self, idx) + slot * 0x10;
    out[0] = FI(p, 0x1150);
    out[1] = FI(p, 0x1154);
    out[2] = FI(p, 0x1158);
    out[3] = FI(p, 0x115C);
}

extern "C" void fn_801CD810(void* self, int idx, int slot, int* in) {
    char* p = SLOT(self, idx) + slot * 0x10;
    FI(p, 0x1150) = in[0];
    FI(p, 0x1154) = in[1];
    FI(p, 0x1158) = in[2];
    FI(p, 0x115C) = in[3];
}

extern "C" int fn_801CD844(void* self, int* cfg) {
    int err;
    int kind;
    char* e;
    char* sub;
    int lk;
    if (cfg[1] == 0) err = -1;
    else if (cfg[0] != 0) err = 0;
    else if (cfg[2] == 0) err = -1;
    else if (cfg[3] <= 0) err = -1;
    else if (cfg[5] > 0) err = -1;
    else err = 0;
    if (err != 0) return fn_801CFBFC(self, 0xFF000408);

    if (fn_801DA0A4(self, 1)) kind = 0;
    else if (fn_801DA0A4(self, 2)) kind = 1;
    else if (fn_801DA0A4(self, 3)) kind = 2;
    else kind = 0;

    e = SLOT(self, kind);
    if (FI(e, 0x1140) != 4) return fn_801CFBFC(self, 0xFF000409);
    sub = e + 0x1150;
    fn_801CFAE4(&lk);
    FI(e, 0x1144) = (cfg[1] != 0);
    FI(sub, 0x00) = cfg[0];
    FI(sub, 0x04) = cfg[1];
    FI(sub, 0x08) = cfg[2];
    FI(sub, 0x0C) = cfg[3];
    FI(sub, 0x10) = cfg[4];
    FI(sub, 0x14) = cfg[5];
    FI(sub, 0x18) = 0;
    FI(sub, 0x1C) = 0;
    FI(sub, 0x20) = 0;
    FI(sub, 0x24) = 0;
    fn_801D808C(sub + 0x28);
    fn_801CFAC4(&lk);
    return 0;
}

extern "C" void fn_801CD9FC(void* self) {
    Sj* o;
    o = (Sj*)FP(SLOT(self, 0), 0x1154);
    if (FI(SLOT(self, 0), 0x1140) == 5 && o != 0) {
        o->vtbl->Destroy(o);
        FP(SLOT(self, 0), 0x1154) = 0;
    }
    o = (Sj*)FP(SLOT(self, 1), 0x1154);
    if (FI(SLOT(self, 1), 0x1140) == 5 && o != 0) {
        o->vtbl->Destroy(o);
        FP(SLOT(self, 1), 0x1154) = 0;
    }
    o = (Sj*)FP(SLOT(self, 2), 0x1154);
    if (FI(SLOT(self, 2), 0x1140) == 5 && o != 0) {
        o->vtbl->Destroy(o);
        FP(SLOT(self, 2), 0x1154) = 0;
    }
}

// Stream setup: three allocated blocks (+0x00, +0x74, +0xE8), then the
// fixed-layout records at +0x15C..+0x37C written into the record at X.
extern "C" int fn_801CDAC8(void* self, void* X, int* info) {
    char* x = (char*)X;
    int p[8];
    int st1, fl1 = 0, st2, fl2 = 0, st3, fl3 = 0, err3 = 0;
    int a, div, rem = 0, rnd = 0, b, c;
    int k;

    p[0] = info[1];
    for (k = 1; k < 8; k++) p[k] = p[k - 1] + info[k + 1];

    a = info[2];
    div = info[10];
    if (a == 0) {
        st1 = 4;
    } else {
        void* res;
        rem = a % div;
        rnd = a - rem;
        st1 = 5;
        fl1 = 1;
        res = rnd > 0 ? (void*)fn_801AAE04((void*)p[0], rnd, rem) : 0;
        if (res == 0) st1 = -1;
        else blk_fill(x, res, p[0], rnd, rem);
    }
    if (st1 != -1) {
        FI(x, 0x00) = st1;
        FI(x, 0x04) = fl1;
        FI(x, 0x08) = 0;
        FI(x, 0x0C) = 0;
        FI(x, 0x4C) = 9;
        FI(x, 0x50) = 9;
    }

    b = info[3];
    if (b == 0) {
        st2 = 4;
    } else {
        void* res;
        int n = b - 0x800;
        st2 = 5;
        fl2 = 1;
        res = n > 0 ? (void*)fn_801AAE04((void*)p[1], n, 0x800) : 0;
        if (res == 0) st2 = -1;
        else blk_fill(x + 0x74, res, p[1], n, 0x800);
    }
    if (st2 != -1) {
        FI(x, 0x74) = st2;
        FI(x, 0x78) = fl2;
        FI(x, 0x7C) = 0;
        FI(x, 0x80) = 0;
        FI(x, 0xC0) = 9;
        FI(x, 0xC4) = 9;
    }

    c = info[4];
    if (c == 0) {
        st3 = 4;
    } else {
        void* res = 0;
        st3 = 5;
        fl3 = 1;
        if (c > 0) res = (void*)fn_801AAE04((void*)p[2], c, 0);
        if (res == 0) err3 = -1;
        else blk_fill(x + 0xE8, res, p[2], c, 0);
    }
    if (err3 == 0) {
        FI(x, 0xE8) = st3;
        FI(x, 0xEC) = fl3;
        FI(x, 0xF0) = 0;
        FI(x, 0xF4) = 0;
        FI(x, 0x134) = 9;
        FI(x, 0x138) = 9;
    }

    if (st1 == -1 || st2 == -1 || err3 != 0)
        return fn_801CFBFC(self, 0xFF00040A);

    FI(x, 0x15C) = 1;
    FI(x, 0x160) = (info[5] != 0);
    FI(x, 0x164) = 0;
    FI(x, 0x168) = 0;
    FI(x, 0x16C) = p[3];
    FI(x, 0x170) = info[5];
    FI(x, 0x174) = 0;
    FI(x, 0x178) = 0;
    FP(x, 0x17C) = (char*)self + 0x14E0;
    FI(x, 0x1A8) = 9;
    FI(x, 0x1AC) = 9;
    clear_table((char*)self + 0x14E0);

    FI(x, 0x1D0) = 2;
    FI(x, 0x1D4) = (info[6] != 0);
    FI(x, 0x1D8) = 0;
    FI(x, 0x1DC) = 0;
    FI(x, 0x1E0) = p[4];
    FI(x, 0x1E4) = info[6];
    for (k = 0x1E8; k <= 0x20C; k += 4) FI(x, k) = 0;
    FI(x, 0x21C) = 9;
    FI(x, 0x220) = 9;

    FI(x, 0x244) = 1;
    FI(x, 0x248) = (info[7] != 0);
    FI(x, 0x24C) = 0;
    FI(x, 0x250) = 0;
    FI(x, 0x254) = p[5];
    FI(x, 0x258) = info[7];
    FI(x, 0x25C) = 0;
    FI(x, 0x260) = 0;
    FP(x, 0x264) = (char*)self + 0x14E0;
    FI(x, 0x290) = 9;
    FI(x, 0x294) = 9;
    clear_table((char*)self + 0x14E0);

    FI(x, 0x2B8) = 2;
    FI(x, 0x2BC) = (info[8] != 0);
    FI(x, 0x2C0) = 0;
    FI(x, 0x2C4) = 0;
    FI(x, 0x2C8) = p[6];
    FI(x, 0x2CC) = info[8];
    for (k = 0x2D0; k <= 0x2F4; k += 4) FI(x, k) = 0;
    FI(x, 0x304) = 9;
    FI(x, 0x308) = 9;

    FI(x, 0x32C) = 3;
    FI(x, 0x330) = 1;
    FI(x, 0x334) = 0;
    FI(x, 0x338) = 0;
    for (k = 0x33C; k <= 0x368; k += 4) FI(x, k) = 0;
    FI(x, 0x378) = 9;
    FI(x, 0x37C) = 9;
    return 0;
}
