// REL unit .text 0x25C454..0x25FE0 region:
// fn_1_25C454 deleting dtor (stamp 35B44 + slot-3,
// fn_1_25DA3C subobject, base stamp chain);
// fn_1_25C590 contact-frame build over the
// arg0+0x24 grid (fn_1_25DCB0 params, fn_1_249F9C
// cell fetches, sqrtApprox normalizations,
// ambient lanes, fn_1_2909D8-style writes via
// fn_1_257CD4/fn_1_290890 paths in 25CFB8);
// fn_1_25CFB8 segment insert with interpolation.

typedef unsigned char u8;
typedef short s16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;
typedef double f64;

extern float __float_nan;
extern f32 lbl_1_bss_68C50[];
extern char lbl_1_data_33E84[];
extern char lbl_1_data_33EC4[];
extern char lbl_1_data_33EE0[];
extern char lbl_1_data_35B44[];
extern char lbl_1_data_35B64[];
extern char lbl_1_data_3CF0[];

static inline f32 sqrtApprox(f32 x) {
    f64 y = __frsqrte((f64)x);
    y = 0.5 * y * (3.0 - (f64)x * (y * y));
    y = 0.5 * y * (3.0 - (f64)x * (y * y));
    y = 0.5 * y * (3.0 - (f64)x * (y * y));
    return (f32)((f64)x * y);
}

static inline f32 fabsf(f32 x) { return __fabsf(x); }

typedef void (*Slot3Fn)(void* self);
typedef void (*Slot2Fn)(void* self, int one);
typedef void (*Slot7Fn3)(void* self, int one, int one2);

extern "C" {
void* fn_1_25C454(void* arg0, s16 arg1);
void fn_1_25C590(void* arg0, void* arg1, void* arg2, void* arg3);
void fn_1_25CFB8(void* arg0, void* unused_r4, void* arg2);
void* fn_1_236D64(u32 size, int align);
void fn_1_236D24(void* ptr);
void* fn_1_236F64(void* ptr, s32 size, int align);
void fn_1_2321F8(void* self, int zero);
void fn_1_25DA3C(void* self);
void fn_1_25DBEC(void* self);
void fn_1_25DCB0(void* self, void* params, s32 v0, f32 f1, f32 f2,
                 f32 f3, f32 f4, f32 f5, f32 f6, f32 f7, f32 f8,
                 f32 f9, f32 f10, f32 f11, f32 f12);
void* fn_1_249F9C(void* desc, u32 idx);
void fn_1_257CD4(f32* out, void* b, void* a, f32 ambient);
void fn_1_290890(void* self);
void fn_1_293394(void* self);
void fn_1_2A6B1C(void* self, int one);
void fn_1_2F2114(void* a, void* b);
void fn_1_C35D8(f32* out, void* a, void* b, s32 zero, void* c, f32 f);
f64 fn_80082188(f32 x);
}

static inline char* gridCell(void* desc, u32 flatIdx, u32 cols) {
    char* chunk = *(char**)fn_1_249F9C(desc, flatIdx / cols);
    return chunk + (flatIdx % cols) * 0x60;
}

