// REL unit .text 0x1FCC24..0x1FD4F8: meta field setup
// (fn_1_1FCC24), record-array init (fn_1_1FCDDC), teardown
// (fn_1_1FCE6C), the rand-driven record spawn (fn_1_1FCED0) and the
// per-record update (fn_1_1FD344). Verified against the retail
// disassembly (slot 0x2C on the lbl_1_bss_5AE2C object takes only
// the object; the extra draft arguments are register leftovers).
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls, stores
// and arguments; GC/2.7 register allocation/scheduling differs.

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;
typedef signed short s16;
typedef float f32;
typedef double f64;

struct Glob {
    u8 pad00[0x34];
    void* at34;
};

struct Vt1C {
    u8 pad000[0x1C];
    void* (*slot1C)(void* self, s32 a);       // +0x1C
};

struct Vt2C {
    u8 pad000[0x2C];
    u32 (*slot2C)(void* self);                // +0x2C
};

struct Vt2CRel {
    u8 pad000[0x2C];
    void (*slot2C)(void* self, void* a);      // +0x2C
};

struct Rec {
    f32 f0;    // +0x00
    f32 f4;    // +0x04
    f32 f8;    // +0x08
    f32 fC;    // +0x0C
    f32 f10;   // +0x10
    f32 f14;   // +0x14
    f32 f18;   // +0x18
    f32 f1C;   // +0x1C
    u8 byte20; // +0x20
};

struct Self {
    void* f0;    // +0x00
    f32 f4;      // +0x04
    f32 f8;      // +0x08
    f32 fC;      // +0x0C
    f32 f10;     // +0x10
    f32 f14;     // +0x14
    f32 f18;     // +0x18
    f32 f1C;     // +0x1C
    f32 f20;     // +0x20
    f32 f24;     // +0x24
    f32 f28;     // +0x28
    f32 f2C;     // +0x2C
    s32 count30; // +0x30
    Rec* arr34;  // +0x34
    f32 f38;     // +0x38
    f32 f3C;     // +0x3C
};

extern "C" {
void* fn_80056674(void* meta, s32 idx);
void fn_800566BC(void* meta, const char* name, int n);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, s32 idx);
s32 fn_80056B18(void* meta, const char* name);
void* fn_800575B0(void* p);
void fn_80006E00(void* p);
extern void* lbl_1_bss_58950;
extern void* lbl_1_bss_5A9D0;
extern u8 lbl_1_bss_5AE2C[];
extern Glob* lbl_802329D0;
extern void* lbl_802408A8;
extern void* lbl_8023F728;
extern char lbl_1_data_2C8A0[];
extern f32 lbl_1_data_2CE08;
}

static inline f32 rand01() {
    return (f32)(s32)(((Vt2C*)*(void***)lbl_1_bss_5AE2C)->slot2C(lbl_1_bss_5AE2C)) / 2147483648.0f;
}

extern "C" void fn_1_1FCC24() {
    void* meta = lbl_1_bss_5A9D0;
    char* base = lbl_1_data_2C8A0;
    s32 idx = fn_80056B18(meta, base);
    fn_800566BC(meta, base + 0x3E4, 6);
    u8* f0 = (u8*)fn_80056674(meta, idx);
    *(u8*)(f0 + 0x26) = 0;
    u8* f1 = (u8*)fn_80056674(meta, idx + 1);
    *(u8*)(f1 + 0x26) = 0;
    u8* f2 = (u8*)fn_80056674(meta, idx + 2);
    *(u8*)(f2 + 0x26) = 0;
    u8* f3 = (u8*)fn_80056674(meta, idx + 3);
    if (lbl_1_bss_58950 == 0)
        lbl_1_bss_58950 = fn_800575B0(lbl_802329D0->at34);
    *(void**)(f3 + 0x38) = lbl_1_bss_58950;
    *(u8*)(f3 + 0x34) = 1;
    *(u8*)(f3 + 0x26) = 0;
    u8* f4 = (u8*)fn_80056674(meta, idx + 4);
    if (lbl_802408A8 == 0)
        lbl_802408A8 = fn_800575B0(lbl_802329D0->at34);
    *(void**)(f4 + 0x38) = lbl_802408A8;
    *(u8*)(f4 + 0x34) = 1;
    *(u8*)(f4 + 0x26) = 0;
    u8* f5 = (u8*)fn_80056674(meta, idx + 5);
    if (lbl_8023F728 == 0)
        lbl_8023F728 = fn_800575B0(lbl_802329D0->at34);
    *(void**)(f5 + 0x38) = lbl_8023F728;
    *(u8*)(f5 + 0x26) = 0;
    fn_80056738(meta, base + 0x458, base + 0x470, base + 0x488, idx);
}

