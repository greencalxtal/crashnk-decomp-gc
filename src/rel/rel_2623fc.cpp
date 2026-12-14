// REL unit .text 0x2623FC..0x2642B4: fn_1_2623FC
// and fn_1_26265C sweep pair finders (sorted 12-byte
// interval lists, cror >= inner matches, strict >
// outer matches, fn_1_262DAC emit); fn_1_2627F8
// sort wrapper; fn_1_262828 bitmask field test;
// fn_1_262B38 overlap test (same-body/flag gates,
// AABB, type-0x400 transforms via fn_1_284CA0,
// mask test, user callback unkAC); fn_1_262DAC
// ordered pair emit with dedupe search;
// fn_1_262EAC list migration; fn_1_263020
// quicksort (insertion cutoff, cycling pivots).

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

extern s32 lbl_1_bss_66B2C;
extern u8 lbl_1_bss_66B30;

typedef u8 (*UserFn)(void* a, void* b);
typedef void (*Slot2Fn)(void* self, int one);

extern "C" {
void fn_1_2623FC(void* arg0, void* arg1);
void fn_1_26265C(void* arg0);
void fn_1_2627F8(void* arg0, void* arg1);
u8 fn_1_262828(void* arg0, u32 arg1, u32 arg2);
u8 fn_1_262B38(void* arg0, void* arg1, void* arg2);
void fn_1_262DAC(void* arg0, void* arg1, void* arg2);
void fn_1_262EAC(void* arg0, u8 arg1, u8 arg2);
void fn_1_263020(void* arg0, void* arg1);
void fn_1_2622C4(void* self, void* list, void* src);
void fn_1_263718(void* list, int minus1);
void fn_1_263250(void** out, void* container, void* key);
void fn_1_2632EC(void* list, void* end, int one, void** item);
void fn_1_263778(void* a, void* b, void* c);
void* fn_1_263898(void* begin, void* end, void* pivotHolder);
void* fn_1_263A58(void* begin, void* end, void* pivotHolder);
void fn_1_2632EC(void* list, void* end, int one, void** item);
void fn_1_263C48(void* begin, void* end);
u8 fn_1_284CA0(void* a, void* b, void* c, void* d, f32 f1, f32 f2,
               f32 f3, f32 f4, f32 f5, f32 f6, f32 f7, f32 f8, f32 f9,
               f32 f10, f32 f11);
void fn_1_28EE64(void* self);
void fn_1_2F1884(f32* out, void* src);
void fn_1_2F1F24(f32* out, void* a, void* b);
void fn_1_23A1C8(void* list, void* slot, int one, void* item);
}

struct Vec3 {
    s32 f0;
    s32 count;
    u32 data;
};

extern "C" void fn_1_2627F8(void* arg0_, void* arg1_) {
    (void)arg0_;
    char* arg1 = (char*)arg1_;
    fn_1_263020(*(void**)(arg1 + 8),
                *(char**)(arg1 + 8) + *(s32*)(arg1 + 4) * 12);
}

extern "C" u8 fn_1_262828(void* arg0_, u32 arg1, u32 arg2) {
    char* arg0 = (char*)arg0_;
    u32 acc = 0;
    for (s32 i = 0; i < 32; i++) {
        if (arg1 & (1u << i)) {
            acc |= *(u32*)(arg0 + 0x104 + i * 4);
        }
    }
    return (acc & arg2) != 0;
}

static inline void emitPair(void* arg0, void* a, void* b) {
    fn_1_262DAC(arg0, a, b);
}

