// REL unit .text 0x1EF6B8..0x1EFA54: build the two 64-byte matrices
// at +0x2C/+0x6C (fn_800A786C with the pooled constants,
// fn_800A7B64 from the stack 3x3), rotate the four slot references
// into the +0x14 holder with +0x58/+0x68 back-pointers, swap the
// +0x10 holder reference, then feed the three pooled values from
// lbl_1_data_2B3B0 to fn_80166BCC and release them as string
// handles. Verified against the retail disassembly. Type and
// member names are placeholders.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls, stores
// and arguments verified against the retail disassembly; GC/2.7
// register allocation/scheduling differs (see the fuzzy rows).

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;
typedef float f32;

struct Rt {
    void** vt;
    u32 rc;
};

struct Holder14 {
    u8 pad000[0x18];
    void* slots18[4]; // +0x18..+0x28
    u8 pad28[0x58 - 0x28];
    void* back58[4];  // +0x58
    void* back68[4];  // +0x68
};

struct Holder10 {
    u8 pad000[0x10];
    Rt* f10;          // +0x10
    u32 pad14;
    void* f18;        // +0x18
    void* f1C;        // +0x1C
};

struct Self6B8 {
    u8 pad00[0xC];
    void* fC;         // +0x0C
    Holder10* f10;    // +0x10
    Holder14* f14;    // +0x14
    Rt* f18;          // +0x18
    void* slots1C[4]; // +0x1C..+0x2C
    f32 mat2C[16];    // +0x2C (64-byte matrix)
    f32 mat6C[16];    // +0x6C (64-byte matrix)
};

extern "C" {
void fn_800590E4(void* p);
void fn_8006BD54(void* block, void* header);
void fn_800A786C(void* dst, f32 a, f32 b, f32 c, f32 d, f32 e, f32 f);
void fn_800A7B64(void* dst, f32* a, f32* b, f32* c, f32 d);
u32 fn_80046988(s32 a);
u32 fn_8004679C(u32 a);
void* fn_800468DC(u32 a, void* b);
void fn_80166B74(void* a, void* b, void* c);
void fn_80166BCC(void* a, void* b, void* c);
extern u32 lbl_802333A8;
extern char lbl_1_data_2B3B0[];
}

static inline void releaseRef(Rt* p) {
    if (!p)
        return;
    p->rc = p->rc - 1;
    if ((p->rc & 0x7FFFFF) == 0)
        fn_800590E4(p);
}

static inline void keepRef(Rt* p) {
    if (p)
        p->rc = p->rc + 1;
}

static inline void releaseStr(void* p) {
    if (p) {
        Rt* h = (Rt*)((char*)p - 8);
        u32 n = h->rc - 1;
        h->rc = n;
        if (n == 0)
            fn_8006BD54(h->vt, h);
    }
}

static inline void* pooledValue(char* ptr) {
    if (ptr == 0)
        return 0;
    if (lbl_802333A8 == 0) {
        u32 v = fn_80046988(0x10);
        if (v != 0)
            v = fn_8004679C(v);
        lbl_802333A8 = v;
    }
    return fn_800468DC(lbl_802333A8, ptr);
}

extern "C" void fn_1_1EF6B8(Self6B8* arg0) {
    fn_800A786C(arg0->mat2C, 0.0f, 640.0f, 0.0f, 448.0f, 0.0f, 8.0f);
    f32 m[9];
    m[0] = 0.0f;
    m[1] = 1.0f;
    m[2] = 0.0f;
    m[3] = 0.0f;
    m[4] = 0.0f;
    m[5] = 0.0f;
    m[6] = 0.0f;
    m[7] = 0.0f;
    m[8] = 1.0f;
    fn_800A7B64(arg0->mat6C, &m[6], &m[3], &m[0], 0.0f);
    for (int i = 0; i < 4; i++) {
        Holder14* holder = arg0->f14;
        Rt* src = (Rt*)arg0->slots1C[i];
        keepRef(src);
        releaseRef((Rt*)holder->slots18[i]);
        holder->slots18[i] = src;
        holder->back58[i] = arg0->mat2C;
        holder->back68[i] = arg0->mat6C;
    }
    Rt* new10 = arg0->f18;
    keepRef(new10);
    releaseRef(arg0->f10->f10);
    arg0->f10->f10 = new10;
    arg0->f10->f18 = arg0->mat2C;
    arg0->f10->f1C = arg0->mat6C;
    void* sp10 = pooledValue(lbl_1_data_2B3B0);
    void* spC = pooledValue(lbl_1_data_2B3B0 + 0xC);
    void* sp8 = pooledValue(lbl_1_data_2B3B0 + 0x18);
    fn_80166BCC(arg0->fC, spC, arg0->f10);
    fn_80166BCC(arg0->fC, spC, arg0->f14);
    fn_80166BCC(arg0->fC, arg0->f10, sp8);
    fn_80166BCC(arg0->fC, arg0->f14, sp8);
    releaseStr(sp8);
    releaseStr(spC);
    releaseStr(sp10);
}

extern "C" void fn_1_1EFA14(Self6B8* arg0) {
    fn_80166B74(arg0->fC, arg0->f10, 0);
    fn_80166B74(arg0->fC, arg0->f14, 0);
}