extern "C" void* fn_1_25C454(void* arg0_, s16 arg1) {
    char* arg0 = (char*)arg0_;
    if (arg0 != 0) {
        *(void**)(arg0 + 0) = lbl_1_data_35B44;
        ((Slot3Fn*)(*(char**)arg0_))[3](arg0_);
        fn_1_2A6B1C(arg0_, 1);
        if (arg0 + 0x20 != 0) {
            if (arg0 + 0x20 != 0) {
                fn_1_25DA3C(arg0 + 0x20);
                char* sub = arg0 + 0x24;
                if (sub != 0) {
                    if (sub != 0) {
                        if (*(void**)(arg0 + 0x30) != 0) {
                            fn_1_236D24(*(void**)(arg0 + 0x30));
                        }
                    }
                }
            }
        }
        if (arg0 != 0) {
            *(void**)(arg0 + 0) = lbl_1_data_35B64;
            if (arg0 != 0) {
                *(void**)(arg0 + 0) = lbl_1_data_33EE0;
                if (arg0 != 0) {
                    *(void**)(arg0 + 0) = lbl_1_data_33EC4;
                    if (arg0 != 0) {
                        *(void**)(arg0 + 0) = lbl_1_data_33E84;
                        fn_1_2A6B1C(arg0_, 1);
                        if (arg0 + 8 != 0) {
                            if (arg0 + 8 != 0) {
                                if (arg0 + 8 != 0) {
                                    fn_1_2321F8(arg0 + 8, 0);
                                }
                            }
                        }
                        if (arg0 != 0) {
                            *(void**)(arg0 + 0) = lbl_1_data_3CF0;
                        }
                    }
                }
            }
        }
        if (arg1 > 0) {
            fn_1_236F64(arg0_, *(s32*)(arg0 + 4), 0x11);
        }
    }
    return arg0_;
}

