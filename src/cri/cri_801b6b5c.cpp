// CRI header decoders and stream dispatch (.text 0x801B6B5C..0x801B7BD4):
// fn_801B6B5C and fn_801B6D34 read packed header fields through the bit
// window, fn_801B743C dispatches on tags read from the stream, fn_801B738C
// wraps it for one object.
//
// The window at self+0x12C8 is a pointer to the next word; its low two bits
// are the byte offset of the first unread bit. Stream calls go through the
// vtable slots (sGet/sSlot, same convention as cri_801b5c74.cpp).
//
// The bit cursor (Cur) keeps retail's register roles: hi is the current word
// shifted left by n consumed bits, lo the word after it, p the address of the
// word after lo. cstep is the field read that both decoders repeat. fn_801B6B5C
// bypasses it on the two 1-bit steps after its 25-bit field: retail there
// neither reloads lo nor shifts hi on the second one, so it is written out.

typedef unsigned int u32;
typedef unsigned char u8;

static inline u32 slw(u32 x, int n) { return (n & 0x20) ? 0u : (x << (n & 31)); }
static inline u32 srw(u32 x, int n) { return (n & 0x20) ? 0u : (x >> (n & 31)); }
static inline int w32(const void* b, int off) { return *(const int*)((const char*)b + off); }
static inline void setW(void* b, int off, int v) { *(int*)((char*)b + off) = v; }
#define LD(a) (*(u32*)(a))

static inline void* vslot(void* s, int off) { return *(void**)(*(char**)s + off); }
typedef void (*GetFn)(void*, int, int, void*);
typedef void (*PutFn)(void*, int, void*);
// stream->slot18(stream, mode, n, range)
static inline void sGet(void* s, int mode, int n, void* r) {
    ((GetFn)vslot(s, 0x18))(s, mode, n, r);
}
// stream->slot<off>(stream, mode, range)
static inline void sSlot(void* s, int off, int mode, void* r) {
    ((PutFn)vslot(s, off))(s, mode, r);
}

extern "C" {
int fn_801B7C28(void* self);
int fn_801B57D4(int kind, int code);
int fn_801B5438(u32 p);
u32 fn_801B524C(u32 p, int count, int limit);
void fn_801AB328(void* src, int n, void* dst, void* rest);
void* fn_801AA508(int a, int b);
int fn_801B6554(void* self, const char* buf, int len);
int fn_801B670C(void* self, void* stream);
int fn_801CB2E4(void* self, void* stream);
void fn_801DE254(void* dst, const void* src, int words);
void fn_801DE318(void* dst, int val, int words);
extern unsigned char lbl_8027DD98[0x40];
extern unsigned char lbl_8027DDD8[0x40];
extern u32 lbl_801EB9E4[2];
extern u32 lbl_801EB9EC[0x34];
}

struct Cur {
    u32 hi;
    u32 lo;
    int n;
    u32 p;
};

// Open the window: sGet the range, then load the first word(s) and preload lo.
static void curOpen(void* stream, char* S, Cur* c) {
    sGet(stream, 1, 0x7FFFFFFF, S + 0x12C8);
    u32 r0 = (u32)w32(S, 0x12C8);
    u32 p = r0 & ~3u;
    c->n = (int)((r0 - p) << 3);
    c->hi = LD(p + 4);
    p += 8;
    if (c->n >= 0x20) {
        c->hi = LD(p);
        p += 4;
        c->n -= 0x20;
    }
    c->hi = slw(c->hi, c->n);
    c->lo = LD(p);
    c->p = p + 4;
}

// One field of w bits: returns the top w bits of hi and advances the cursor.
// The word is refilled from lo when the field crosses the end of hi.
static u32 cstep(Cur* c, int w) {
    u32 v;
    if (c->n < 32 - w) {
        v = c->hi >> (32 - w);
        c->hi <<= w;
        c->n += w;
        return v;
    }
    int nn = c->n + w - 32;
    if (nn == 0) {
        v = c->hi >> (32 - w);
        c->hi = c->lo;
    } else {
        v = (c->hi | srw(c->lo, w - nn)) >> (32 - w);
        c->hi = slw(c->lo, nn);
    }
    c->n = nn;
    c->lo = LD(c->p);
    c->p += 4;
    return v;
}

