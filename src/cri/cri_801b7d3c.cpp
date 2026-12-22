// CRI MPS/GC block (.text 0x801B7D3C..0x801B999C), in the CRI middleware
// range 0x801AF290..0x801E6100 (docs/CENSUS.md), before the six-plane
// copies of cri_801bce54.cpp. Flags: cflags_engine in configure.py.
//
// Two large work structs are addressed by fixed offsets (the layouts are
// not recovered), reached through char* arithmetic as in the neighbouring
// CRI units: the per-slot struct at lbl_8027E264 (count at +0x54, pool at
// +0x58, HID2-derived cache word at +0x48) and the global at lbl_8027DE50
// (sub-struct at +0x414).
//
// The four image kernels (fn_801B85A0..fn_801B8DEC) share the context
// layout +0x18 dst, +0x20 row stride, +0x24 first source, +0x28 second
// source, and each processes an 8x8 byte block into a linear 0x40-byte
// destination. Retail dispatches on source alignment (src&3, or src&7 for
// the copy) only to pick load widths for its SWAR averaging / unaligned
// copies; the byte semantics are identical in every case (the copy's
// src&7==2/6 case also masks the stride with &~1, preserved below). The
// retail dcbt prefetches have no semantic effect and are omitted.
//
// Cache handling: retail guards its dcbi (invalidate) loops with bit
// 0x10000000 of the HID2-derived word; those are written here as
// DCInvalidateRange calls under the same guard (a no-op in the port).
// The paired dcbz_l loops that zero memory are kept as memset under the
// same guard. All kernel access is byte-wise, so nothing here depends on
// the GameCube byte order.

extern "C" int fn_801B57D4(int kind, int code);
extern "C" void fn_801B58E8(void* arg);
extern "C" void fn_801B5B34(void);
extern "C" void fn_801B06BC(void* dst);
extern "C" void fn_801B06E4(void* out);
extern "C" void fn_801B07E8(void);
extern "C" void fn_801B2160(void* arg);
extern "C" void fn_801B3CC0(void* arg);
extern "C" void fn_801B5904(void* arg);
extern "C" void fn_801B7BF8(void* self, int arg1, int arg2);
extern "C" void fn_801B7C0C(void* self, int index, int arg2, int arg3, int arg4);
extern "C" void* fn_801B7E38(void* self);
extern "C" void fn_801BC0B0(void* arg);
extern "C" int fn_801BC2DC(void);
extern "C" void fn_801BD798(void);
extern "C" void fn_801CB2EC(void* arg);
extern "C" int fn_801CB2F0(void);
extern "C" void fn_801CB2F8(void);
extern "C" void fn_801CB2FC(void);
extern "C" void fn_801DE254(void* dst, const void* src, int size);
extern "C" void fn_801DE318(void* dst, int value, int words);
extern "C" void DCInvalidateRange(void* addr, int size);
extern "C" void fn_801BD824(void);
extern "C" void fn_801C1CBC(void);
extern "C" void* memset(void* dst, int value, unsigned long size);

extern "C" {
extern char lbl_8027DE50[];
extern char lbl_8027E264[];
extern void* lbl_8027E258;
extern int lbl_8027E254;
extern int lbl_8027F8C8;
extern int lbl_8027F8CC;
extern int lbl_8027F8D0;
extern int lbl_8027F8D4;
extern int lbl_8027F8D8;
extern int lbl_8027F8DC;
extern int lbl_8027F8E0;
extern int lbl_8027F8EC;
extern int lbl_8027F8F0;
extern char lbl_801EBAD0[];
extern const int lbl_801EBB24[];
extern const int lbl_801EBB68[];
extern int lbl_8027E2C8[];
extern unsigned char lbl_8027E4C8[];
}

