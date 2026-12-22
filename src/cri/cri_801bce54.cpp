// CRI MPS/GC image-copy block (.text 0x801BCE54..0x801BD700): six-plane
// scatter copies and the setup wrappers around them. The surrounding
// 0x801AF290..0x801E6100 range is CRI middleware (docs/CENSUS.md).
// Flags: cflags_engine in configure.py (GC/2.7).
//
// All `self` pointers are the large CRI work structs the wrappers index
// with fixed offsets; fields are reached through char* arithmetic because
// the struct layouts are not recovered. Retail symbol names are kept.

extern "C" void fn_801BCA5C(void* desc, void* table, int flags);
extern "C" void fn_801BCE54(void* desc, void* table, int flags);
extern "C" void fn_801BD0D0(void* self, void* arg, void* out, void* geom, void* rect);
extern "C" void fn_801BD498(void* src, void* table, int unused);

extern "C" {
extern void* lbl_8027F920[];
extern void* lbl_8027F940[];
}

typedef void (*CriInitFn)(void* self, void* arg, void* out, void* geom, void* rect);
typedef void (*CriStepFn)(void* ctx, int value);

static inline int wordAt(const void* base, int off) {
    return *(const int*)((const char*)base + off);
}
static inline void setWord(void* base, int off, int value) {
    *(int*)((char*)base + off) = value;
}
static inline short halfAt(const void* base, int off) {
    return *(const short*)((const char*)base + off);
}
static inline unsigned char* bytePtrAt(void* base, int off) {
    return (unsigned char*)base + off;
}

// The unsigned-byte store of a quantized psq_st.
static inline unsigned char clampU8(int v) {
    return (unsigned char)(v < 0 ? 0 : v > 255 ? 255 : v);
}

// Retail fn_801BCE54: for each of the six planes, either copy the 0x40-byte
// source chunk to the plane destination (sign bit of `flags` clear) or add
// the 0x80-byte s16 residual with saturation (sign bit set). `flags` is
// shifted left after every plane, so successive sign bits pick the mode.
// Plane destinations/strides come from table entries starting at table+4:
// {dst, stride} pairs. Retail uses lfd/stfd for the copy and paired-single
// adds for the add path; the plain loops below are behaviourally the same
// copies/saturating adds.
extern "C" void fn_801BCE54(void* desc, void* table, int flags) {
    unsigned char* addSrc = *(unsigned char**)((char*)desc + 4);
    unsigned char* src = *(unsigned char**)((char*)desc + 8);
    int plane;
    for (plane = 0; plane < 6; plane++) {
        unsigned char* dst = *(unsigned char**)((char*)table + 4 + plane * 8);
        int stride = wordAt(table, 4 + plane * 8 + 4);
        int j, k;
        if (flags >= 0) {
            int maskedStride = stride & ~7;
            for (j = 0; j < 8; j++) {
                for (k = 0; k < 8; k++) {
                    dst[j * maskedStride + k] = src[j * 8 + k];
                }
            }
        } else {
            for (j = 0; j < 8; j++) {
                unsigned char* d = dst + j * stride;
                unsigned char* s1 = src + j * 8;
                short* s2 = (short*)addSrc + j * 8;
                for (k = 0; k < 8; k++) {
                    d[k] = clampU8(s1[k] + s2[k]);
                }
            }
        }
        src += 0x40;
        addSrc += 0x80;
        flags <<= 1;
    }
}

// Retail fn_801BD0D0: calls the work struct's init hook at +0x290 with the
// word at +0x308, then fills the step context at self+0xCC (fields +0x18,
// +0x20, +0x24, +0x28) three times and dispatches through the function
// tables at lbl_8027F920/lbl_8027F940, indexed by the count at self+0x19C
// and the low bits of the halved rectangle words at rect+0x18/+0x1C.
extern "C" void fn_801BD0D0(void* self, void* arg, void* out, void* geom, void* rect) {
    char* ctx = (char*)self + 0xCC;
    short gE = halfAt(geom, 0xE);
    short gC = halfAt(geom, 0xC);
    int count;
    int w6, w9;
    int halves6, halves9;
    int sumA, sumB;
    int tail;

    ((CriInitFn)(void*)wordAt(self, 0x290))(self, (void*)wordAt(self, 0x308), out, geom, rect);

    w6 = wordAt(rect, 0x18);
    w9 = wordAt(rect, 0x1C);
    count = wordAt(self, 0x19C);

    halves6 = w6 / 2;
    halves9 = w9 / 2;
    sumA = wordAt(out, 0) + (halves6 >> 1) + ((halves9 >> 1) >> 1) * gC;
    sumB = wordAt(out, 4) + (w6 >> 1) + (w9 >> 1) * gE;
    tail = gC + ((halves6 & 1) & count);

    setWord(ctx, 0x20, gC);
    setWord(ctx, 0x18, (int)arg);
    setWord(ctx, 0x24, wordAt(geom, 0) + sumA);
    setWord(ctx, 0x28, wordAt(geom, 0) + sumA + tail);
    ((CriStepFn)lbl_8027F940[(count << 2) + (((halves9 >> 1) & 1) << 1) + (halves6 & 1)])(ctx, wordAt(geom, 0) + sumA);

    setWord(ctx, 0x18, (int)arg + 0x40);
    setWord(ctx, 0x24, wordAt(geom, 4) + sumA);
    setWord(ctx, 0x28, wordAt(geom, 4) + sumA + tail);
    ((CriStepFn)lbl_8027F940[(count << 2) + (((halves9 >> 1) & 1) << 1) + (halves6 & 1)])(ctx, wordAt(geom, 4) + sumA);

    setWord(ctx, 0x20, gE);
    setWord(ctx, 0x18, (int)arg + 0x80);
    setWord(ctx, 0x24, wordAt(geom, 8) + sumB);
    setWord(ctx, 0x28, wordAt(geom, 8) + sumB + ((w6 & 1) & count) + gE);
    ((CriStepFn)lbl_8027F920[(count << 2) + ((w9 & 1) << 1) + (w6 & 1)])(ctx, wordAt(geom, 8) + sumB);
}