extern "C" void fn_1_25C590(void* arg0_, void* arg1_, void* arg2_,
                            void* arg3_) {
    char* arg0 = (char*)arg0_;
    char* arg1 = (char*)arg1_;
    char* arg2 = (char*)arg2_;
    char* arg3 = (char*)arg3_;
    char* desc = arg0 + 0x24;
    s32 idxBase = *(s32*)(arg0 + 0x38) - 1;
    u32 cols = *(u32*)(arg0 + 0x20);
    s32 base34 = *(s32*)(arg0 + 0x34);
    f32 len2 = (*(f32*)(arg3 + 0) * *(f32*)(arg3 + 0)) +
               ((*(f32*)(arg3 + 0x18) * *(f32*)(arg3 + 0x18)) +
                ((*(f32*)(arg3 + 0x10) * *(f32*)(arg3 + 0x10)) +
                 (*(f32*)(arg3 + 0x14) * *(f32*)(arg3 + 0x14))));
    f32 len = len2;
    if (len2 > 0.0f) {
        len = sqrtApprox(len2);
    } else if (len2 < 0.0f) {
        len = __float_nan;
    } else if (!(len2 >= 0.0f)) {
        len = __float_nan;
    }
    f32 inv = 1.0f / len;
    f32 sv0 = *(f32*)(arg3 + 0x10) * inv;
    f32 sv1 = *(f32*)(arg3 + 0x14) * inv;
    f32 sv2 = *(f32*)(arg3 + 0x18) * inv;
    char params[0x60];
    *(s32*)(params + 0x00) = *(s32*)(arg1 + 0);
    *(f32*)(params + 0x04) = *(f32*)(arg1 + 4);
    *(f32*)(params + 0x10) = *(f32*)(arg2 + 0);
    *(f32*)(params + 0x14) = *(f32*)(arg2 + 4);
    *(f32*)(params + 0x18) = *(f32*)(arg2 + 8);
    *(f32*)(params + 0x1C) = *(f32*)(arg2 + 0xC);
    *(f32*)(params + 0x20) = *(f32*)(arg3 + 0) / len;
    *(f32*)(params + 0x24) = sv0;
    *(f32*)(params + 0x28) = sv1;
    *(f32*)(params + 0x2C) = sv2;
    *(f32*)(params + 0x30) = *(f32*)(arg3 + 0x1C);
    *(f32*)(params + 0x40) = lbl_1_bss_68C50[0];
    *(f32*)(params + 0x44) = lbl_1_bss_68C50[1];
    *(f32*)(params + 0x48) = lbl_1_bss_68C50[2];
    *(f32*)(params + 0x4C) = lbl_1_bss_68C50[3];
    *(f32*)(params + 0x50) = lbl_1_bss_68C50[0];
    *(f32*)(params + 0x54) = lbl_1_bss_68C50[1];
    *(f32*)(params + 0x58) = lbl_1_bss_68C50[2];
    *(f32*)(params + 0x5C) = lbl_1_bss_68C50[3];
    fn_1_25DCB0(arg0 + 0x20, params, *(s32*)(arg1 + 0), sv0, sv1, sv2,
                *(f32*)(arg2 + 0xC), *(f32*)(arg2 + 8),
                *(f32*)(arg2 + 4), *(f32*)(arg2 + 0),
                *(f32*)(arg1 + 4), lbl_1_bss_68C50[0],
                lbl_1_bss_68C50[1], lbl_1_bss_68C50[2],
                lbl_1_bss_68C50[3]);
    char* cellA = gridCell(desc, (u32)(idxBase + base34), cols);
    char* cellB = gridCell(desc, (u32)(idxBase + 1 + base34), cols);
    f32 delta = (*(f32*)(cellB + 0) - *(f32*)(cellA + 0)) +
                (*(f32*)(cellB + 4) - *(f32*)(cellA + 4));
    char* cellC = gridCell(desc, (u32)(idxBase + base34), cols);
    char* cellD = gridCell(desc, (u32)(idxBase + 1 + base34), cols);
    f32 invD = 1.0f / delta;
    f32 ambient;
    char* tgt = cellD + 0x40;
    *(f32*)(tgt + 0) = invD * (*(f32*)(cellD + 0x10) - *(f32*)(cellC + 0x10));
    *(f32*)(tgt + 4) = invD * (*(f32*)(cellD + 0x14) - *(f32*)(cellC + 0x14));
    *(f32*)(tgt + 8) = invD * (*(f32*)(cellD + 0x18) - *(f32*)(cellC + 0x18));
    *(f32*)(tgt + 0xC) = ambient;
    char* cellE = gridCell(desc, (u32)(idxBase + 1 + base34), cols);
    char* cellF = gridCell(desc, (u32)(idxBase + base34), cols);
    char* slot20 = cellF + 0x20;
    char* slot40 = cellE;
    f32 dot = (*(f32*)(slot20 + 0x18) * *(f32*)(slot40 + 0x38)) +
              ((*(f32*)(slot20 + 0x14) * *(f32*)(slot40 + 0x34)) +
               ((*(f32*)(slot20 + 0) * *(f32*)(slot40 + 0x20)) +
                (*(f32*)(slot20 + 0x10) * *(f32*)(slot40 + 0x30))));
    if (fabsf(dot - 1.0f) < 0.01f) {
        char* cellG = gridCell(desc, (u32)(idxBase + 1 + base34), cols);
        char* dst = cellG + 0x50;
        *(f32*)(dst + 0) = lbl_1_bss_68C50[0];
        *(f32*)(dst + 4) = lbl_1_bss_68C50[1];
        *(f32*)(dst + 8) = lbl_1_bss_68C50[2];
        *(f32*)(dst + 0xC) = lbl_1_bss_68C50[3];
        return;
    }
    char* cellH = gridCell(desc, (u32)(idxBase + base34), cols);
    char* cellI = gridCell(desc, (u32)(idxBase + 1 + base34), cols);
    f32 cross[4];
    fn_1_257CD4(cross, cellI + 0x20, cellH + 0x20, 0.0f);
    f32 vlen2 = -((cross[0] * cross[0]) - 1.0f);
    f32 vlen = vlen2;
    if (vlen2 > 0.0f) {
        vlen = sqrtApprox(vlen2);
    } else if (vlen2 < 0.0f) {
        vlen = __float_nan;
    } else if (!(vlen2 >= 0.0f)) {
        vlen = __float_nan;
    }
    if (cross[0] < 0.0f) {
        vlen = -vlen;
    }
    f32 vinv = 1.0f / vlen;
    f32 n30 = vinv * cross[2];
    f32 n29 = vinv * cross[1];
    f32 n28 = vinv * cross[3];
    f32 l30 = n30;
    f32 l34 = n29;
    f32 l38 = n28;
    (void)l30;
    (void)l34;
    (void)l38;
    f32 nlen2 = (n28 * n28) + ((n30 * n30) + (n29 * n29));
    f32 nlen = nlen2;
    if (nlen2 > 0.0f) {
        nlen = sqrtApprox(nlen2);
    } else if (nlen2 < 0.0f) {
        nlen = __float_nan;
    } else if (!(nlen2 >= 0.0f)) {
        nlen = __float_nan;
    }
    if (nlen != 0.0f) {
        f32 ninv = 1.0f / nlen;
        n30 *= ninv;
        n29 *= ninv;
        n28 *= ninv;
    }
    char* cellJ = gridCell(desc, (u32)(idxBase + base34), cols);
    char* cellK = gridCell(desc, (u32)(idxBase + 1 + base34), cols);
    f32 dist = (*(f32*)(cellK + 0) - *(f32*)(cellJ + 0)) +
               (*(f32*)(cellK + 4) - *(f32*)(cellJ + 4));
    f32 ax = cross[0] > 0.0f ? cross[0] : -cross[0];
    f32 scaled = (f32)fn_80082188(ax);
    f32 ratio = (scaled * 2.0f) / dist;
    if (ratio > 2.0f) {
        char* dst = gridCell(desc, (u32)(idxBase + 1 + base34), cols) + 0x50;
        *(f32*)(dst + 0) = ratio * n30;
        *(f32*)(dst + 4) = ratio * n29;
        *(f32*)(dst + 8) = ratio * n28;
        *(f32*)(dst + 0xC) = ambient;
        return;
    }
    {
        char* dst = gridCell(desc, (u32)(idxBase + 1 + base34), cols) + 0x50;
        *(f32*)(dst + 0) = lbl_1_bss_68C50[0];
        *(f32*)(dst + 4) = lbl_1_bss_68C50[1];
        *(f32*)(dst + 8) = lbl_1_bss_68C50[2];
        *(f32*)(dst + 0xC) = lbl_1_bss_68C50[3];
    }
}

