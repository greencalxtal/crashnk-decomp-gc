// ig unit .text 0x800CE580-0x800CF1B4: the per-frame sampler (CE580), a
// large record evaluator that feeds a sink through virtuals; then CEEC0 and CF134.
#include "ig/ig_object.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))
#define VCALL(T, p, off) ((T)FLD(void*, FLD(void*, (p), 0), (off)))
#define ADDREF(p) do { void* _a = (void*)(p); if (_a) FLD(igU32, _a, 4) += 1; } while (0)
#define RELEASE(p) do { void* _r = (void*)(p); if (_r && !((FLD(igU32, _r, 4) -= 1) & 0x7FFFFF)) fn_800590E4((igObject*)_r); } while (0)

extern "C" igU8 lbl_80210410[];
extern "C" unsigned long long lbl_8023ABD8;
extern "C" unsigned long long lbl_8023ABD0;

extern "C" void* fn_800E02FC();
extern "C" void* fn_800AE070(void* vec, igS32 format);
extern "C" void fn_800D6424(void* obj, igS32 idx, igF32 value);
extern "C" void fn_800D6454(void* obj, igS32 idx, void* buf);

typedef void (*FnIdxVec)(void* self, igU32 i, igF32* v);
typedef void (*FnIdxPtr)(void* self, igU32 i, void* p);
typedef void (*FnKPtr)(void* self, igU32 k, igU32 i, void* p);
typedef void (*FnVoidP)(void* self, void* p);
typedef void* (*FnMake)(void* self, void* p);
typedef void (*FnSub)(void* self, igU32 a, igU32 b, void* sub, igF32 f1, igF32 f2);
typedef void (*FnXf)(igU32 count, igU32 start, igU8* base, igU32 stride, void* obj, void* owner, igF32 s);

// The 6-float record R: entries 0..8 are a 3x3 block, 9..20 a second block.
static igF32* recAt(void* self, igU32 i) {
    return (igF32*)(FLD(igU8*, self, 0x24) + i * FLD(igU32, self, 0x20));
}

// v[k] = R[k] + R[k+3]*t + R[k+6]*t*t for k = 0..2 (retail order of the sums kept).
static void vec3(igF32* R, igF32 t, igF32 s2, igF32* v) {
    v[0] = (R[0] + R[3] * t) + R[6] * s2;
    v[1] = (R[1] + R[4] * t) + R[7] * s2;
    v[2] = (R[2] + R[5] * t) + R[8] * s2;
}

// v[k] = (R[9+k] + R[13+k]*t) + R[17+k]*s2 for k = 0..3.
static void vec4(igF32* R, igF32 t, igF32 s2, igF32* v) {
    v[0] = (R[9] + R[13] * t) + R[17] * s2;
    v[1] = (R[10] + R[14] * t) + R[18] * s2;
    v[2] = (R[11] + R[15] * t) + R[19] * s2;
    v[3] = (R[12] + R[16] * t) + R[20] * s2;
}

// Writes the 4-float view of R[9..12] (no transform).
static void raw4(igF32* R, igF32* v) {
    v[0] = R[9];
    v[1] = R[10];
    v[2] = R[11];
    v[3] = R[12];
}

// Per-record step of the owner-present path: vec3 to the owner's slot 0x84, vec4 to 0x8C.
static void stepOwner(void* S, void* P, igU32 i, igF32 t, igF32 s2) {
    igF32* R = recAt(S, i);
    igF32 v3[3];
    igF32 v4[4];
    vec3(R, t, s2, v3);
    VCALL(FnIdxVec, P, 0x84)(P, i, v3);
    void* sub = FLD(void*, S, 0x8);
    if (FLD(igU32, sub, 0xC) > 1) {
        vec4(R, t, s2, v4);
        VCALL(FnIdxPtr, P, 0x8C)(P, i, fn_800AE070(v4, 1));
    }
    sub = FLD(void*, S, 0x8);
    if (FLD(igS32, sub, 0x14) != 0) {
        if (FLD(igS32, sub, 0x14) > 1) {
            igF32 buf[3];
            buf[0] = R[21] + R[23] * t + R[25] * s2;
            buf[1] = R[22] + R[24] * t + R[26] * s2;
            buf[2] = R[23] * t;
            fn_800D6454(P, i, buf);
        }
    } else if (FLD(igS32, sub, 0x10) > 1) {
        fn_800D6424(P, i, (R[21] + R[23] * t) + R[25] * s2);
    }
}

// Same as stepOwner for the object-only path (no owner slot), vtable 0x68 / 0x98 / 0xD0 family.
static void stepObj(void* S, void* O, igU32 i, igF32 t, igF32 s2) {
    igF32* R = recAt(S, i);
    igF32 v3[3];
    igF32 v4[4];
    vec3(R, t, s2, v3);
    VCALL(FnIdxVec, O, 0x68)(O, i, v3);
    void* sub = FLD(void*, S, 0x8);
    if (FLD(igU32, sub, 0xC) > 1) {
        vec4(R, t, s2, v4);
        VCALL(FnIdxPtr, O, 0x98)(O, i, fn_800AE070(v4, 1));
    }
}