// Shared plane-table fixups of the BD258/BD330/BD3E4/BD614 wrappers: derive
// the six destination pointers at self+0x120.. from the base words at
// self+0x264.. plus the three words the init hook left in `out`.
static inline void fixupPlanes(void* self, const int* out) {
    setWord(self, 0x124, wordAt(self, 0x264) + out[0]);
    setWord(self, 0x12C, wordAt(self, 0x268) + out[0]);
    setWord(self, 0x134, wordAt(self, 0x26C) + out[1]);
    setWord(self, 0x13C, wordAt(self, 0x134) + 8);
    setWord(self, 0x144, wordAt(self, 0x134) + (halfAt(self, 0x272) << 3));
    setWord(self, 0x14C, wordAt(self, 0x144) + 8);
}

// Retail fn_801BD258: two fn_801BD0D0 setups (rects at +0x234/+0x2C0 and
// +0x244/+0x2E4), the plane fixups, then fn_801BCA5C on the +0x110 block.
extern "C" void fn_801BD258(void* self) {
    int out[4];
    fn_801BD0D0(self, (void*)wordAt(self, 0x118), out, bytePtrAt(self, 0x234), bytePtrAt(self, 0x2C0));
    fn_801BD0D0(self, (void*)wordAt(self, 0x11C), out, bytePtrAt(self, 0x244), bytePtrAt(self, 0x2E4));
    fixupPlanes(self, out);
    fn_801BCA5C(bytePtrAt(self, 0x110), bytePtrAt(self, 0x120), wordAt(self, 0x314));
}

// Retail fn_801BD330: one fn_801BD0D0 setup (+0x244/+0x2E4), plane fixups,
// then fn_801BCE54 on the +0x110 block.
extern "C" void fn_801BD330(void* self) {
    int out[4];
    fn_801BD0D0(self, (void*)wordAt(self, 0x118), out, bytePtrAt(self, 0x244), bytePtrAt(self, 0x2E4));
    fixupPlanes(self, out);
    fn_801BCE54(bytePtrAt(self, 0x110), bytePtrAt(self, 0x120), wordAt(self, 0x314));
}

// Retail fn_801BD3E4: one fn_801BD0D0 setup (+0x234/+0x2C0), plane fixups,
// then fn_801BCE54 on the +0x110 block.
extern "C" void fn_801BD3E4(void* self) {
    int out[4];
    fn_801BD0D0(self, (void*)wordAt(self, 0x118), out, bytePtrAt(self, 0x234), bytePtrAt(self, 0x2C0));
    fixupPlanes(self, out);
    fn_801BCE54(bytePtrAt(self, 0x110), bytePtrAt(self, 0x120), wordAt(self, 0x314));
}

// Retail fn_801BD614: calls the work struct's init hook at +0x290 directly
// (geometry at +0x264), fixing up the plane table, then fn_801BD498 from
// +0x340. The hook's fifth argument is whatever r7 the caller left: retail
// never sets it, so it is forwarded from this function's own r7 (`last`).
extern "C" void fn_801BD614(void* self, void* unused1, void* unused2, void* unused3, void* last) {
    int out[4];
    (void)unused1;
    (void)unused2;
    (void)unused3;
    ((CriInitFn)(void*)wordAt(self, 0x290))(self, (void*)wordAt(self, 0x308), out, bytePtrAt(self, 0x264), last);
    fixupPlanes(self, out);
    fn_801BD498(bytePtrAt(self, 0x340), bytePtrAt(self, 0x120), wordAt(self, 0x40));
}

// Retail fn_801BD498: store six 8x8 s16 blocks into the plane destinations
// from the table at `table`+4 ({dst, stride} pairs), clamped to bytes.
// Retail uses GQR3 paired-single loads (s16) and stores (u8).
extern "C" void fn_801BD498(void* srcIn, void* table, int unused) {
    (void)unused;
    short* src = (short*)srcIn;
    char* entry = (char*)table + 4;
    int plane = 6;
    do {
        unsigned char* dst = *(unsigned char**)entry;
        int stride = wordAt(entry, 4);
        int row, k;
        entry += 8;
        for (row = 0; row < 8; row++) {
            for (k = 0; k < 8; k++) {
                dst[k] = clampU8(src[k]);
            }
            dst += stride;
            src += 8;
        }
        plane--;
    } while (plane > 0);
}

// Retail fn_801BD6D8: installs the paired-single quantizers the copy loops
// above use (GQR4 = U8/U8, GQR3 = S16 load/U8 store, GQR5 = the same with
// scale -1: loads double, stores halve). SPR writes have no C form, hence the asm body.
extern "C" asm void fn_801BD6D8(void) {
    nofralloc
    li r0, 4
    oris r0, r0, 4
    mtspr GQR4, r0
    li r0, 4
    oris r0, r0, 7
    mtspr GQR3, r0
    li r0, 0x3F04
    oris r0, r0, 0x3F07
    mtspr GQR5, r0
    blr
}