static inline int wordAt(const void* base, int off) {
    return *(const int*)((const char*)base + off);
}
static inline void setWord(void* base, int off, int value) {
    *(int*)((char*)base + off) = value;
}
static inline unsigned char* ptrAt(void* base, int off) {
    return *(unsigned char**)((const char*)base + off);
}
static inline unsigned char* bytePtrAt(void* base, int off) {
    return (unsigned char*)base + off;
}

// HID2 (L2 cache configuration) has no C form; guard the asm so host
// builds read 0 (which clears the cache-guard bit below, as on hardware
// where the bit is not set).
static inline int hid2Value(void) {
    int v = 0;
#if defined(__MWERKS__)
    register int r = 0;
    asm { mfspr r, 920 }
    v = r;
#endif
    return v;
}

// Retail fn_801B7D3C: publish `self` at lbl_8027E258, validate the slot
// state at +0x188 (392) is 2, call fn_801CB2EC, invalidate 0x400 bytes at
// self when the HID2-derived word at lbl_8027E264+0x48 has bit 0x10000000
// set, then mark the slot state 1. Failures return fn_801B57D4's result;
// success returns 0.
extern "C" int fn_801B7D3C(void* self) {
    lbl_8027E258 = self;
    if (self == 0) {
        return fn_801B57D4(0, (int)0xFF030201);
    }
    if (wordAt(self, 392) != 2) {
        return fn_801B57D4(0, (int)0xFF030201);
    }
    fn_801CB2EC(self);
    if ((wordAt(lbl_8027E264, 0x48) & 0x10000000) != 0) {
        DCInvalidateRange(self, 0x400);
    }
    setWord(self, 392, 1);
    return 0;
}

// Retail fn_801B7E24: copy the two words at +0x90/+0x94 to the outputs.
extern "C" void fn_801B7E24(void* self, int* out1, int* out2) {
    *out1 = wordAt(self, 0x90);
    *out2 = wordAt(self, 0x94);
}

// Retail fn_801B7E38: initialise a work slot in place and return it.
// Fields are wired to the pool words at lbl_8027E264+0x50, the word
// globals at lbl_8027F8C8.., and fixed sub-blocks of the slot itself;
// then fn_801DE254 copies 16 bytes from lbl_8027E264 into +0x190, the
// +0x78 sub-block is zeroed by fn_801B06BC and wired, the +0x1D0.. table
// and the tail words at +0x12C0.. are filled, four fn_801B7C0C setups
// run, and the state at +0x188 becomes 2.
extern "C" void* fn_801B7E38(void* selfIn) {
    unsigned char* self = (unsigned char*)selfIn;
    int pool = wordAt(lbl_8027E264, 0x50);
    int i;

    setWord(self, 0x10, lbl_8027F8C8);
    setWord(self, 0x14, lbl_8027F8CC - 0x10);
    setWord(self, 0x18, lbl_8027F8D0 - 0x20);
    setWord(self, 0x1C, lbl_8027F8D4 - 0x20);
    setWord(self, 0x20, lbl_8027F8D8);
    setWord(self, 0x24, lbl_8027F8DC);
    setWord(self, 0x28, lbl_8027F8E0);
    setWord(self, 0x38, pool + 0x160);
    setWord(self, 0x3C, pool + 0x180);
    setWord(self, 0x2C, pool + 0x20);
    setWord(self, 0x30, pool);
    setWord(self, 0x34, pool + 0x60);
    setWord(self, 0x40, lbl_8027E254);
    setWord(self, 0x110, wordAt(self, 0x40));
    setWord(self, 0x114, (int)(unsigned long)(self + 0x340));
    setWord(self, 0x118, (int)(unsigned long)(self + 0xCC0));
    setWord(self, 0x11C, wordAt(self, 0x118) + 0x180);
    setWord(self, 0x324, (int)(unsigned long)(self + 0x440));
    setWord(self, 0x328, (int)(unsigned long)(self + 0x4C0));
    setWord(self, 0x32C, (int)(unsigned long)(self + 0x540));
    setWord(self, 0x330, (int)(unsigned long)(self + 0x5C0));
    setWord(self, 0x334, (int)(unsigned long)(self + 0x340));
    setWord(self, 0x338, (int)(unsigned long)(self + 0x3C0));
    setWord(self, 0x2B8, 0);
    setWord(self, 0x18C, 0);

    fn_801DE254(self + 0x190, lbl_8027E264, 0x10);
    fn_801B58E8(self + 0x220);
    fn_801B3CC0(self);

    fn_801B06BC(self + 0x78);
    setWord(self, 0x78 + 0x48, (int)(unsigned long)(self + 0xCC0));
    setWord(self, 0x78 + 0x2C, (int)(unsigned long)(self + 0x640));
    setWord(self, 0x78 + 0x30, (int)(unsigned long)(self + 0x324));

    for (i = 0; i < 13; i++) {
        setWord(self, 0x1D0 + i * 4, 0);
    }
    setWord(self, 0x204, 3);
    setWord(self, 0x208, 1);
    setWord(self, 0x20C, -1);
    setWord(self, 0x210, -1);
    setWord(self, 0x214, -1);
    setWord(self, 0x218, 1);
    setWord(self, 0x21C, 1);

    setWord(self, 0x12C0, 0);
    setWord(self, 0x12C4, 0);
    setWord(self, 0x12F8, lbl_8027F8F0);
    setWord(self, 0x12FC, lbl_8027F8EC);
    setWord(self, 0x12D4, 0);
    setWord(self, 0x12D8, 0);
    setWord(self, 0x12DC, 0);
    setWord(self, 0x12E0, 0);
    setWord(self, 0x12E4, 0);
    setWord(self, 0x12E8, (int)(unsigned long)&fn_801C1CBC);
    setWord(self, 0x12EC, (int)(unsigned long)&fn_801BD824);
    setWord(self, 0x12F4, wordAt(self, 0x1AC));

    for (i = 0; i < 4; i++) {
        fn_801B7C0C(self, i, 0, 0, 0);
    }
    fn_801B7BF8(self, 0, 0);
    setWord(self, 392, 2);
    return self;
}

