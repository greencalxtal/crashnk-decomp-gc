// CRI bitstream header helpers (.text 0x801B5C74..0x801B6B5C): the state
// readers, the 0x12C8 bit-window refill and the table-driven header parser.
// `self` is the CRI decoder context; fields are reached by fixed byte offsets
// (same convention as cri_801b34b8.cpp). `stream` is a C++ object whose
// vtable slots 0x18 (get a 2-word range), 0x1C (put back the tail) and 0x20
// (put back the head) move the 2-word ranges.
//
// The window at self+0x12C8 is a pointer to the next word, self+0x12CC is its
// end. Shifts go through slw/srw, which give 0 for a count with bit 5 set, as
// PowerPC does.

typedef unsigned int u32;

extern "C" {
int fn_801B7C28(void* self);
int fn_801B57D4(int kind, int code);
int fn_801B5438(u32 p);
u32 fn_801B524C(u32 p, int count, int limit);
void fn_801AB328(void* src, int n, void* dst, void* rest);
void fn_801B48A4(void* self);
void fn_801B48B8(void* p);
int fn_8007DEFC(void* v);
int fn_801BD824(void* stream, void* state);
void fn_801C1CBC(void);
void fn_801C5EEC(void);
void* memcpy(void*, const void*, unsigned long);
int strncmp(const char* a, const char* b, unsigned long n);
extern char lbl_801EB9A8[];
extern char lbl_801EBABC[];
extern char lbl_801EBAC4[];
extern int lbl_8027F8E4;
extern int lbl_8027F8E8;
extern int lbl_8027F8EC;
extern int lbl_8027F8F0;
int fn_801B2514(char* ctx);
int fn_801B2468(char* ctx);
}

static inline u32 slw(u32 x, int n) { return (n & 0x20) ? 0u : (x << (n & 31)); }
static inline u32 srw(u32 x, int n) { return (n & 0x20) ? 0u : (x >> (n & 31)); }
static inline int w32(const void* b, int off) { return *(const int*)((const char*)b + off); }
static inline void setW(void* b, int off, int v) { *(int*)((char*)b + off) = v; }
static inline void setPtr(void* b, int off, void* v) { *(void**)((char*)b + off) = v; }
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

// Dispatch table at lbl_801EB9A8, read by byte offset as retail does.
static inline u32 tb(u32 off) { return *(u32*)(lbl_801EB9A8 + off); }