extern "C" void fn_1_2623FC(void* arg0_, void* arg1_) {
    char* arg0 = (char*)arg0_;
    struct Vec3 list;
    list.f0 = 0;
    list.count = 0;
    list.data = 0;
    fn_1_2622C4(arg0_, &list, arg1_);
    fn_1_2627F8(arg0_, &list);
    if (*(u8*)(arg0 + 0x185) != 0) {
        fn_1_2622C4(arg0_, arg0 + 0x1AC, arg0 + 0x28);
        fn_1_2627F8(arg0_, arg0 + 0x1AC);
        *(u8*)(arg0 + 0x185) = 0;
    }
    char* c1 = *(char**)(arg0 + 0x1A8);
    char* c1end = c1 + *(s32*)(arg0 + 0x1A4) * 12;
    char* c2 = *(char**)(arg0 + 0x1B4);
    char* c2end = c2 + *(s32*)(arg0 + 0x1B0) * 12;
    char* c3 = *(char**)(arg0 + 0x1C0);
    char* c3end = c3 + *(s32*)(arg0 + 0x1BC) * 12;
    char* cur = (char*)list.data;
    char* curEnd = cur + list.count * 12;
    while (cur != curEnd) {
        char* inner = cur + 12;
        while (inner != curEnd) {
            if (*(f32*)(cur + 4) < *(f32*)(inner + 0)) {
                break;
            }
            emitPair(arg0_, *(void**)(cur + 8), *(void**)(inner + 8));
            inner += 12;
        }
        while (c1 != c1end && *(f32*)(c1 + 4) < *(f32*)(cur + 0)) {
            c1 += 12;
        }
        {
            char* q = c1;
            while (q != c1end) {
                if (*(f32*)(cur + 4) < *(f32*)(q + 0)) {
                    break;
                }
                u32* arr = *(u32**)((char*)arg1_ + 8);
                u32* arrEnd = arr + *(s32*)((char*)arg1_ + 4);
                u32* s = arr;
                while (s != arrEnd && *s != (u32)*(void**)(q + 8)) {
                    s++;
                }
                if (s != arrEnd) {
                    emitPair(arg0_, *(void**)(cur + 8),
                             *(void**)(q + 8));
                }
                q += 12;
            }
        }
        while (c2 != c2end && *(f32*)(c2 + 4) < *(f32*)(cur + 0)) {
            c2 += 12;
        }
        {
            char* q = c2;
            while (q != c2end) {
                if (!(*(f32*)(cur + 4) > *(f32*)(q + 0))) {
                    break;
                }
                emitPair(arg0_, *(void**)(cur + 8), *(void**)(q + 8));
                q += 12;
            }
        }
        while (c3 != c3end && *(f32*)(c3 + 4) < *(f32*)(cur + 0)) {
            c3 += 12;
        }
        {
            char* q = c3;
            while (q != c3end) {
                if (!(*(f32*)(cur + 4) > *(f32*)(q + 0))) {
                    break;
                }
                emitPair(arg0_, *(void**)(cur + 8), *(void**)(q + 8));
                q += 12;
            }
        }
        cur += 12;
    }
    fn_1_263718(&list, 0);
}

extern "C" void fn_1_26265C(void* arg0_) {
    char* arg0 = (char*)arg0_;
    fn_1_2622C4(arg0_, arg0 + 0x1A0, arg0 + 0x1C);
    fn_1_2627F8(arg0_, arg0 + 0x1A0);
    if (*(u8*)(arg0 + 0x185) != 0) {
        fn_1_2622C4(arg0_, arg0 + 0x1AC, arg0 + 0x28);
        fn_1_2627F8(arg0_, arg0 + 0x1AC);
        *(u8*)(arg0 + 0x185) = 0;
    }
    char* cur = *(char**)(arg0 + 0x1A8);
    char* curEnd = cur + *(s32*)(arg0 + 0x1A4) * 12;
    char* c2 = *(char**)(arg0 + 0x1B4);
    char* c2end = c2 + *(s32*)(arg0 + 0x1B0) * 12;
    char* c3 = *(char**)(arg0 + 0x1C0);
    char* c3end = c3 + *(s32*)(arg0 + 0x1BC) * 12;
    while (cur != curEnd) {
        char* inner = cur + 12;
        while (inner != curEnd) {
            if (*(f32*)(cur + 4) < *(f32*)(inner + 0)) {
                break;
            }
            emitPair(arg0_, *(void**)(cur + 8), *(void**)(inner + 8));
            inner += 12;
        }
        while (c2 != c2end && *(f32*)(c2 + 4) < *(f32*)(cur + 0)) {
            c2 += 12;
        }
        {
            char* q = c2;
            while (q != c2end) {
                if (!(*(f32*)(cur + 4) > *(f32*)(q + 0))) {
                    break;
                }
                emitPair(arg0_, *(void**)(cur + 8), *(void**)(q + 8));
                q += 12;
            }
        }
        while (c3 != c3end && *(f32*)(c3 + 4) < *(f32*)(cur + 0)) {
            c3 += 12;
        }
        {
            char* q = c3;
            while (q != c3end) {
                if (!(*(f32*)(cur + 4) > *(f32*)(q + 0))) {
                    break;
                }
                emitPair(arg0_, *(void**)(cur + 8), *(void**)(q + 8));
                q += 12;
            }
        }
        cur += 12;
    }
}