// Retail tail of both decoders: the consumed range goes back through the
// stream, and the window is re-pointed past the whole words read.
static void curCommit(void* stream, char* S, Cur* c) {
    u32 sp8[2];
    u32 r0 = (u32)c->n & 7u;
    setW(S, 0x12D0, (int)r0);
    int adv = ((c->n - (int)r0) + 7) >> 3;
    u32 r4 = c->p + (u32)adv - 8u - (u32)w32(S, 0x12C8);
    fn_801AB328(S + 0x12C8, (int)r4, S + 0x12C8, sp8);
    sSlot(stream, 0x20, 0, S + 0x12C8);
    sSlot(stream, 0x1C, 1, sp8);
}

// 64 byte-stores of 8-bit fields, index taken from the table at lbl_8027DDD8.
static void fillTable(Cur* c, char* dst) {
    for (int k = 0; k < 0x40; k++) {
        u32 v = cstep(c, 8);
        dst[(int)(signed char)lbl_8027DDD8[k]] = (char)v;
    }
}

// Retail fn_801B6B5C: the first-field header read; returns 0.
extern "C" int fn_801B6B5C(void* self, void* stream) {
    char* S = (char*)self;
    Cur c;
    setW(S, 0x1304, 2);
    setW(S, 0x200, w32(S, 0x200) + 1);
    curOpen(stream, S, &c);
    u32 r10 = cstep(&c, 25);
    setW(S, 0x1FC, (int)(r10 & 0x3F));
    setW(S, 0x1F8, (int)((r10 >> 6) & 0x3F));
    setW(S, 0x1F4, (int)((r10 >> 13) & 0x3F));
    setW(S, 0x1F0, (int)((r10 >> 19) & 0x1F));
    setW(S, 0x1EC, (int)(r10 >> 24));
    setW(S, 0x284, (int)(c.hi >> 31));
    if (c.n == 0x1F) {
        c.hi = c.lo;
        c.n = 0;
        c.p += 4;
    } else {
        c.hi <<= 1;
        c.n += 1;
    }
    setW(S, 0x288, (int)(c.hi >> 31));
    if (c.n == 0x1F) {
        c.n = 0;
        c.p += 4;
    } else {
        c.n += 1;
    }
    curCommit(stream, S, &c);
    return 0;
}

// Retail fn_801B6D34: the long header read (fields at 0x1D0..0x290 and two
// 8-bit tables); returns 0.
extern "C" int fn_801B6D34(void* self, void* stream) {
    char* S = (char*)self;
    Cur c;
    setW(S, 0x1304, 1);
    curOpen(stream, S, &c);
    setW(S, 0x1d0, (int)cstep(&c, 12));
    setW(S, 0x1d4, (int)cstep(&c, 12));
    setW(S, 0x274, (int)cstep(&c, 4));
    setW(S, 0x1e0, (int)cstep(&c, 4));
    setW(S, 0x278, (int)cstep(&c, 18));
    cstep(&c, 1);
    setW(S, 0x27c, (int)cstep(&c, 10));
    setW(S, 0x280, (int)cstep(&c, 1));
    u32 b2 = cstep(&c, 1);
    if (b2 != 0) {
        fillTable(&c, S + 0xC40);
    } else {
        fn_801DE254(S + 0xC40, lbl_8027DD98, 0x10);
    }
    u32 b3 = cstep(&c, 1);
    if (b3 != 0) {
        fillTable(&c, S + 0xC80);
    } else {
        fn_801DE318(S + 0xC80, 0x10101010, 0x10);
    }
    setW(S, 0x1d8, (w32(S, 0x1d0) + 15) >> 4);
    setW(S, 0x1dc, (w32(S, 0x1d4) + 15) >> 4);
    int prod = w32(S, 0x1d8) * w32(S, 0x1dc);
    setW(S, 0x30c, prod - 1);
    int x = w32(S, 0x1a8);
    u32 sgn = (((u32)(3 - x)) | ((u32)(x - 3))) >> 31;
    if (prod < 0x654) {
        char* d = S + 0x1344;
        int r6 = 0;
        int r7 = 0;
        int r8 = w32(S, 0x1d8);
        for (int i = 0; i < 0x654; i++) {
            if (r6 >= r8) {
                r6 = 0;
                r7++;
            }
            d[0] = (char)r7;
            d[1] = (char)r6;
            d += 2;
            r6++;
        }
        setW(S, 0x290, (int)lbl_801EB9E4[sgn]);
    } else {
        setW(S, 0x290, (int)lbl_801EB9EC[sgn]);
    }
    curCommit(stream, S, &c);
    return 0;
}

