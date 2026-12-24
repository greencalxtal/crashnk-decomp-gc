// CRI stream unit, DOL .text 0x801D3E38..0x801D516C: fn_801D3E38 (range pump),
// fn_801D4698 (packet header probe), fn_801D4A20 (range classifier).
// `self` is the slot table; the stream state is at 0x1b30 and the slot index at
// 0x1b38. A ring descriptor d is {base1, len1, base2, len2}: two byte regions
// that form one ring. fn_801B5438 classifies the byte at a pointer; fn_801B524C
// and fn_801B5338 search a region forward / backward for a byte whose class has
// a bit of the mask set. Returns of 0 from the searches mean "not found".

typedef unsigned int u32;

#define FI(p, off) (*(int*)((char*)(p) + (off)))
#define FP(p, off) (*(void**)((char*)(p) + (off)))
#define P(x) ((const void*)(u32)(x))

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

extern "C" {
int fn_801CCFB4(void* self, int idx, int* out);
int fn_801CD09C(void* self, int idx);
int fn_801CD0AC(void* self, int idx);
void fn_801CD0BC(void* self, int idx, int v1, int v2);
void fn_801CD118(void* self, int idx, int* o1, int* o2);
int fn_801CD17C(void* self, int idx, int size);
int fn_801CD504(void* self, int idx, int* out);
int fn_801CCD74(void* self, int idx);
int fn_801CCEA4(void* self, int idx);
void fn_801CCF94(void* self, int idx, int n);
void fn_801CE294(void* self, int n);
int fn_801CE130(void* self, int* a, int* b);
int fn_801CE314(void* self);
int fn_801CE3C4(void* self);
int fn_801CFBFC(void* self, unsigned code);
void fn_801D5D88(void* self, int k);
void fn_801D5DA0(void* self);
int fn_801D862C(void* self, int k);
void fn_801D9264(int* w, int* lo, int* hi);
void fn_801D9D38(void* p, int v);
int fn_801DE390(int a, int b, int c);
int fn_801D366C(void* self, int* range, void* sj, int flag);
int fn_801D29F8(void* self, int* out);
int fn_801D25EC(void* self, void* sj);
void fn_801D6A98(void* self, int k, int v);
int fn_801D4698(int* d, unsigned flags, unsigned addr);
int fn_801AA6F4(void* sj, int mode, int v);
int fn_801B5924(int h, void* sj);
int fn_801B5438(const void* p);
u32 fn_801B524C(u32 base, u32 len, int mask);
u32 fn_801B5338(u32 end, u32 len, int mask);
void* memcpy(void* dst, const void* src, unsigned long n);
extern char lbl_801EBC58[];
}

// Copies the n1 last bytes of region 1 and the n2 first bytes of region 2 into buf.
static void stage(unsigned char* buf, const int* d, int n1, int n2) {
    memcpy(buf, P((u32)d[0] + (u32)d[1] - n1), n1);
    memcpy(buf + n1, P((u32)d[2]), n2);
}

// Forward search: region 1, then the bytes straddling the wrap, then region 2.
// Returns the absolute address (0 when not found); *type gets the class there.
static u32 ring_find(const int* d, int mask, int* type) {
    u32 at = fn_801B524C((u32)d[0], (u32)d[1], mask);
    if (at != 0) {
        *type = fn_801B5438(P(at));
        return at;
    }
    if (d[3] == 0) return 0;
    int n1 = d[1] < 3 ? d[1] : 3;
    int n2 = d[3] < 3 ? d[3] : 3;
    unsigned char buf[8];
    stage(buf, d, n1, n2);
    int limit = n1 + n2 - 3;
    for (int i = 0; i < limit; i++) {
        int t = fn_801B5438(buf + i);
        if (t & mask) {
            *type = t;
            return (u32)d[0] + (u32)d[1] - n1 + i;
        }
    }
    at = fn_801B524C((u32)d[2], (u32)d[3], mask);
    if (at != 0) *type = fn_801B5438(P(at));
    return at;
}