// Retail fn_801B80A0: find the first pool slot (stride 0x2000 from the
// pointer at lbl_8027E264+0x58, count at +0x54) whose state at +0x188 is
// 1, zero its first 0x400 bytes under the HID2 guard (the dcbi+dcbz_l
// loop), initialise it with fn_801B7E38, stamp fn_801CB2F0's result at
// +0x1300 and return it; 0 when no slot is free.
extern "C" void* fn_801B80A0(void) {
    unsigned char* g = (unsigned char*)lbl_8027E264;
    unsigned char* cur = ptrAt(g, 0x58);
    unsigned char* found = 0;
    void* result;
    int count = wordAt(g, 0x54);
    int i;
    for (i = 0; i < count; i++) {
        if (wordAt(cur, 392) == 1) {
            found = cur;
            break;
        }
        cur += 0x2000;
    }
    if (found == 0) {
        return 0;
    }
    if ((wordAt(g, 0x48) & 0x10000000) != 0) {
        memset(found, 0, 0x400);
    }
    result = fn_801B7E38(found);
    setWord(result, 0x1300, fn_801CB2F0());
    return result;
}

// Retail fn_801B81AC: call fn_801CB2F8, then invalidate 0xB60 bytes at
// the pool pointer (lbl_8027E264+0x50) under the HID2 guard.
extern "C" void fn_801B81AC(void) {
    fn_801CB2F8();
    if ((wordAt(lbl_8027E264, 0x48) & 0x10000000) != 0) {
        DCInvalidateRange((void*)(unsigned long)wordAt(lbl_8027E264, 0x50), 0xB60);
    }
}