extern "C" igU32 fn_800CE580(void* self, igU32 a, igU32 b, igU32* out, igF32 t) {

    FLD(igF32, self, 0x1C) = t;
    if (t > FLD(igF32, self, 0x18)) {
        *out = 1;
        return 1;
    }
    if (t < FLD(igF32, self, 0x14)) {
        *out = 2;
        return 1;
    }
    lbl_8023ABD8 += 1;

    if (FLD(void*, self, 0x2C) == 0) {
        void* sub = fn_800E02FC();
        ADDREF(sub);
        RELEASE(FLD(void*, self, 0x2C));
        FLD(void*, self, 0x2C) = sub;
        if (FLD(igU8, self, 0x49) != 0 && FLD(igU32, FLD(void*, self, 0x8), 0x20) != 0 &&
            FLD(void*, self, 0x30) == 0) {
            void* o = VCALL(FnMake, FLD(void*, self, 0x2C), 0x5C)(FLD(void*, self, 0x2C), lbl_80210410);
            ADDREF(o);
            RELEASE(FLD(void*, self, 0x30));
            FLD(void*, self, 0x30) = o;
        }
        if (FLD(void*, self, 0x2C) == 0) {
            *out = 1;
            return 0;
        }
        if (FLD(igU8, self, 0x49) == 0)
            VCALL(FnSub, self, 0x50)(self, FLD(igU32, self, 0x8), FLD(igU32, self, 0xC),
                                     FLD(void*, self, 0x2C), FLD(igF32, self, 0x14), FLD(igF32, self, 0x18));
    }

    FLD(igU32, self, 0x38) = a;
    FLD(igU32, self, 0x34) = b;
    igF32 s2 = t * t;

    if (FLD(igU8, self, 0x48) == 0) {
        void* P = FLD(void*, self, 0x30);
        if (P != 0) {
            void* O = FLD(void*, self, 0x28);
            ADDREF(O);
            RELEASE(FLD(void*, P, 0x18));
            FLD(void*, P, 0x18) = O;
            VCALL(FnVoidP, P, 0x7C)(P, FLD(void*, FLD(void*, self, 0x8), 0x24));
        }
        for (igU32 i = b; i < b + a; i++) {
            igF32* R = recAt(self, i);
            void* sub = FLD(void*, self, 0x8);
            igU32 mode = FLD(igU32, sub, 0xC);
            if (mode == 1) {
                igF32 v4[4];
                raw4(R, v4);
                void* Pp = FLD(void*, self, 0x30);
                if (Pp != 0) {
                    VCALL(FnIdxPtr, Pp, 0x8C)(Pp, i, fn_800AE070(v4, 1));
                } else {
                    void* O = FLD(void*, self, 0x28);
                    VCALL(FnIdxPtr, O, 0x98)(O, i, fn_800AE070(v4, 1));
                }
            }
            sub = FLD(void*, self, 0x8);
            if (FLD(igU32, sub, 0x18) == 1) {
                void* Pp = FLD(void*, self, 0x30);
                if (Pp != 0) {
                    VCALL(FnKPtr, Pp, 0x9C)(Pp, 0, i, R + 0x6C / 4);
                    VCALL(FnKPtr, Pp, 0x9C)(Pp, 1, i, R + 0x74 / 4);
                } else {
                    void* O = FLD(void*, self, 0x28);
                    VCALL(FnKPtr, O, 0xBC)(O, 0, i, R + 0x6C / 4);
                }
            }
            sub = FLD(void*, self, 0x8);
            if (FLD(igU32, sub, 0x20) != 0) {
                igS32 n10 = FLD(igS32, sub, 0x10);
                if (n10 <= 1 && FLD(igS32, sub, 0x14) == 1) {
                    igF32 buf[2];
                    buf[0] = R[21];
                    buf[1] = R[22];
                    fn_800D6454(FLD(void*, self, 0x30), i, buf);
                } else if (n10 == 1 && FLD(igS32, sub, 0x14) == 0) {
                    fn_800D6424(FLD(void*, self, 0x30), i, R[21]);
                }
            }
        }
        void* P2 = FLD(void*, self, 0x30);
        if (P2 != 0) {
            RELEASE(FLD(void*, P2, 0x18));
            FLD(void*, P2, 0x18) = 0;
        }
    }

    if (FLD(void*, self, 0x4C) != 0) {
        void* P = FLD(void*, self, 0x30);
        if (P != 0)
            VCALL(FnVoidP, P, 0x7C)(P, FLD(void*, FLD(void*, self, 0x8), 0x24));
        ((FnXf)FLD(void*, self, 0x4C))(a, b, FLD(igU8*, self, 0x24), FLD(igU32, self, 0x20),
                                       FLD(void*, self, 0x28), FLD(void*, self, 0x30), t);
    } else {
        void* P = FLD(void*, self, 0x30);
        if (P != 0) {
            void* O = FLD(void*, self, 0x28);
            ADDREF(O);
            RELEASE(FLD(void*, P, 0x18));
            FLD(void*, P, 0x18) = O;
            VCALL(FnVoidP, P, 0x7C)(P, FLD(void*, FLD(void*, self, 0x8), 0x24));
            for (igU32 i = b; i < b + a; i++)
                stepOwner(self, P, i, t, s2);
            void* P2 = FLD(void*, self, 0x30);
            RELEASE(FLD(void*, P2, 0x18));
            FLD(void*, P2, 0x18) = 0;
        } else {
            void* O = FLD(void*, self, 0x28);
            for (igU32 i = b; i < b + a; i++)
                stepObj(self, O, i, t, s2);
        }
    }
    FLD(igU8, self, 0x48) = 1;
    *out = 0;
    return 1;
}

