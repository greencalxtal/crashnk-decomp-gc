// REL unit .text 0x1F4130..0x1F49C4: VV fire particle pool methods.
//
// Pool object layout (offsets from retail): +0x00 vtable, +0x0C particle
// count, +0x10 copy of the count, +0x20 particle size (0x7C), +0x24 particle
// buffer, +0x50 free-list length, +0x54 free list (u32 per particle), +0x58
// per-particle birth stamp (float), +0x5C spawn interval, +0x60 emit timer,
// +0x64 emit period, +0x68 loop length, +0x6C clock, +0xF0 flag. The
// vtable slots used are +0x5C (get particle i) and +0x60 (put particle back).
// fn_1_1F455C advances a particle's three polynomial segments by the clock
// (Taylor shift of A + B*s + C*s^2 style coefficient triples). Retail writes
// dst[0x54] twice in the last segment; the first write is dead and kept.
//
// Names are local placeholders: only offsets, slots and call targets are
// verified from retail. Float constants are the retail .rodata values
// lbl_1_rodata_17488 (0.0), 1748C (1e9), 17490 (2.0).
//
// 1F455C and 1F4828 are EQUIVALENT (docs/EQUIVALENT.md); see the table there.

struct Pool;

struct Part {
    char pad0[0x54];
    float f54, f58, f5C, f60, f64, f68;
};

struct PoolVT {
    char pad[0x5C];
    Part* (*get)(Pool* self, unsigned int i);
    void (*put)(Pool* self, Part* p);
};

struct Pool {
    PoolVT* vt;            // 0x00
    char pad4[8];
    unsigned int count;    // 0x0C
    unsigned int count2;   // 0x10
    char pad14[0x0C];
    unsigned int partSize; // 0x20
    void* buf;             // 0x24
    char pad28[0x28];
    unsigned int nfree;    // 0x50
    unsigned int* freeList; // 0x54
    float* stamp;          // 0x58
    float f5C;
    float f60;
    float f64;
    float f68;
    float f6C;
    char pad70[0x80];
    unsigned char fF0;     // 0xF0
};

struct Desc {
    int a, b, c;           // 0x00
    float f0C, f10, f14;   // 0x0C
    unsigned char f18;     // 0x18
};

extern "C" {
extern const float lbl_1_rodata_17488;
extern const float lbl_1_rodata_1748C;
extern const float lbl_1_rodata_17490;
void* fn_8005A648(Pool* self, unsigned int size);
void fn_8005A814(Pool* self, void* block);
int fn_800CE068(Pool* self, int a, int b, int c, float f1, float f2);
void fn_800CE580(Pool* self, int count, int a, void* out, float t);
void fn_800CF36C(Pool* self);
void fn_1_1F49C4(Pool* self);
void fn_1_1F439C(Pool* self, unsigned int i);
int fn_1_1F42D0(Pool* self);
void fn_1_1F455C(Pool* self, Part* dst, float* src);
}

extern "C" void fn_1_1F4130(Pool* self, int a, int b, int c, float f1, float f2) {
    self->partSize = 0x7C;
    if (self->buf != 0) fn_8005A814(self, self->buf);
    self->buf = fn_8005A648(self, self->partSize * b);
    fn_800CE068(self, a, b, c, f1, f2);
}

extern "C" int fn_1_1F41CC(Pool* self, Desc* d) {
    if (self->count == 0) {
        self->partSize = 0x7C;
        if (self->buf != 0) fn_8005A814(self, self->buf);
        self->buf = fn_8005A648(self, self->partSize * d->b);
        int r = fn_800CE068(self, d->a, d->b, d->c, lbl_1_rodata_17488, lbl_1_rodata_1748C);
        self->count2 = self->count;
        self->freeList = (unsigned int*)fn_8005A648(self, self->count * 4);
        self->stamp = (float*)fn_8005A648(self, self->count * 4);
        self->f5C = d->f0C;
        self->f64 = d->f10;
        self->f68 = d->f14;
        self->fF0 = d->f18;
        fn_1_1F42D0(self);
        return r;
    }
    return 0;
}

extern "C" int fn_1_1F42D0(Pool* self) {
    unsigned int i = 0;
    self->nfree = 0;
    for (; i < self->count; i++) fn_1_1F439C(self, i);
    return 1;
}

extern "C" void fn_1_1F4330(Pool* self) {
    self->f6C = lbl_1_rodata_17488;
    self->f60 = lbl_1_rodata_17488;
    fn_800CF36C(self);
    unsigned int i = 0;
    self->nfree = i;
    for (; i < self->count; i++) fn_1_1F439C(self, i);
}