extern "C" u8 fn_1_262B38(void* arg0_, void* arg1_, void* arg2_) {
    char* arg0 = (char*)arg0_;
    char* arg1 = (char*)arg1_;
    char* arg2 = (char*)arg2_;
    char* body1 = *(char**)(arg1 + 0x18);
    char* body2 = *(char**)(arg2 + 0x18);
    if (body1 == body2) {
        return 0;
    }
    if ((*(u8*)(body1 + 0x18) & 0x20) == 0 &&
        (*(u8*)(body2 + 0x18) & 0x20) == 0) {
        return 0;
    }
    u8 overlap = 0;
    if (!(*(f32*)(arg1 + 0x20) > *(f32*)(arg2 + 0x30)) &&
        !(*(f32*)(arg1 + 0x30) < *(f32*)(arg2 + 0x20)) &&
        !(*(f32*)(arg1 + 0x24) > *(f32*)(arg2 + 0x34)) &&
        !(*(f32*)(arg1 + 0x34) < *(f32*)(arg2 + 0x24)) &&
        !(*(f32*)(arg1 + 0x28) > *(f32*)(arg2 + 0x38)) &&
        !(*(f32*)(arg1 + 0x38) < *(f32*)(arg2 + 0x28))) {
        overlap = 1;
    }
    if (overlap == 0) {
        return 0;
    }
    if (*(s32*)(arg1 + 0x14) == 0x400 &&
        *(s32*)(arg2 + 0x14) == 0x400) {
        void* t28 = *(void**)(arg1 + 0x1F0);
        void* t27 = *(void**)(arg2 + 0x1F0);
        if (t28 != 0 && t27 != 0) {
            fn_1_28EE64(arg1_);
            fn_1_28EE64(arg2_);
            fn_1_28EE64(arg2_);
            fn_1_28EE64(arg1_);
            f32 l10[16];
            fn_1_2F1884(l10, arg1 + 0x150);
            f32 l50[12];
            fn_1_2F1F24(l50, l10, arg2 + 0x150);
            f32 l90[12];
            fn_1_2F1884(l90, (char*)t28 + 0x20);
            f32 lD0[12];
            fn_1_2F1F24(lD0, l90, l50);
            f32 l110[12];
            fn_1_2F1F24(l110, lD0, (char*)t27 + 0x20);
            f32 copy150[12];
            for (s32 i = 0; i < 12; i++) {
                copy150[i] = l110[i];
            }
            u8 res = fn_1_284CA0(t28, copy150,
                                 (char*)t28 + 0x10, (char*)t27 + 0x10,
                                 *(f32*)(arg0 + 0x14),
                                 l110[9], l110[8], l110[7], l110[6],
                                 l110[5], l110[4], l110[3], l110[2],
                                 l110[1], l110[0]);
            if (res == 0) {
                return 0;
            }
        }
    }
    if (*(u32*)(arg1 + 0x54) != 0 && *(u32*)(arg2 + 0x54) != 0 &&
        fn_1_262828(arg0_, *(u32*)(arg1 + 0x54),
                    *(u32*)(arg2 + 0x54)) == 0) {
        return 0;
    }
    UserFn userFn = *(UserFn*)(arg0 + 0xA8);
    if (userFn != 0) {
        return userFn(arg1_, arg2_);
    }
    return 1;
}

extern "C" void fn_1_262DAC(void* arg0_, void* arg1_, void* arg2_) {
    char* arg0 = (char*)arg0_;
    char* arg1 = (char*)arg1_;
    char* arg2 = (char*)arg2_;
    if (fn_1_262B38(arg0_, arg1_, arg2_) != 0) {
        void* pair[2];
        pair[0] = arg1_;
        pair[1] = arg2_;
        s32 a14 = *(s32*)(arg1 + 0x14);
        s32 b14 = *(s32*)(arg2 + 0x14);
        if (a14 < b14 ||
            (a14 == b14 &&
             *(u32*)(arg1 + 0x50) < *(u32*)(arg2 + 0x50))) {
            pair[0] = arg2_;
            pair[1] = arg1_;
        }
        u8 emit = 1;
        if (*(u32*)(arg0 + 0x50) != 0) {
            s32 keyHi = (s32)pair[1];
            s32 keyLo = (s32)pair[0] + (keyHi >> 31);
            s32 keyStruct[2];
            keyStruct[0] = keyLo;
            keyStruct[1] = keyHi;
            void* found;
            fn_1_263250(&found, arg0 + 0x50, keyStruct);
            if (found != (void*)(arg0 + 0x54)) {
                emit = 0;
            }
        }
        if (emit != 0) {
            fn_1_2632EC(arg0 + 0x44,
                        *(char**)(arg0 + 0x4C) +
                            *(s32*)(arg0 + 0x48) * 8,
                        1, pair);
        }
    }
}