// Retail range loop shared by fn_801B743C's tag handlers: read ranges until a
// short one, split at the marker of fn_801B524C. Returns fn_801B5438 of the
// marker when one is found (0 for a short range).
static int rangeLoop(void* stream, u32* A) {
    u32 B[2];
    for (;;) {
        sGet(stream, 1, 0x7FFFFFFF, A);
        if ((int)A[1] < 4) {
            sSlot(stream, 0x1C, 1, A);
            return 0;
        }
        u32 ret = fn_801B524C(A[0], (int)A[1], -1);
        if (ret == 0) {
            fn_801AB328(A, (int)A[1] - 3, A, B);
            sSlot(stream, 0x20, 0, A);
            sSlot(stream, 0x1C, 1, B);
            continue;
        }
        int r25 = fn_801B5438(ret);
        fn_801AB328(A, (int)(ret - A[0]), A, B);
        sSlot(stream, 0x20, 0, A);
        sSlot(stream, 0x1C, 1, B);
        return r25;
    }
}

// Retail tag 0x10 block (at 0x801B7820): re-point the window, then the loop.
static void blk10(void* self, void* stream) {
    char* S = (char*)self;
    u32 sp48[2];
    u32 A[2];
    sGet(stream, 1, 0x7FFFFFFF, S + 0x12C8);
    u32 r0 = (u32)w32(S, 0x12C8);
    u32 r8 = r0 & ~3u;
    r0 -= r8;
    int r4 = (int)(r0 << 3);
    r8 += 8;
    if (r4 >= 0x20) {
        r4 -= 0x20;
        r8 += 4;
    }
    u32 r7 = (u32)r4 & 7u;
    setW(S, 0x12D0, (int)r7);
    int adv = ((r4 - (int)r7) + 7) >> 3;
    u32 n = r8 + (u32)adv - 4u - (u32)w32(S, 0x12C8);
    fn_801AB328(S + 0x12C8, (int)n, S + 0x12C8, sp48);
    sSlot(stream, 0x20, 0, S + 0x12C8);
    sSlot(stream, 0x1C, 1, sp48);
    rangeLoop(stream, A);
}

// Retail tag 0x20 block (at 0x801B79E8): copy the window span through
// fn_801B6554, re-point the window, then the loop.
static void blk20(void* self, void* stream) {
    char* S = (char*)self;
    u32 sp40[2];
    u32 A[2];
    sGet(stream, 1, 0x7FFFFFFF, S + 0x12C8);
    u32 r4 = (u32)w32(S, 0x12C8);
    u32 r26 = r4 & ~3u;
    u32 r0 = r4 - r26;
    int r29 = (int)(r0 << 3);
    r26 += 8;
    if (r29 >= 0x20) {
        r29 -= 0x20;
        r26 += 4;
    }
    fn_801B6554(self, (const char*)(unsigned long)r4, w32(S, 0x12CC));
    u32 r7 = (u32)r29 & 7u;
    setW(S, 0x12D0, (int)r7);
    int adv = ((r29 - (int)r7) + 7) >> 3;
    u32 n = r26 + (u32)adv - 4u - (u32)w32(S, 0x12C8);
    fn_801AB328(S + 0x12C8, (int)n, S + 0x12C8, sp40);
    sSlot(stream, 0x20, 0, S + 0x12C8);
    sSlot(stream, 0x1C, 1, sp40);
    rangeLoop(stream, A);
}