// Retail fn_801B822C: validate the build (the 832-byte check, fn_801BC2DC,
// the 0x2000 size check and the 0x5A5A5A5A magic at lbl_801EBB24+0x40;
// failures trap unless the fn_801B57D4 result maps to 0xFF05), allocate
// the aligned work buffer with fn_801DE318, zero 0xB60 bytes of it under
// the HID2 guard, copy the 16-byte config at lbl_801EBB24 into the
// sub-struct at lbl_8027DE50+0x414, wire the sub-struct and the work
// block (fn_801B5904/fn_801BC0B0/fn_801B2160/fn_801BD798), fill the
// 0x400-byte table at +4 with 0x180 zeros, bytes 0..255 and 0x180 0xFF
// bytes, copy 256 bytes of it into the work block when present, mark
// every 0x2000-spaced slot's +0x188 word 1 (retail unrolls this by 8),
// then fn_801B07E8/fn_801B06E4/fn_801CB2FC and return 0.
extern "C" int fn_801B822C(int arg0, int arg1) {
    unsigned char* g = (unsigned char*)lbl_8027DE50;
    unsigned char* sub = g + 0x414;
    unsigned char* work;
    unsigned char* table;
    unsigned char* slotBase;
    int err;
    int sp8;
    int flags;
    int alloc;
    int count;
    int i;

    setWord(g, 0x470, (int)(unsigned long)lbl_801EBAD0);
    if ((832 & 31) != 0) {
        err = fn_801B57D4(0, (int)0xFF03FF01);
    } else if (fn_801BC2DC() != 0) {
        err = fn_801B57D4(0, (int)0xFF03FF03);
    } else if (0x2000u > 0x2000u) {
        err = fn_801B57D4(0, (int)0xFF03FF01);
    } else if ((unsigned int)(wordAt(lbl_801EBB24, 0x40) + (int)0xA5A60000) != 0x5A5Au) {
        err = fn_801B57D4(0, (int)0xFF03FF02);
    } else {
        err = 0;
    }
    if (err != 0) {
        if ((unsigned int)(err + 0xFD0000) != 0xFF05u) {
            for (;;) {
            }
        }
        return err;
    }

    sp8 = hid2Value();
    if (wordAt(g, 0) == 0) {
        sp8 &= ~0x10000000;
    }
    setWord(sub, 0x48, sp8);
    flags = arg1;
    if (wordAt(sub, 0x44) != 0) {
        flags |= 0x02000000;
    }
    alloc = (flags + 31) & ~31;
    fn_801DE318((void*)(unsigned long)alloc, 0, ((arg0 << 13) + 0x2000) >> 2);
    work = (unsigned char*)(unsigned long)(alloc + (arg0 << 13) + 0x14A0);
    if ((wordAt(sub, 0x48) & 0x10000000) != 0) {
        memset(work, 0, 0xB60);
    }
    fn_801DE254(sub, lbl_801EBB24, 0x10);
    setWord(sub, 0x4C, alloc + (arg0 << 13));
    setWord(sub, 0x50, (int)(unsigned long)work);
    setWord(sub, 0x54, arg0);
    setWord(sub, 0x58, alloc);

    fn_801B5904(sub);
    fn_801B5B34();
    fn_801BC0B0(work + 0x1B0);
    fn_801B2160(work);
    fn_801BD798();

    table = g + 4;
    for (i = 0; i < 0x180; i++) {
        table[i] = 0;
    }
    for (i = 0; i < 0x100; i++) {
        table[0x180 + i] = (unsigned char)i;
    }
    for (i = 0; i < 0x180; i++) {
        table[0x280 + i] = 0xFF;
    }
    setWord(g, 0x404, (int)(unsigned long)(table + 0x180));
    if ((int)(unsigned long)(work + 0x760) != 0) {
        fn_801DE254(work + 0x760, table, 0x100);
        setWord(g, 0x404, (int)(unsigned long)(work + 0x8E0));
    }

    count = wordAt(sub, 0x54);
    slotBase = ptrAt(sub, 0x58);
    for (i = 0; i < count; i++) {
        setWord(slotBase + i * 0x2000, 392, 1);
    }

    fn_801B07E8();
    fn_801B06E4(work + 0x60);
    fn_801CB2FC();
    return 0;
}