extern "C" void fn_1_262EAC(void* arg0_, u8 arg1, u8 arg2) {
    char* arg0 = (char*)arg0_;
    if (arg1 != 0) {
        void** p = *(void***)(arg0 + 0x30);
        while (p < *(void***)(arg0 + 0x30) + *(s32*)(arg0 + 0x2C)) {
            void* obj = *p;
            if ((*(u8*)(*(char**)((char*)obj + 0x18) + 0x18) & 0x20) != 0) {
                fn_1_23A1C8(arg0 + 0x1C,
                            *(char**)(arg0 + 0x24) +
                                *(s32*)(arg0 + 0x20) * 4,
                            1, p);
                *p = *(void**)(*(char**)(arg0 + 0x30) +
                               (*(s32*)(arg0 + 0x2C) - 1) * 4);
                *(s32*)(arg0 + 0x2C) = *(s32*)(arg0 + 0x2C) - 1;
                *(u8*)(arg0 + 0x185) = 1;
            } else {
                p++;
            }
        }
        *(s32*)(arg0 + 0xA4) = 0;
    }
    if (arg2 != 0) {
        void** p = *(void***)(arg0 + 0x24);
        while (p < *(void***)(arg0 + 0x24) + *(s32*)(arg0 + 0x20)) {
            void* obj = *p;
            if ((*(u8*)(*(char**)((char*)obj + 0x18) + 0x18) & 0x20) == 0) {
                fn_1_23A1C8(arg0 + 0x28,
                            *(char**)(arg0 + 0x30) +
                                *(s32*)(arg0 + 0x2C) * 4,
                            1, p);
                *p = *(void**)(*(char**)(arg0 + 0x24) +
                               (*(s32*)(arg0 + 0x20) - 1) * 4);
                *(s32*)(arg0 + 0x20) = *(s32*)(arg0 + 0x20) - 1;
                *(u8*)(arg0 + 0x185) = 1;
            } else {
                p++;
            }
        }
    }
}

extern "C" void fn_1_263020(void* arg0_, void* arg1_) {
    char* lo = (char*)arg0_;
    char* hi = (char*)arg1_;
    for (;;) {
        s32 n = (s32)((hi - lo) / 12);
        if (n <= 1) {
            return;
        }
        if (n <= 0x14) {
            fn_1_263C48(lo, hi);
            return;
        }
        if (lbl_1_bss_66B30 == 0) {
            lbl_1_bss_66B2C = -4;
            lbl_1_bss_66B30 = 1;
        }
        s32 c1 = lbl_1_bss_66B2C;
        s32 c1next = c1 + 1;
        lbl_1_bss_66B2C = c1next;
        s32 idx1 = n / 4 + (c1 - (c1 / 5) * 5);
        if (c1next >= 5) {
            lbl_1_bss_66B2C = -4;
        }
        s32 c2 = lbl_1_bss_66B2C;
        s32 c2next = c2 + 1;
        lbl_1_bss_66B2C = c2next;
        s32 idx2 = (n * 3) / 4 + (c2 - (c2 / 5) * 5);
        if (c2next >= 5) {
            lbl_1_bss_66B2C = -4;
        }
        char* last = hi - 12;
        fn_1_263778(lo + idx1 * 12, lo + idx2 * 12, last);
        struct Pivot {
            u8 b;
            char pad[3];
            void* ptr;
        };
        struct Pivot piv;
        u8 garbage;
        piv.b = garbage;
        piv.ptr = last;
        char* part = (char*)fn_1_263898(lo, last, &piv);
        if (part == lo) {
            f32 t0 = *(f32*)(part + 0);
            f32 t1 = *(f32*)(part + 4);
            s32 t2 = *(s32*)(part + 8);
            *(f32*)(part + 0) = *(f32*)(last + 0);
            *(f32*)(part + 4) = *(f32*)(last + 4);
            *(s32*)(part + 8) = *(s32*)(last + 8);
            *(f32*)(last + 0) = t0;
            *(f32*)(last + 4) = t1;
            *(s32*)(last + 8) = t2;
            struct Pivot piv2;
            piv2.b = garbage;
            piv2.ptr = lo;
            struct Pivot pivUnused;
            pivUnused.b = garbage;
            pivUnused.ptr = lo;
            lo = (char*)fn_1_263A58(part + 12, hi, &piv2);
            (void)pivUnused;
            continue;
        }
        s32 nLeft = (s32)((part - lo) / 12);
        s32 nRight = (s32)((hi - part) / 12);
        if (nLeft < nRight) {
            fn_1_263020(lo, part);
            lo = part;
        } else {
            fn_1_263020(part, hi);
            hi = part;
        }
    }
}