// Backward search used by fn_801D4A20: region 2 end, straddling bytes, region 1 end.
static u32 ring_rfind(const int* d, int mask) {
    if (d[3] != 0) {
        u32 at = fn_801B5338((u32)d[2] + (u32)d[3], (u32)d[3], mask);
        if (at != 0) {
            fn_801B5438(P(at));
            return at;
        }
        int n1 = d[1] < 3 ? d[1] : 3;
        int n2 = d[3] < 3 ? d[3] : 3;
        unsigned char buf[8];
        stage(buf, d, n1, n2);
        int limit = n1 + n2 - 3;
        for (int i = 0; i < limit; i++) {
            if (fn_801B5438(buf + i) & mask) return (u32)d[0] + (u32)d[1] - n1 + i;
        }
    }
    u32 at = fn_801B5338((u32)d[0] + (u32)d[1], (u32)d[1], mask);
    if (at != 0) fn_801B5438(P(at));
    return at;
}

// Offset of p inside the ring (region 1 bytes first, then region 2 after them); 0 outside.
static int ring_off(const int* d, u32 p) {
    u32 b1 = d[0], e1 = b1 + (u32)d[1];
    u32 b2 = d[2], e2 = b2 + (u32)d[3];
    if (p >= b1 && p < e1) return (int)(p - b1);
    if (p >= b2 && p < e2) return d[1] + (int)(p - b2);
    return 0;
}

// Length of the straddling window (len1 + len2 - 3), never negative.
static int ring_tail(const int* d) {
    int v = d[1] + d[3] - 3;
    return v > 0 ? v : 0;
}

// Budget check: returns 0 when the used count is within FI(self,0x28), else reports 0xFF000F1C.
static int budget_check(char* self, int idx) {
    int a = fn_801CD0AC(self, idx);
    int b = fn_801CCD74(self, idx);
    if (a - b >= FI(self, 0x28)) return 0;
    return fn_801CFBFC(self, 0xFF000F1C);
}

// Consumes the head 4-byte records of type 0x80 from sj, then closes the read (m1c).
static void drain(char* self, int idx, Sj* sj, int* buf) {
    for (;;) {
        sj->vtbl->m18(sj, 1, 4, buf);
        if (buf[1] == 4 && fn_801B5438(P(buf[0])) == 0x80) {
            sj->vtbl->m20(sj, 0, buf);
            fn_801CCF94(self, idx, 4);
            continue;
        }
        break;
    }
    sj->vtbl->m1c(sj, 1, buf);
}