extern "C" Self* fn_1_1FCDDC(Self* arg0, void* arg1) {
    arg0->f0 = arg1;
    arg0->count30 = 2;
    arg0->arr34 = (Rec*)((Vt1C*)*(void***)arg1)->slot1C(arg1, 0x48);
    for (s32 i = 0; i < arg0->count30; i++)
        *(u8*)((char*)arg0->arr34 + i * 0x24 + 0x20) = 0;
    arg0->f38 = -1.0f;
    return arg0;
}

extern "C" Self* fn_1_1FCE6C(Self* arg0, s16 arg1) {
    if (arg0 != 0) {
        void* o = arg0->f0;
        ((Vt2CRel*)*(void***)o)->slot2C(o, arg0->arr34);
        if (arg1 > 0)
            fn_80006E00(arg0);
    }
    return arg0;
}

extern "C" void fn_1_1FCED0(Self* arg0, s32 arg1) {
    f32 x = arg0->f14 * (2.0f * rand01() + -1.0f);
    f32 y = arg0->f14 * (2.0f * rand01() + -1.0f);
    f32 len = 1.0f + ((x * x) + (y * y));
    if (len > 0.0f) {
        f64 t = __frsqrte(len);
        t = 0.5 * t * -(((f64)len * (t * t)) - 3.0);
        t = 0.5 * t * -(((f64)len * (t * t)) - 3.0);
        len = (f32)((f64)len * (0.5 * t * -(((f64)len * (t * t)) - 3.0)));
    }
    f32 inv = 1.0f / len;
    f32 zbase = arg0->f10 * (2.0f * rand01() + -1.0f) + arg0->fC;
    Rec* rec = (Rec*)((char*)arg0->arr34 + arg1 * 0x24);
    rec->f0 = arg0->f18 + rand01() * (arg0->f24 - arg0->f18);
    rec->f4 = arg0->f1C + rand01() * (arg0->f28 - arg0->f1C);
    rec->f8 = arg0->f20 + rand01() * (arg0->f2C - arg0->f20);
    rec->f18 = 0.0f;
    rec->f1C = 6.283f * rand01();
    rec->fC = x * inv * zbase;
    rec->f10 = y * inv * zbase;
    rec->f14 = 1.0f * inv * zbase;
    rec->byte20 = 1;
}

extern "C" void fn_1_1FD344(Self* arg0, f32 farg0) {
    if (arg0->f38 < 0.0f) {
        arg0->f38 = farg0;
        arg0->f3C = farg0 - arg0->f8;
    }
    f32 dt = farg0 - arg0->f38;
    arg0->f38 = farg0;
    for (s32 i = 0; i < arg0->count30; i++) {
        Rec* rec = (Rec*)((char*)arg0->arr34 + i * 0x24);
        if (rec->byte20 != 0) {
            rec->f0 = rec->f0 + (rec->fC * dt);
            rec->f4 = rec->f4 + (rec->f10 * dt);
            rec->f8 = rec->f8 + (rec->f14 * dt);
            rec->f18 = rec->f18 + dt;
            if (rec->f18 > arg0->f4) {
                rec->byte20 = 0;
                rec->f0 = (arg0->f18 + arg0->f24) * lbl_1_data_2CE08;
                rec->f4 = (arg0->f1C + arg0->f28) * lbl_1_data_2CE08;
                rec->f8 = (arg0->f20 + arg0->f2C) * lbl_1_data_2CE08;
            }
        }
    }
    if ((arg0->f38 - arg0->f3C) > arg0->f8) {
        s32 idx = 0;
        while (idx < arg0->count30 && ((Rec*)((char*)arg0->arr34 + idx * 0x24))->byte20 != 0)
            idx++;
        if (idx < arg0->count30) {
            fn_1_1FCED0(arg0, idx);
            arg0->f3C = arg0->f38;
        }
    }
}