extern "C" {

// Retail fn_801B5C74: read self+0x278 into *out, or fail through fn_801B57D4.
int fn_801B5C74(void* self, u32* out) {
    if (fn_801B7C28(self) != 0) {
        return fn_801B57D4(0, (int)0xFF03020D);
    }
    *out = (u32)w32(self, 0x278);
    return 0;
}

// Retail fn_801B5CD4: copy the 0x50-byte block at self+0x1D0 to dst.
int fn_801B5CD4(void* self, void* dst) {
    if (fn_801B7C28(self) != 0) {
        return fn_801B57D4(0, (int)0xFF03020C);
    }
    struct Info { int w[20]; };  // copied as a struct, not through memcpy
    *(Info*)dst = *(Info*)((char*)self + 0x1D0);
    return 0;
}

// Retail fn_801B5D50: decode one header group from the window. Each code
// is read as a 1-bit flag and, when set, a 9-bit value; the loop ends on a
// clear flag, then the consumed range goes back through the stream.
void fn_801B5D50(void* self, void* stream) {
    char* S = (char*)self;
    u32 sp8[2];
    u32 r0, r3, r4, r28, r30, r31;
    int r29;

    sGet(stream, 1, 0x7FFFFFFF, S + 0x12C8);
    r0 = (u32)w32(S, 0x12C8);
    r28 = r0 & ~3u;
    r0 -= r28;
    r3 = LD(r28);
    r29 = (int)(r0 << 3);
    r4 = LD(r28 + 4);
    r28 += 8;
    r3 = slw(r3, r29);
    if (r29 >= 0x20) {
        r29 -= 0x20;
        r3 = slw(r4, r29);
        r4 = LD(r28);
        r28 += 4;
    }
    if (r29 != 0) {
        r31 = slw(r4, r29);
        r0 = r3 | srw(r4, 0x20 - r29);
    } else {
        r0 = r3;
        r31 = r4;
    }
    setW(S, 0x308, (int)((((r0 & 0xFF) - 1) * (u32)w32(S, 0x1D8)) - 1));
    r30 = LD(r28);
    r28 += 4;
    if (r29 >= 0x1B) {
        r29 -= 0x1B;
        if (r29 == 0) {
            setW(S, 0x2BC, (int)(r31 >> 27));
            r31 = r30;
        } else {
            r31 |= srw(r30, 5 - r29);
            setW(S, 0x2BC, (int)(r31 >> 27));
            r31 = slw(r30, r29);
        }
        r30 = LD(r28);
        r28 += 4;
    } else {
        setW(S, 0x2BC, (int)(r31 >> 27));
        r31 <<= 5;
        r29 += 5;
    }
    fn_801B48B8(S + 0x2C0);
    fn_801B48B8(S + 0x2E4);
    fn_801B48A4(S);
    for (;;) {
        if ((r31 >> 31) == 0) {
            r29 += 1;
            if (r29 >= 0x20) {
                r29 -= 0x20;
                r28 += 4;
            }
            break;
        }
        r29 += 9;
        if (r29 >= 0x20) {
            r29 -= 0x20;
            r31 = slw(r30, r29);
            r30 = LD(r28);
            r28 += 4;
        } else {
            r31 <<= 9;
        }
        {
            int lim = (int)(r28 + (u32)((r29 + 7) >> 3) - 8 - (u32)w32(S, 0x12C8));
            if (w32(S, 0x12CC) <= lim) {
                return;
            }
        }
    }
    {
        int t = r29 & 7;
        setW(S, 0x12D0, t);
        t = r29 - t;
        r4 = r28 + (u32)((t + 7) >> 3) - 8 - (u32)w32(S, 0x12C8);
        fn_801AB328(S + 0x12C8, (int)r4, S + 0x12C8, sp8);
    }
    sSlot(stream, 0x20, 0, S + 0x12C8);
    sSlot(stream, 0x1C, 1, sp8);
    ((void (*)(void*, void*))(*(void**)(S + 0x294)))(self, stream);
}

// Retail fn_801B5F78: get a range (mode, n), put it back (head when mode is
// 0, tail otherwise), return its count. r5 passes through from the caller.
int fn_801B5F78(void* stream, int mode, int n) {
    u32 rng[2];
    sGet(stream, mode, n, rng);
    sSlot(stream, 0x20, mode == 0, rng);
    return (int)rng[1];
}

// Retail fn_801B5FE4: the header loop. Restart flag at self+0x12C0 is
// consumed first; then ranges are read until a short one, split at the
// marker found by fn_801B524C, and fn_801B5D50 runs while the tag bit is set.
int fn_801B5FE4(void* self, void* stream) {
    char* S = (char*)self;
    u32 rA[2], rB[2], rC[2];
    int r30 = 0;
    int r25 = 0;
    int r4 = 0;
    u32 r26;

    setW(S, 0x12F4, w32(S, 0x1AC));
loop_top:
    {
        int flag = w32(S, 0x12C0);
        r4 = w32(S, 0x194);
        if (flag != 0) {
            setW(S, 0x12C0, 0);
            setW(S, 0x12C4, w32(S, 0x12C4) + 1);
            setW(S, 0x22C, w32(S, 0x22C) + 1);
            if (r4 == 0) {
                r30 = -2;
                goto tail;
            }
            setW(S, 0x230, w32(S, 0x230) + 1);
        }
        r30 = (r4 == 0) ? -2 : -3;
    }
    for (;;) {
        sGet(stream, 1, 0x7FFFFFFF, rA);
        if ((int)rA[1] < 4) {
            sSlot(stream, 0x1C, 1, rA);
            r25 = 0;
            break;
        }
        r26 = fn_801B524C(rA[0], (int)rA[1], -1);
        if (r26 == 0) {
            fn_801AB328(rA, (int)rA[1] - 3, rA, rB);
            sSlot(stream, 0x20, 0, rA);
            sSlot(stream, 0x1C, 1, rB);
            continue;
        }
        r25 = fn_801B5438(r26);
        fn_801AB328(rA, (int)(r26 - rA[0]), rA, rB);
        sSlot(stream, 0x20, 0, rA);
        sSlot(stream, 0x1C, 1, rB);
        break;
    }
    // Retail has a 4-byte header-restart block here (0x6194) that is never
    // taken: its gate is `clrrwi. r0, r25, 0`, which is r25 itself and is
    // non-zero on this path. Omitted.
    if (r25 != 0) {
        r30 = 0;
    }
tail:
    if (r30 != 0) {
        return fn_801B57D4((int)(u32)self, r30);
    }
    sGet(stream, 1, 0x7FFFFFFF, rC);
    sSlot(stream, 0x1C, 1, rC);
    if ((int)rC[1] < 4) {
        return 0;
    }
    if (fn_801B5438(rC[0]) & 1) {
        fn_801B5D50(self, stream);
        goto loop_top;
    }
    return 0;
}

// Retail fn_801B6274: the stream-only variant of the header loop.
int fn_801B6274(void* stream) {
    u32 A[2], B[2];
    int r30 = 0;
    u32 r31;

loop_top:
    sGet(stream, 1, 0x7FFFFFFF, A);
    if ((int)A[1] < 4) {
        sSlot(stream, 0x1C, 1, A);
        return 0;
    }
    r31 = fn_801B524C(A[0], (int)A[1], -1);
    if (r31 == 0) {
        fn_801AB328(A, (int)A[1] - 3, A, B);
        sSlot(stream, 0x20, 0, A);
        sSlot(stream, 0x1C, 1, B);
        goto loop_top;
    }
    r30 = fn_801B5438(r31);
    fn_801AB328(A, (int)(r31 - A[0]), A, B);
    sSlot(stream, 0x20, 0, A);
    sSlot(stream, 0x1C, 1, B);
    return r30;
}

// Retail fn_801B63C8: scan the tagged records of a header block, store the
// IDCPREC and STCCODE values and pick the two codec callbacks.
int fn_801B63C8(void* self, const char* buf, int len) {
    char* S = (char*)self;
    int r31 = 0;
    int r25 = 0;
    int lim = len - 4;

    while (r25 < lim) {
        const char* p = buf + r25 + 4;
        if (strncmp(p, lbl_801EBABC, 7) == 0) {
            if (fn_8007DEFC((void*)(p + 0x10)) == 0) {
                setW(S, 0x12E4, 0);
            } else {
                setW(S, 0x12E4, 3);
            }
        }
        if (strncmp(p, lbl_801EBAC4, 7) == 0) {
            setW(S, 0x12D8, fn_8007DEFC((void*)(p + 0x10)));
            setW(S, 0x12DC, fn_8007DEFC((void*)(p + 0x18)));
            setW(S, 0x12E0, fn_8007DEFC((void*)(p + 0x20)));
        }
        if (fn_801B5438((u32)p) != 0) {
            break;
        }
        r25 += 1;
    }
    if (w32(S, 0x12E4) == 0) {
        setPtr(S, 0x12E8, (void*)fn_801C1CBC);
        setW(S, 0x12F8, lbl_8027F8F0);
        setW(S, 0x12FC, lbl_8027F8EC);
    } else {
        setPtr(S, 0x12E8, (void*)fn_801C5EEC);
        setW(S, 0x12F8, lbl_8027F8E8);
        setW(S, 0x12FC, lbl_8027F8E4);
    }
    if (w32(S, 0x12D8) == 8) {
        r31 = -1;
    } else {
        if (w32(S, 0x12E4) == 0) {
            setPtr(S, 0x12E8, (void*)fn_801C1CBC);
        } else {
            setPtr(S, 0x12E8, (void*)fn_801C5EEC);
        }
        setPtr(S, 0x12EC, (void*)fn_801BD824);
    }
    return r31;
}

// Retail fn_801B6554: split `len` bytes of buf between the per-kind stream
// object (entry at self + kind*12 + 0x1308) and the optional copy buffer.
int fn_801B6554(void* self, const char* buf, int len) {
    char* S = (char*)self;
    int r30 = 0;
    int r31 = 0;
    int r24 = 4;
    int r28;
    int kind = w32(S, 0x1304);
    u32 sp10[2], sp8[2];

    while (r24 < len - 3) {
        if (fn_801B5438((u32)(buf + r24)) != 0) {
            break;
        }
        r24 += 1;
    }
    if (r24 == len - 3) {
        r31 = -1;
    }
    r28 = r24;
    if (kind == 1) {
        r30 = fn_801B63C8(S, buf, r24);
    }
    {
        char* entry = S + kind * 12;
        void* st = (void*)LD(entry + 0x1308);
        if (st != 0) {
            sGet(st, 0, r28, sp10);
            memcpy((void*)sp10[0], buf, sp10[1]);
            sSlot(st, 0x20, 1, sp10);
            if ((int)sp10[1] < r28) {
                sGet(st, 0, r28 - (int)sp10[1], sp8);
                memcpy((void*)sp8[0], buf + sp10[1], sp8[1]);
                sSlot(st, 0x20, 1, sp8);
            }
            {
                void (*cb)(void*, int) = (void (*)(void*, int))LD(entry + 0x130C);
                if (cb != 0) {
                    cb((void*)LD(entry + 0x1310), kind);
                }
            }
        }
    }
    if (kind == 3 && LD(S + 0x1338) != 0) {
        int n = w32(S, 0x133C);
        if (r28 < n) {
            n = r28;
        }
        setW(S, 0x1340, n);
        memcpy((void*)LD(S + 0x1338), buf, (unsigned long)n);
    }
    return (r30 != 0) ? r30 : r31;
}

// Retail fn_801B670C: parse the picture-header fields of the window into the
// decoder context and install the dispatch table; returns 0, or -3 when the
// window runs out before the end of the header.
int fn_801B670C(void* self, void* stream) {
    char* S = (char*)self;
    u32 r0, r3, r5, r6, r7, r8, r9, r27, r28;
    int r4;
    u32 sp8[2];

    setW(S, 0x1304, 3);
    sGet(stream, 1, 0x7FFFFFFF, S + 0x12C8);

    r0 = (u32)w32(S, 0x12C8);
    r7 = r0 & ~3u;
    r0 -= r7;
    r3 = LD(r7 + 4);
    r4 = (int)(r0 << 3);
    r7 += 8;
    if (r4 >= 0x20) {
        r3 = LD(r7);
        r7 += 4;
        r4 -= 0x20;
    }
    r6 = slw(r3, r4);
    r0 = LD(r7);
    r7 += 4;
    if (r4 < 0x16) {
        setW(S, 0x1E4, (int)(r6 >> 22));
        r3 = slw(r6, 10);
        r4 += 10;
    } else {
        r4 -= 0x16;
        if (r4 == 0) {
            setW(S, 0x1E4, (int)(r6 >> 22));
            r3 = r0;
        } else {
            setW(S, 0x1E4, (int)((r6 | srw(r0, 10 - r4)) >> 22));
            r3 = slw(r0, r4);
        }
        r0 = LD(r7);
        r7 += 4;
    }
    if (r4 < 0x1D) {
        r5 = r3 >> 29;
        r3 <<= 3;
        r4 += 3;
    } else {
        r4 -= 0x1D;
        if (r4 == 0) {
            r5 = r3 >> 29;
            r3 = r0;
        } else {
            r3 |= srw(r0, 3 - r4);
            r5 = r3 >> 29;
            r3 = slw(r0, r4);
        }
        r0 = LD(r7);
        r7 += 4;
    }
    setW(S, 0x1E8, (int)r5);
    if (r4 < 0x10) {
        setW(S, 0x28C, (int)(r3 >> 16));
        r3 <<= 16;
        r4 += 0x10;
    } else {
        r4 -= 0x10;
        if (r4 == 0) {
            setW(S, 0x28C, (int)(r3 >> 16));
            r3 = r0;
        } else {
            r3 = (r3 | srw(r0, 0x10 - r4)) >> 16;
            setW(S, 0x28C, (int)r3);
            r3 = slw(r0, r4);
        }
        r0 = LD(r7);
        r7 += 4;
    }
    r9 = (u32)w32(S, 0x1E8);
    if (r9 == 2 || r9 == 3) {
        setW(S, 0x2C0, (int)(r3 >> 31));
        if (r4 == 0x1F) {
            r3 = r0;
            r0 = LD(r7);
            r4 = 0;
            r7 += 4;
        } else {
            r3 <<= 1;
            r4 += 1;
        }
        if (r4 < 0x1D) {
            r8 = r3 >> 29;
            r3 <<= 3;
            r4 += 3;
        } else {
            r4 -= 0x1D;
            if (r4 == 0) {
                r8 = r3 >> 29;
                r3 = r0;
            } else {
                r3 |= srw(r0, 3 - r4);
                r8 = r3 >> 29;
                r3 = slw(r0, r4);
            }
            r0 = LD(r7);
            r7 += 4;
        }
        r8 -= 1;
        setW(S, 0x2C4, (int)r8);
        setW(S, 0x2C8, (int)(0x1B - r8));
        setW(S, 0x2CC, (int)slw(1, (int)r8));
    }
    if (r9 == 3) {
        setW(S, 0x2E4, (int)(r3 >> 31));
        if (r4 == 0x1F) {
            r3 = r0;
            r0 = LD(r7);
            r4 = 0;
            r7 += 4;
        } else {
            r3 <<= 1;
            r4 += 1;
        }
        if (r4 < 0x1D) {
            r8 = r3 >> 29;
            r3 <<= 3;
            r4 += 3;
        } else {
            r4 -= 0x1D;
            if (r4 == 0) {
                r8 = r3 >> 29;
                r3 = r0;
            } else {
                r3 |= srw(r0, 3 - r4);
                r8 = r3 >> 29;
                r3 = slw(r0, r4);
            }
            r0 = LD(r7);
            r7 += 4;
        }
        r8 -= 1;
        setW(S, 0x2E8, (int)r8);
        setW(S, 0x2EC, (int)(0x1B - r8));
        setW(S, 0x2F0, (int)slw(1, (int)r8));
    }

    // Dispatch table entries for the picture type in r9.
    {
        u32 a6 = (u32)w32(S, 0x1A8);
        u32 a27 = (u32)w32(S, 0x1A0);
        u32 a8 = 3 - a6;
        u32 a9, r12, r28x, r5x;
        a6 = a6 - 3;
        a6 = a8 | a6;
        r28 = r9 << 2;
        a8 = a6 >> 31;
        a9 = a8 * 0x14;
        setW(S, 0x294, (int)tb(r28));
        r12 = a9 + r28;
        setW(S, 0x298, (int)tb(0x14 + r12));
        r5x = a27 * 0x28;
        setPtr(S, 0x29C, (void*)fn_801B2514);
        setPtr(S, 0x2A0, (void*)fn_801B2468);
        r28x = r5x + a9 + r28;
        setW(S, 0x2A4, (int)tb(0x4C + r28x));
        setW(S, 0x2AC, (int)tb(0xC4 + r12));
        setW(S, 0x2B0, (int)tb(0x9C + r12));
        setW(S, 0x2B4, (int)tb(0xEC + r12));
        setW(S, 0x2A8, w32(S, 0x2B0));
    }

    // Bit loop: each code reads a flag bit and a 9-bit value from the window.
    for (;;) {
        if ((r3 >> 31) == 0) {
            r4 += 1;
            if (r4 >= 0x20) {
                r4 -= 0x20;
                r7 += 4;
            }
            break;
        }
        r4 += 9;
        if (r4 >= 0x20) {
            r4 -= 0x20;
            r3 = slw(r0, r4);
            r0 = LD(r7);
            r7 += 4;
        } else {
            r3 <<= 9;
        }
        {
            int lim = (int)(r7 + (u32)((r4 + 7) >> 3) - 8 - (u32)w32(S, 0x12C8));
            if (w32(S, 0x12CC) <= lim) {
                return -3;
            }
        }
    }
    {
        int t = r4 & 7;
        setW(S, 0x12D0, t);
        t = r4 - t;
        r4 = (int)(r7 + (u32)((t + 7) >> 3) - 8 - (u32)w32(S, 0x12C8));
        fn_801AB328(S + 0x12C8, r4, S + 0x12C8, sp8);
    }
    sSlot(stream, 0x20, 0, S + 0x12C8);
    sSlot(stream, 0x1C, 1, sp8);
    return 0;
}

}  // extern "C"