extern "C" int fn_801D3E38(void* self_, int arg4, unsigned flags, int* out) {
    char* self = (char*)self_;
    char* st = (char*)FP(self, 0x1b30);
    unsigned fl = flags;
    int idx, l18 = 0, n = 0, r3v = 0, r25, r5, k, r29 = 0;
    int dummy = 0, lo = 0, hi = 0, l8 = 0, lc = 0;
    int w[7];
    int l24[2] = {0, 0};
    int l2c[2] = {0, 0};
    // l34 is read uninitialised on the flags & 2 path in retail; fn_801D29F8 fills it.
    int l34[2] = {0, 0};
    int l74[8], l58[8];

    *out = 0;
    FI(self, 0x96c) = 0;
    if (FI(st, 0x78) != 0xcc) fl &= 0xcc;
    idx = FI(self, 0x1b38);
    if (fn_801CCFB4(self, idx, &l18) != 0) return 0;
    if (fl & 0xc8) fn_801D5D88(self, 1);

    if (fl == 0x80) {
        if (FI(self, 0x1b48) < 0) FI(self, 0x1b48) = fn_801CD09C(self, idx) + 4;
        if (FI(self, 0xd2c + 0x20) < 0) {
            for (k = 0; k < 10; k++) FI(self, 0xd2c + 4 * k) = FI(self, 0xd04 + 4 * k);
        }
    }

    if (fl == 0x80 && fn_801CE3C4(self) != 0) {
        Sj* sj = (Sj*)(u32)l18;
        if (fn_801D862C(self, 6) == 0) {
            if (FI(self, 0xd04) == 0) {
                n = 0;
            } else {
                for (k = 0; k < 6; k++) w[k] = FI(self, 0xd08 + 4 * k);
                w[6] = FI(self, 0xd20) + 1;
                fn_801D9264(w, &lo, &hi);
                n = lo - FI(self, 0xcfc);
            }
        } else {
            void* vt = FP(self, 0);
            if (FP(vt, 0xc) == (void*)lbl_801EBC58) {
                if (fn_801CE130(self, &l8, &lc) == 0) r3v = -1;
            } else {
                l8 = 0;
                lc = 0xAC44;
            }
            if (r3v == 0) {
                FI(self, 0xe6c) += l8;
                n = fn_801DE390(FI(self, 0xe6c), FI(self, 0xd00), lc) - FI(self, 0xde0);
                if (n < 0) n = 0;
            }
        }
        if (r3v == 0) {
            if (n > 0) {
                fn_801CE294(self, n);
                FI(st, 0x88) += 1;
            }
            fn_801D9D38(self + 0xcdc, 0x7fffffff);
            fn_801D9D38(self + 0xd04, -1);
            FI(st, 0x78) = 0xc0;
        }
        if (r3v != -1) {
            drain(self, idx, sj, l24);
            *out = 1;
        }
        return 0;
    }

    if (fl == 0x80 && fn_801CE314(self) != 0) {
        drain(self, idx, (Sj*)(u32)l18, l2c);
        *out = 1;
        return 0;
    }

    if (fl == 0x80) r25 = 1;
    else r25 = (arg4 <= 4 && fn_801CCEA4(self, idx) == 1);
    if (r25) {
        fn_801D5DA0(self);
        return 0;
    }
    if (arg4 <= 4) {
        FI(self, 0x96c) = 1;
        return 0;
    }

    if (fl & 0x4c) {
        if (fn_801CD504(self, idx, l74) == 0) {
            l34[0] = l74[0];
            l34[1] = l74[1];
        } else {
            l34[0] = 0;
            l34[1] = 0;
        }
        r29 = fn_801D366C(self, l34, (void*)(u32)l18, (fl & FI(st, 0x78)) != 0);
        if (r29 != 0) return r29;
        if (fl & FI(st, 0x78)) FI(st, 0x78) = 0xcc;
        *out = 1;
        return 0;
    }

    if (fl & 2) {
        if (FI(self, 0xde0) < 0) return 0;
        if (fn_801D29F8(self, l34) == 0) return fn_801D25EC(self, (void*)(u32)l18);

        void* sj = (void*)(u32)l18;
        if (FI(self, 0xd74) < FI(self, 0xdc4)) {
            for (k = 0; k < 10; k++) FI(self, 0xd7c + 4 * k) = FI(self, 0xd54 + 4 * k);
        }
        int first = FI(st, 0);
        int a1 = fn_801AA6F4(sj, 0, 1);
        r25 = fn_801B5924(first, sj);
        int a2 = fn_801AA6F4(sj, 0, 1);
        int diff = a2 - a1;
        // Codes -1, -2, -3 are the "no data / resync" results; 0 means ok.
        if (r25 == -1) {
            r25 = fn_801CFBFC(self, 0xFF000F07u);
        } else if (r25 == -2 || r25 == -3) {
            r25 = diff > 0 ? 0 : fn_801CFBFC(self, (unsigned)r25);
        } else if (r25 < -3) {
            r25 = fn_801CFBFC(self, 0xFF000F07u);
        } else if (r25 >= 1) {
            r25 = fn_801CFBFC(self, 0xFF000F07u);
        } else {
            r25 = 0;
        }
        fn_801CCF94(self, idx, diff);
        if (r25 == 0) fn_801D6A98(self, 1, FI(st, 0xa4));
        if (r25 != 0) return r25;
        *out = 1;
        return 0;
    }

    if (fl == 0x80) return 0;
    if (fn_801CD504(self, idx, l58) != 0 || l58[1] == 0) {
        *out = 1;
        return 0;
    }
    r25 = (int)ring_find(l58, 0xcc, &dummy);
    r5 = (r25 == 0) ? ring_tail(l58) : ring_off(l58, (u32)r25);
    fn_801CD17C(self, idx, r5);
    *out = 1;
    return 0;
}