typedef void (*FnPP)(void* self, void* p);
typedef void (*FnV)(void* self);
typedef void (*FnVUU)(void* self, igU32 a, igU32 b);
typedef igS32 (*FnCountQ)(void* self, igU32 k);
typedef void (*FnKUUU)(void* self, igU32 a, igU32 b, igU32 c, igU32 d);
typedef void (*FnKUU)(void* self, igU32 a, igU32 b, igU32 c);

// Sizes the sample from the sub's mode (sub->0x1c), then calls the owner's
// 0x118 / 0x10C family. The rodata-free 64-bit counter lbl_8023ABD0 accrues a.
extern "C" void fn_800CEEC0(void* self) {
    igF32 t = FLD(igF32, self, 0x1C);
    if (t > FLD(igF32, self, 0x18))
        return;
    if (t < FLD(igF32, self, 0x14))
        return;
    VCALL(FnPP, FLD(void*, self, 0x2C), 0xE0)(FLD(void*, self, 0x2C), FLD(void*, self, 0x28));
    igU32 a = FLD(igU32, self, 0x38);
    lbl_8023ABD0 += a;

    void* P = FLD(void*, self, 0x30);
    if (P != 0) {
        VCALL(FnV, P, 0x6C)(P);
        VCALL(FnVUU, P, 0x74)(P, a, FLD(igU32, self, 0x34));
        VCALL(FnV, P, 0x70)(P);
    } else {
        void* sub = FLD(void*, self, 0x8);
        igU32 r5 = 0;
        igU32 r30 = 0;
        igU32 r29 = 0;
        igS32 mode = FLD(igS32, sub, 0x1C);
        igU32 k = 0;
        switch (mode) {
        case 0: r5 = a; break;
        case 1: r5 = a >> 1; break;
        case 3: r5 = a / 3; break;
        case 2:
        case 4:
        case 5:
            r30 = 1;
            r29 = (mode == 2) ? 0 : (mode == 4) ? 1 : 2;
            k = (mode == 2) ? 1 : 2;
            if (FLD(void*, self, 0x44) == 0) {
                r5 = a - k;
            } else {
                void* o = FLD(void*, self, 0x44);
                igS32 q = VCALL(FnCountQ, o, 0x60)(o, 0);
                r5 = (igU32)(q - (igS32)k);
            }
            break;
        default: r5 = 0; break;
        }
        if ((r30 & 0xFF) != 0 && FLD(igS32, self, 0x3C) > 1) {
            VCALL(FnPP, FLD(void*, self, 0x2C), 0xF0)(FLD(void*, self, 0x2C), FLD(void*, self, 0x44));
            VCALL(FnKUUU, FLD(void*, self, 0x2C), 0x118)(FLD(void*, self, 0x2C), r29, FLD(igU32, self, 0x3C),
                                                    FLD(igU32, self, 0x34), FLD(igU32, self, 0x40));
        } else {
            VCALL(FnKUU, FLD(void*, self, 0x2C), 0x10C)(FLD(void*, self, 0x2C), FLD(igU32, sub, 0x1C), r5,
                                                   FLD(igU32, self, 0x34));
        }
    }
    VCALL(FnPP, FLD(void*, self, 0x2C), 0xE0)(FLD(void*, self, 0x2C), 0);
}

// Stores the object and its two counts; takes a ref on obj, drops the old one.
extern "C" void fn_800CF134(void* self, void* obj, igU32 a, igU32 b) {
    ADDREF(obj);
    RELEASE(FLD(void*, self, 0x44));
    FLD(void*, self, 0x44) = obj;
    FLD(igU32, self, 0x3C) = a;
    FLD(igU32, self, 0x40) = b;
}
