// REL unit .text 0x25B08..0x25E64 (was auto/tu_025b08; retail file offsets
// 0x25C04..0x25F60): a sample ring with a running mean and a per-frame
// accumulator (fn_1_25B08), and its update step (fn_1_25CF4).
//
// fn_1_25B08 (492 B): if the latch at +0x70 is set, clear it, store
// t - base (+0x74) in +0x6C, set the done byte at +0x78 and return. Otherwise
// push ((t + fn_1_169A6C(*lbl_48F78)) - G->+4->+0xC) - (+0x6C) into ring[idx]
// when the byte at +0x68 is set; advance idx, grow the count to the index,
// wrap idx at the global counter lbl_856C (which the first pass seeds to 1),
// then recompute the mean of ring[0..count) into +0x60, clamped to
// [140F8, 140F4].
// fn_1_25CF4 (368 B): acc(+0x64) += rate(+0x60); k = (int)acc, clamped to
// -(count-1) when -k >= count; acc -= (float)k; then two vtable calls on the
// G->+4 node (slots 0x1C, 0x20) and two on the G->+0x10 node, and sum -= k
// with a reset to 0 when the sign of sum changes.
//
// Reconstructed from build/GCNE7D/main_rel/asm/auto/tu_025b08.s; every call's
// arguments were traced in the asm. Names are local placeholders: only offsets,
// constants and call targets are verified from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;

struct Node {
    void* f0;    // 0x0
    void** vt;   // 0x4 vtable: slot 7 at +0x1C, slot 8 at +0x20
    int f8;      // 0x8
    int fC;      // 0xC
};

struct Glob {
    void* f0;    // 0x0
    Node* f4;    // 0x4
    void* f8;    // 0x8
    void* fC;    // 0xC
    Node* f10;   // 0x10
};

struct Obj {
    int f0;       // 0x0 (unused here)
    int count;    // 0x4
    int idx;      // 0x8
    int ring[20]; // 0xC..0x5B
    int sum;      // 0x5C
    float rate;   // 0x60
    float acc;    // 0x64
    u8 b68;       // 0x68 enable
    u8 pad69[3];
    int f6C;      // 0x6C
    u8 b70;       // 0x70 latch
    u8 pad71[3];
    int base;     // 0x74
    u8 b78;       // 0x78 done
};

extern "C" {
extern u8 lbl_1_bss_48F78[];
extern Glob* lbl_1_bss_84C0;
extern signed char lbl_1_bss_8570[];
extern int lbl_1_bss_856C;
extern float lbl_1_rodata_140F0;
extern float lbl_1_rodata_140F4;
extern float lbl_1_rodata_140F8;
extern float lbl_1_rodata_140FC;
int fn_1_169A6C(void* manager);

void fn_1_25B08(Obj* self, u32 t);
void fn_1_25CF4(Obj* self);
}

extern "C" void fn_1_25B08(Obj* self, u32 t) {
    if (self->b70 != 0) {
        self->b70 = 0;
        self->f6C = (int)(t - self->base);
        self->b78 = 1;
        return;
    }

    int a = fn_1_169A6C(*(void**)lbl_1_bss_48F78);
    Glob* g = lbl_1_bss_84C0;
    int d = (int)t + a;
    d = d - g->f4->fC;
    d = d - self->f6C;
    if (self->b68 == 0) {
        return;
    }

    self->ring[self->idx] = d;
    self->idx = self->idx + 1;
    int m = self->count;
    if (self->idx > m) {
        m = self->idx;
    }
    self->count = m;
    if (lbl_1_bss_8570[0] == 0) {
        lbl_1_bss_8570[0] = 1;
        lbl_1_bss_856C = 1;
    }
    if (self->idx >= lbl_1_bss_856C) {
        self->idx = 0;
    }

    if (self->count < 1) {
        return;
    }
    self->sum = 0;
    for (int i = 0; i < self->count; i++) {
        self->sum += self->ring[i];
    }
    self->sum = self->sum / self->count;
    float k2 = lbl_1_rodata_140F4;
    self->rate = (float)self->sum / lbl_1_rodata_140F0;

    float r = self->rate;
    float lo = k2;
    if (r < lo) {
        lo = r;
    }
    float out = lbl_1_rodata_140F8;
    if (lo > lbl_1_rodata_140F8) {
        out = r;
        if (r >= k2) {
            out = k2;
        }
    }
    self->rate = out;
    self->acc = lbl_1_rodata_140FC;
}

extern "C" void fn_1_25CF4(Obj* self) {
    Glob* g = lbl_1_bss_84C0;
    if (self->b68 == 0) {
        return;
    }
    if (self->sum == 0) {
        return;
    }
    u32 pf8 = g->f10->f8;
    int n = g->f4->f8;
    if (pf8 == 0) {
        return;
    }

    self->acc = self->acc + self->rate;
    int k = (int)self->acc;
    if (k == 0) {
        return;
    }
    if (-k >= n) {
        k = -(n - 1);
    }
    self->acc = self->acc - (float)k;

    ((void (*)(Node*, int))(g->f4->vt[7]))(g->f4, g->f4->fC + k);
    ((void (*)(Node*, int))(g->f4->vt[8]))(g->f4, n + k);
    ((void (*)(Node*, int))(g->f10->vt[7]))(g->f10, k + g->f10->fC);
    ((void (*)(Node*, int))(g->f10->vt[8]))(g->f10, k + g->f10->f8);

    int s = self->sum;
    self->sum = s - k;
    if ((s > 0) != (self->sum > 0)) {
        self->sum = 0;
    }
}