// Retail fn_801B85A0: rounded 2x2 average out[k] =
// (a[k] + a[k+1] + b[k] + b[k+1] + 2) >> 2 over 8 rows of 8 bytes (the
// ninth source byte of each row is read), packed four bytes per word.
extern "C" void fn_801B85A0(void* ctx) {
    unsigned char* dst = ptrAt(ctx, 0x18);
    int stride = wordAt(ctx, 0x20);
    unsigned char* a = ptrAt(ctx, 0x24);
    unsigned char* b = ptrAt(ctx, 0x28);
    int t, k;
    for (t = 0; t < 8; t++) {
        unsigned char* d = dst + t * 8;
        unsigned char* sa = a + t * stride;
        unsigned char* sb = b + t * stride;
        for (k = 0; k < 8; k++) {
            d[k] = (unsigned char)((sa[k] + sa[k + 1] + sb[k] + sb[k + 1] + 2) >> 2);
        }
    }
}

// Retail fn_801B86D0: rounded horizontal neighbour average out[k] =
// (s[k] + s[k+1] + 1) >> 1 (retail's SWAR form
// (a&b) + (((a^b)&0xFEFEFEFE)>>1) + ((a^b)&0x01010101) per shifted word),
// 8 rows of 8 bytes dispatched on src&3 for load widths only.
extern "C" void fn_801B86D0(void* ctx) {
    unsigned char* dst = ptrAt(ctx, 0x18);
    int stride = wordAt(ctx, 0x20);
    unsigned char* s = ptrAt(ctx, 0x24);
    int t, k;
    for (t = 0; t < 8; t++) {
        unsigned char* d = dst + t * 8;
        unsigned char* row = s + t * stride;
        for (k = 0; k < 8; k++) {
            d[k] = (unsigned char)((row[k] + row[k + 1] + 1) >> 1);
        }
    }
}

// Retail fn_801B8ABC: rounded two-source average out[k] =
// (a[k] + b[k] + 1) >> 1, 8 rows of 8 bytes dispatched on src&3 for load
// widths only (both sources are shifted together in retail).
extern "C" void fn_801B8ABC(void* ctx) {
    unsigned char* dst = ptrAt(ctx, 0x18);
    int stride = wordAt(ctx, 0x20);
    unsigned char* a = ptrAt(ctx, 0x24);
    unsigned char* b = ptrAt(ctx, 0x28);
    int t, k;
    for (t = 0; t < 8; t++) {
        unsigned char* d = dst + t * 8;
        unsigned char* sa = a + t * stride;
        unsigned char* sb = b + t * stride;
        for (k = 0; k < 8; k++) {
            d[k] = (unsigned char)((sa[k] + sb[k] + 1) >> 1);
        }
    }
}

// Retail fn_801B8DEC: plain 8x8 byte copy from the strided source,
// dispatched on src&7 through jumptable_8022D878; the 2/6 cases use the
// stride masked with &~1 (preserved here), the rest use it unmasked.
extern "C" void fn_801B8DEC(void* ctx) {
    unsigned char* dst = ptrAt(ctx, 0x18);
    int stride = wordAt(ctx, 0x20);
    unsigned char* s = ptrAt(ctx, 0x24);
    int effStride = stride;
    int t, k;
    if (((int)(unsigned long)s & 7) == 2 || ((int)(unsigned long)s & 7) == 6) {
        effStride = stride & ~1;
    }
    for (t = 0; t < 8; t++) {
        unsigned char* d = dst + t * 8;
        unsigned char* row = s + t * effStride;
        for (k = 0; k < 8; k++) {
            d[k] = row[k];
        }
    }
}

// Retail fn_801B923C: copy the four words at lbl_801EBB68 to the output.
extern "C" void fn_801B923C(void* dst) {
    setWord(dst, 0, lbl_801EBB68[0]);
    setWord(dst, 4, lbl_801EBB68[1]);
    setWord(dst, 8, lbl_801EBB68[2]);
    setWord(dst, 12, lbl_801EBB68[3]);
}