extern "C" void fn_1_25CFB8(void* arg0_, void* unused_r4, void* arg2_) {
    (void)unused_r4;
    char* arg0 = (char*)arg0_;
    char* arg2 = (char*)arg2_;
    char* desc = arg0 + 0x24;
    u32 cols = *(u32*)(arg0 + 0x20);
    s32 base = *(s32*)(arg0 + 0x34);
    u32 greater = 0;
    if (*(f32*)(arg2 + 0) > *(f32*)(arg0 + 0x40)) {
        greater = 1;
    } else if (*(f32*)(arg2 + 0) == *(f32*)(arg0 + 0x40)) {
        greater = *(f32*)(arg2 + 4) > *(f32*)(arg0 + 0x44);
    }
    if (greater != 0) {
        for (;;) {
            if ((u32)*(s32*)(arg0 + 0x38) > 2) {
                char* cell = gridCell(desc, (u32)(base + 1), cols);
                u32 less = 0;
                if (*(f32*)(cell + 0) < *(f32*)(arg0 + 0x40)) {
                    less = 1;
                } else if (*(f32*)(cell + 0) == *(f32*)(arg0 + 0x40)) {
                    less = *(f32*)(cell + 4) < *(f32*)(arg0 + 0x44);
                }
                if (less != 0) {
                    fn_1_25DBEC(arg0 + 0x20);
                    continue;
                }
            }
            break;
        }
        *(s32*)(arg0 + 0x40) = *(s32*)(arg2 + 0);
        *(f32*)(arg0 + 0x44) = *(f32*)(arg2 + 4);
    }
    u32 idx = 1;
    while (idx < (u32)(*(s32*)(arg0 + 0x38) - 1)) {
        char* cell = gridCell(desc, idx + base, cols);
        u32 less = 0;
        if (*(f32*)(cell + 0) < *(f32*)(arg2 + 0)) {
            less = 1;
        } else if (*(f32*)(cell + 0) == *(f32*)(arg2 + 0)) {
            less = *(f32*)(cell + 4) < *(f32*)(arg2 + 4);
        }
        if (less != 0) {
            idx += 1;
            continue;
        }
        break;
    }
    s32 prev = (s32)idx - 1;
    char* cellA = gridCell(desc, (u32)(prev + base), cols);
    char* cellB = gridCell(desc, (u32)(idx + base), cols);
    f32 segLen = (*(f32*)(cellB + 0) - *(f32*)(cellA + 0)) +
                 (*(f32*)(cellB + 4) - *(f32*)(cellA + 4));
    f32 t = ((*(f32*)(arg2 + 0) - *(f32*)(cellA + 0)) +
             (*(f32*)(arg2 + 4) - *(f32*)(cellA + 4))) / segLen;
    if (t < 0.0f) {
        return;
    }
    if (t < 1.0f) {
        char* c0 = gridCell(desc, (u32)(idx + base), cols);
        char* c1 = gridCell(desc, (u32)(prev + base), cols);
        f32 invT = 1.0f - t;
        f32 m0 = invT * *(f32*)(c1 + 0x10);
        f32 m1 = invT * *(f32*)(c1 + 0x14);
        f32 m2 = invT * *(f32*)(c1 + 0x18);
        f32 ambient;
        char* midObj = *(char**)(arg0 + 0x1C);
        f32 spliced[4];
        fn_1_C35D8(spliced, c0 + 0x20, c1 + 0x20, 0, c0, t);
        char* body = *(char**)(arg0 + 0x1C);
        ((Slot7Fn3*)(*(char**)body))[7](body, 1, 1);
        *(f32*)(body + 0x40) = spliced[0];
        *(f32*)(body + 0x50) = spliced[2];
        *(f32*)(body + 0x54) = spliced[3];
        *(f32*)(body + 0x58) = spliced[4];
        *(f32*)(body + 0x5C) = spliced[5];
        fn_1_2F2114(body + 0xE0, body + 0x40);
        *(f32*)(body + 0x160) = *(f32*)(body + 0x40);
        *(f32*)(body + 0x170) = *(f32*)(body + 0x50);
        *(f32*)(body + 0x174) = *(f32*)(body + 0x54);
        *(f32*)(body + 0x178) = *(f32*)(body + 0x58);
        *(f32*)(body + 0x17C) = *(f32*)(body + 0x5C);
        fn_1_290890(body);
        fn_1_293394(body);
        *(f32*)(body + 0x30) = m0 + (t * *(f32*)(c0 + 0x10));
        *(f32*)(body + 0x34) = m1 + (t * *(f32*)(c0 + 0x14));
        *(f32*)(body + 0x38) = m2 + (t * *(f32*)(c0 + 0x18));
        *(f32*)(body + 0x3C) = ambient;
        *(f32*)(body + 0x150) = *(f32*)(body + 0x30);
        *(f32*)(body + 0x154) = *(f32*)(body + 0x34);
        *(f32*)(body + 0x158) = *(f32*)(body + 0x38);
        *(f32*)(body + 0x15C) = *(f32*)(body + 0x3C);
        *(f32*)(body + 0x104) = *(f32*)(body + 0x30);
        *(f32*)(body + 0x108) = *(f32*)(body + 0x34);
        *(f32*)(body + 0x10C) = *(f32*)(body + 0x38);
        fn_1_290890(body);
        fn_1_293394(body);
        char* tail = gridCell(desc, (u32)(idx + base), cols);
        *(f32*)(body + 0x60) = *(f32*)(tail + 0x40);
        *(f32*)(body + 0x64) = *(f32*)(tail + 0x44);
        *(f32*)(body + 0x68) = *(f32*)(tail + 0x48);
        *(f32*)(body + 0x6C) = *(f32*)(tail + 0x4C);
        char* tail2 = gridCell(desc, (u32)(idx + base), cols);
        *(f32*)(body + 0x70) = *(f32*)(tail2 + 0x50);
        *(f32*)(body + 0x74) = *(f32*)(tail2 + 0x54);
        *(f32*)(body + 0x78) = *(f32*)(tail2 + 0x58);
        *(f32*)(body + 0x7C) = *(f32*)(tail2 + 0x5C);
        return;
    }
    if (*(u8*)(arg0 + 0x48) != 0) {
        char* z1 = gridCell(desc, (u32)(idx + base), cols) + 0x40;
        *(f32*)(z1 + 0) = lbl_1_bss_68C50[0];
        *(f32*)(z1 + 4) = lbl_1_bss_68C50[1];
        *(f32*)(z1 + 8) = lbl_1_bss_68C50[2];
        *(f32*)(z1 + 0xC) = lbl_1_bss_68C50[3];
        char* z2 = gridCell(desc, (u32)(idx + base), cols) + 0x50;
        *(f32*)(z2 + 0) = lbl_1_bss_68C50[0];
        *(f32*)(z2 + 4) = lbl_1_bss_68C50[1];
        *(f32*)(z2 + 8) = lbl_1_bss_68C50[2];
        *(f32*)(z2 + 0xC) = lbl_1_bss_68C50[3];
        char* src20 = gridCell(desc, (u32)(idx + base), cols) + 0x20;
        char* body = *(char**)(arg0 + 0x1C);
        *(f32*)(body + 0x40) = *(f32*)(src20 + 0);
        *(f32*)(body + 0x50) = *(f32*)(src20 + 0x10);
        *(f32*)(body + 0x54) = *(f32*)(src20 + 0x14);
        *(f32*)(body + 0x58) = *(f32*)(src20 + 0x18);
        *(f32*)(body + 0x5C) = *(f32*)(src20 + 0x1C);
        fn_1_2F2114(body + 0xE0, body + 0x40);
        *(f32*)(body + 0x160) = *(f32*)(body + 0x40);
        *(f32*)(body + 0x170) = *(f32*)(body + 0x50);
        *(f32*)(body + 0x174) = *(f32*)(body + 0x54);
        *(f32*)(body + 0x178) = *(f32*)(body + 0x58);
        *(f32*)(body + 0x17C) = *(f32*)(body + 0x5C);
        fn_1_290890(body);
        fn_1_293394(body);
        char* src10 = gridCell(desc, (u32)(idx + base), cols) + 0x10;
        *(f32*)(body + 0x30) = *(f32*)(src10 + 0);
        *(f32*)(body + 0x34) = *(f32*)(src10 + 4);
        *(f32*)(body + 0x38) = *(f32*)(src10 + 8);
        *(f32*)(body + 0x3C) = *(f32*)(src10 + 0xC);
        *(f32*)(body + 0x150) = *(f32*)(body + 0x30);
        *(f32*)(body + 0x154) = *(f32*)(body + 0x34);
        *(f32*)(body + 0x158) = *(f32*)(body + 0x38);
        *(f32*)(body + 0x15C) = *(f32*)(body + 0x3C);
        *(f32*)(body + 0x104) = *(f32*)(body + 0x30);
        *(f32*)(body + 0x108) = *(f32*)(body + 0x34);
        *(f32*)(body + 0x10C) = *(f32*)(body + 0x38);
        fn_1_290890(body);
        fn_1_293394(body);
        char* src40 = gridCell(desc, (u32)(idx + base), cols) + 0x40;
        *(f32*)(body + 0x60) = *(f32*)(src40 + 0);
        *(f32*)(body + 0x64) = *(f32*)(src40 + 4);
        *(f32*)(body + 0x68) = *(f32*)(src40 + 8);
        *(f32*)(body + 0x6C) = *(f32*)(src40 + 0xC);
        char* src50 = gridCell(desc, (u32)(idx + base), cols) + 0x50;
        *(f32*)(body + 0x70) = *(f32*)(src50 + 0);
        *(f32*)(body + 0x74) = *(f32*)(src50 + 4);
        *(f32*)(body + 0x78) = *(f32*)(src50 + 8);
        *(f32*)(body + 0x7C) = *(f32*)(src50 + 0xC);
    }
}