extern "C" {

// Retail fn_801B743C: read the stream's first range, then dispatch on the
// tags that follow until one returns. Returns the code of the failing branch
// or 0.
int fn_801B743C(void* self, void* stream) {
    char* S = (char*)self;
    u32 sp58[2];
    u32 sp30[2];
    u32 sp50[2];
    int r29 = 0;

    if (fn_801B7C28(self) != 0) {
        return fn_801B57D4(0, (int)0xFF03020C);
    }
    setW(S, 0x1340, 0);
    sGet(stream, 1, 0x7FFFFFFF, sp58);
    sSlot(stream, 0x1C, 1, sp58);
    u32 r25 = sp58[0];
    u32 r26 = sp58[1];
    if (w32(S, 0x12D4) == 0) {
        u32 r3 = fn_801B524C(r25, (int)r26, 0x40);
        if (r3 != 0) {
            r3 += 4;
            u32 r0 = r3 - r25;
            r3 = fn_801B524C(r3, (int)(r26 - r0), -1);
            if (r3 != 0) {
                int t = fn_801B5438(r3);
                if (t & 0x10) {
                    setW(S, 0x12D4, 2);
                } else if (t != 0) {
                    setW(S, 0x12D4, 1);
                }
            }
        }
    }
    if (w32(S, 0x12D4) == 2) {
        return fn_801CB2E4(self, stream);
    }

    for (;;) {
        int r4 = w32(S, 0x194);
        bool direct = false;
        if (w32(S, 0x12C0) != 0) {
            setW(S, 0x12C0, 0);
            setW(S, 0x12C4, w32(S, 0x12C4) + 1);
            setW(S, 0x22C, w32(S, 0x22C) + 1);
            if (r4 == 0) {
                r29 = -2;
                direct = true;
            } else {
                setW(S, 0x230, w32(S, 0x230) + 1);
            }
        }
        if (!direct) {
            r29 = (r4 == 0) ? -2 : -3;
            int hit = rangeLoop(stream, sp30);
            if (hit != 0) {
                // Retail's restart block after this (at 0x6194 in the loop) is
                // dead: its gate tests the same nonzero value again.
                r29 = 0;
            }
        }
        if (r29 != 0) {
            return fn_801B57D4((int)(u32)self, r29);
        }

        sGet(stream, 1, 0x7FFFFFFF, sp50);
        sSlot(stream, 0x1C, 1, sp50);
        int tag = ((int)sp50[1] >= 4) ? fn_801B5438(sp50[0]) : 0;
        if (tag == 0 || (tag & 3) != 0) {
            return 0;
        }
        switch (tag) {
        case 0x04:
            fn_801B670C(self, stream);
            break;
        case 0x08:
            fn_801B6B5C(self, stream);
            break;
        case 0x10:
            blk10(self, stream);
            break;
        case 0x20:
            blk20(self, stream);
            break;
        case 0x40:
            fn_801B6D34(self, stream);
            break;
        default:
            break;
        }
    }
}

// Retail fn_801B738C: take the object for the 2-word range at a4, run
// fn_801B743C on it, store the remaining count at *a5 and release it.
int fn_801B738C(void* self, void* range, int* out) {
    u32* rg = (u32*)range;
    void* obj = fn_801AA508((int)rg[0], (int)rg[1]);
    if (obj == 0) {
        return -1;
    }
    int r31 = fn_801B743C(self, obj);
    int ret = ((int (*)(void*, int))vslot(obj, 0x24))(obj, 1);
    *out = (int)rg[1] - ret;
    ((void (*)(void*))vslot(obj, 0x0C))(obj);
    return r31;
}

}