// Retail fn_801B9268: fill the 128-word table at lbl_8027E2C8: the first
// 64 words are fixed quantizer constants, then runs of 16 words
// 0x50200, 16 words 0x50102 and 32 words 0x40101.
extern "C" void fn_801B9268(void) {
    int* tbl = lbl_8027E2C8;
    int i;
    tbl[0] = 0;
    tbl[1] = 0;
    tbl[2] = 0;
    tbl[3] = 0;
    tbl[4] = 0x64040;
    tbl[5] = 0x64040;
    tbl[6] = 0x64040;
    tbl[7] = 0x64040;
    tbl[8] = 0x80202;
    tbl[9] = 0x80202;
    tbl[10] = 0x80109;
    tbl[11] = 0x80109;
    tbl[12] = 0x80400;
    tbl[13] = 0x80400;
    tbl[14] = 0x80108;
    tbl[15] = 0x80108;
    tbl[16] = 0x70107;
    tbl[17] = 0x70107;
    tbl[18] = 0x70107;
    tbl[19] = 0x70107;
    tbl[20] = 0x70106;
    tbl[21] = 0x70106;
    tbl[22] = 0x70106;
    tbl[23] = 0x70106;
    tbl[24] = 0x70201;
    tbl[25] = 0x70201;
    tbl[26] = 0x70201;
    tbl[27] = 0x70201;
    tbl[28] = 0x70105;
    tbl[29] = 0x70105;
    tbl[30] = 0x70105;
    tbl[31] = 0x70105;
    tbl[32] = 0x9010D;
    tbl[33] = 0x90600;
    tbl[34] = 0x9010C;
    tbl[35] = 0x9010B;
    tbl[36] = 0x90203;
    tbl[37] = 0x90301;
    tbl[38] = 0x90500;
    tbl[39] = 0x9010A;
    {
        int* q = tbl + 40;
        for (i = 0; i < 8; i++) {
            *q++ = 0x60300;
        }
        for (i = 0; i < 8; i++) {
            *q++ = 0x60104;
        }
        for (i = 0; i < 8; i++) {
            *q++ = 0x60103;
        }
        for (i = 0; i < 16; i++) {
            *q++ = 0x50200;
        }
        for (i = 0; i < 16; i++) {
            *q++ = 0x50102;
        }
        for (i = 0; i < 32; i++) {
            *q++ = 0x40101;
        }
    }
}

// Retail fn_801B9530: fill the 0x400-byte table at lbl_8027E4C8 with
// shrinking runs: 256x 0x02, 256x 0x12, 256x 0x22, 128x 0x33, 64x 0x44,
// 32x 0x55, 16x 0x66, 8x 0x77, 4x 0x88, 2x 0x99, 1x 0xAA, 1x 0xBA.
extern "C" void fn_801B9530(void) {
    unsigned char* q = lbl_8027E4C8;
    int i;
    for (i = 0; i < 256; i++) {
        *q++ = 0x02;
    }
    for (i = 0; i < 256; i++) {
        *q++ = 0x12;
    }
    for (i = 0; i < 256; i++) {
        *q++ = 0x22;
    }
    for (i = 0; i < 128; i++) {
        *q++ = 0x33;
    }
    for (i = 0; i < 64; i++) {
        *q++ = 0x44;
    }
    for (i = 0; i < 32; i++) {
        *q++ = 0x55;
    }
    for (i = 0; i < 16; i++) {
        *q++ = 0x66;
    }
    for (i = 0; i < 8; i++) {
        *q++ = 0x77;
    }
    for (i = 0; i < 4; i++) {
        *q++ = 0x88;
    }
    for (i = 0; i < 2; i++) {
        *q++ = 0x99;
    }
    *q++ = 0xAA;
    *q = 0xBA;
}