extern "C" int fn_801D4698(int* d, unsigned flags, unsigned addr) {
    unsigned char buf[8];
    int dummy = 0, t;
    if (addr == 0) return 1;
    if (addr == (u32)d[0]) return 1;
    u32 b1 = d[0], e1 = b1 + (u32)d[1];
    u32 b2 = d[2], e2 = b2 + (u32)d[3];
    if (addr >= b1 && addr < e1) {
        int over = (int)(addr + 4 - e1);
        if (over > 0) {
            if (over > d[3]) return 1;
            memcpy(buf, P(addr), 4 - over);
            memcpy(buf + 4 - over, P(b2), over);
        } else {
            memcpy(buf, P(addr), 4);
        }
    } else {
        if (addr < b2 || addr >= e2) return 1;
        if ((int)(addr + 4 - e2) > 0) return 1;
        memcpy(buf, P(addr), 4);
    }

    t = fn_801B5438(buf);
    if (t == 0x40 || t == 0x80) return 0;
    if (t == 8) {
        if (!(flags & 0x40)) return 0;
        u32 at = ring_find(d, 8, &dummy);
        if (at != 0 && at != addr) return 0;
        return 1;
    }
    if (t == 4) {
        if (!(flags & 0x48)) return 0;
        u32 at = ring_find(d, 4, &dummy);
        if (at != 0 && at != addr) return 0;
        return 1;
    }
    return 1;
}

extern "C" int fn_801D4A20(void* self_, int* out1, int* out2) {
    char* self = (char*)self_;
    int idx, d[8], r30 = 0, l0c = 0, l08 = 0, t, r;
    int dummy = 0;
    u32 r23;

    idx = FI(self, 0x1b38);
    *out1 = 0;
    *out2 = 0;
    r = fn_801CD504(self, idx, d);
    if (r != 0) return r;
    if (d[1] == 0) return 0;

    r23 = ring_find(d, 0xce, &r30);
    if (r23 != (u32)d[0]) {
        if (r23 == 0) {
            *out1 = ring_tail(d);
            return 0;
        }
        *out1 = ring_off(d, r23);
        return 0;
    }

    *out2 = r30;
    *out1 = 4;
    if (r30 & 0x80) return 0;
    fn_801CD118(self, idx, &l0c, &l08);
    if (fn_801D4698(d, (unsigned)r30, (u32)l0c) != 0) {
        l0c = 0;
        int end = d[3] != 0 ? d[2] + d[3] : d[0] + d[1];
        if (l08 != end) {
            l08 = end;
            r23 = ring_rfind(d, 0xcc);
            l0c = (int)r23;
            fn_801CD0BC(self, idx, l0c, l08);
        }
    }

    if (l0c == 0) return budget_check(self, idx);

    t = fn_801B5438(P(l0c));
    if (t == 8 && (r30 & 0x40)) {
        r23 = ring_find(d, 8, &dummy);
        if (r23 == 0 || r23 == (u32)l0c) return budget_check(self, idx);
    } else if (t == 4 && (r30 & 0x48)) {
        r23 = ring_find(d, 4, &dummy);
        if (r23 == 0 || r23 == (u32)l0c) return budget_check(self, idx);
    }
    *out1 = ring_off(d, (u32)l0c);
    return 0;
}