extern "C" void fn_1_1F439C(Pool* self, unsigned int i) {
    Part* p = self->vt->get(self, i);
    p->f54 = lbl_1_rodata_17488;
    p->f58 = lbl_1_rodata_17488;
    p->f5C = lbl_1_rodata_17488;
    p->f60 = lbl_1_rodata_17488;
    p->f64 = lbl_1_rodata_17488;
    p->f68 = lbl_1_rodata_17488;
    self->vt->put(self, p);
    self->stamp[i] = lbl_1_rodata_1748C;
    self->freeList[self->nfree] = i;
    self->nfree = self->nfree + 1;
}

extern "C" void fn_1_1F444C(Pool* self, float* src) {
    if (self->nfree == 0) {
        if (self->fF0 != 0) return;
        float big = lbl_1_rodata_1748C;
        unsigned int i = 0;
        self->nfree = 0;
        for (; i < self->count; i++) {
            self->stamp[i] = big;
            self->freeList[self->nfree] = i;
            self->nfree = self->nfree + 1;
        }
    }
    unsigned int idx = self->freeList[self->nfree - 1];
    Part* p = self->vt->get(self, idx);
    self->stamp[idx] = self->f6C;
    fn_1_1F455C(self, p, src);
    self->vt->put(self, p);
    self->nfree = self->nfree - 1;
}

extern "C" void fn_1_1F455C(Pool* self, Part* dst, float* s) {
    float* d = (float*)dst;
    float t = self->f6C + s[0];
    float t2x = lbl_1_rodata_17490 * t;
    float t2 = t * t;
    d[6] = s[7]; d[7] = s[8]; d[8] = s[9];
    d[3] = s[4] - s[7] * t2x; d[4] = s[5] - s[8] * t2x; d[5] = s[6] - s[9] * t2x;
    float a0 = s[1] - s[4] * t, a1 = s[2] - s[5] * t, a2 = s[3] - s[6] * t;
    d[0] = a0 + s[7] * t2; d[1] = a1 + s[8] * t2; d[2] = a2 + s[9] * t2;
    d[17] = s[18]; d[18] = s[19]; d[19] = s[20]; d[20] = s[21];
    d[13] = s[14] - s[18] * t2x; d[14] = s[15] - s[19] * t2x;
    d[15] = s[16] - s[20] * t2x; d[16] = s[17] - s[21] * t2x;
    float b0 = s[10] - s[14] * t, b1 = s[11] - s[15] * t;
    float b2 = s[12] - s[16] * t, b3 = s[13] - s[17] * t;
    d[9] = b0 + s[18] * t2; d[10] = b1 + s[19] * t2;
    d[11] = b2 + s[20] * t2; d[12] = b3 + s[21] * t2;
    d[25] = s[26]; d[26] = s[27];
    d[21] = s[24] - s[26] * t2x; d[22] = s[25] - s[27] * t2x;
    float c0 = s[22] - s[24] * t, c1 = s[23] - s[25] * t;
    d[21] = c0 + s[26] * t2;
    d[22] = c1 + s[27] * t2;
    d[27] = s[28]; d[28] = s[29]; d[29] = s[30]; d[30] = s[31];
}

extern "C" int fn_1_1F4828(Pool* self, float dt) {
    char out[8];
    self->f60 = self->f60 + dt;
    if (self->f60 > self->f64) {
        unsigned int i = 0;
        self->f60 = lbl_1_rodata_17488;
        float* st = self->stamp;
        for (; i < self->count; i++, st++) {
            if (self->f6C - *st >= self->f5C) {
                Part* p = self->vt->get(self, i);
                p->f54 = lbl_1_rodata_17488;
                p->f58 = lbl_1_rodata_17488;
                p->f5C = lbl_1_rodata_17488;
                p->f60 = lbl_1_rodata_17488;
                p->f64 = lbl_1_rodata_17488;
                p->f68 = lbl_1_rodata_17488;
                self->vt->put(self, p);
                self->stamp[i] = lbl_1_rodata_1748C;
                self->freeList[self->nfree] = i;
                self->nfree = self->nfree + 1;
            }
        }
    }
    if (self->f6C > self->f68) fn_1_1F49C4(self);
    self->f6C = self->f6C + dt;
    if (self->f6C >= lbl_1_rodata_1748C) self->f6C = lbl_1_rodata_17488;
    if (self->nfree < self->count) fn_800CE580(self, self->count, 0, out, self->f6C);
    return 1;
}
