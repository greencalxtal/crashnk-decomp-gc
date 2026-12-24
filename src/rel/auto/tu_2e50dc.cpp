// main_rel unit .text 0x2E50DC-0x2E5EE8
//
// qhull: the facet-cursor walk that hands out the next facet with outside points
// (fn_1_2E50DC), the per-point partition over the facet list (fn_1_2E53E8), a
// small log helper (fn_1_2E5868), the per-frame statistics pass (fn_1_2E58B4) and
// the final sweep over the facet list (fn_1_2E5CDC). Equivalent C: qhull's
// structures are not transferred; fields are read at their retail offsets, as in
// tu_2e4294.cpp. Globals: lbl_1_bss_673E0 (qh, "A"), lbl_1_bss_67F78 (qh
// statistics, "B"), lbl_1_bss_67F10 (per-frame record).
//
// Set: u32 maxsize, then elements from +4; element [maxsize] holds count+1 (0: count is maxsize).
// Facet: 0x0 max outside (f32), 0x4 f32, 0x10 next in visible list, 0x1C next,
// 0x28 point set, 0x2C outside set, 0x30 coplanar set, 0x34 stamp, 0x38 id,
// 0x3D flags (0x10, 0x20, 0x40, 0x80), 0x3E flags (0x10, 0x20), 0x3F flag 0x80.

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

#define FLD(T, p, off) (*(T*)((char*)(p) + (off)))
#define ADDR(p, off) ((void*)((char*)(p) + (off)))
#define QA(T, off) (*(T*)(lbl_1_bss_673E0 + (off)))
#define QB(T, off) (*(T*)(lbl_1_bss_67F78 + (off)))
#define FLTMAX (*(f32*)__float_max)
#define RF(name) (*(f32*)(name))

static inline void** elems(void* set) { return (void**)((char*)set + 4); }

// Element [maxsize] holds count + 1; zero means the count is maxsize.
static inline s32 set_count(void* set) {
    u32 maxsize = FLD(u32, set, 0);
    u32 last = (u32)elems(set)[maxsize];
    return last != 0 ? (s32)(last - 1) : (s32)maxsize;
}

extern "C" {
extern char lbl_1_bss_673E0[];
extern char lbl_1_bss_67F78[];
extern char lbl_1_bss_67F10[];
extern int __float_max[];

extern char lbl_1_rodata_23B08[];
extern char lbl_1_rodata_23CC8[];
extern char lbl_1_rodata_23D30[];
extern char lbl_1_rodata_23D34[];
extern char lbl_1_rodata_23DA4[];
extern char lbl_1_rodata_23DAC[];
extern char lbl_1_rodata_23DF8[];
extern char lbl_1_rodata_23E00[];
extern char lbl_1_rodata_23E58[];
extern char lbl_1_rodata_23E64[];
extern char lbl_1_rodata_23EF4[];
extern char lbl_1_rodata_23FB8[];
extern char lbl_1_rodata_24030[];
extern char lbl_1_rodata_24080[];
extern char lbl_1_rodata_240C4[];

u32 fn_1_237358(void);
s32 fn_1_23737C(void);
void fn_1_2BB1B4(void* ctx, const char* fmt, ...);
void fn_1_2BE5E0(f32* point, void* facet, f32* dist);
s32 fn_1_2C0550(void);
void fn_1_2DA868(void* f);
s32 fn_1_2DA8F8(void* p);
void fn_1_2DC684(void* f);
void fn_1_2DD56C(void);
void fn_1_2DD95C(void* f, void* list);
void fn_1_2DDBF4(void);
void fn_1_2DFA98(void* f);
void fn_1_2DFB78(void);
s32 fn_1_2E6258(void* a, void* b, s32 c);
s32 fn_1_2E7D68(void* set);
void* fn_1_2E85C8(void* set);
void fn_1_2E89E4(void* set);
void* fn_1_2E8E74(void* set, s32 n);
void* fn_1_2E9004(void* list);
void fn_1_2ED2C8(void* a, s32 b, s32 c);
void fn_1_2ED2CC(const char* msg, void* a, void* b, s32 c, s32 d);
void fn_1_2ED2D0(s32 code, void* a, void* b);
void fn_80007FB0(void* pool, void* object);
double floor(double x);
}

// Walks the facet cursor (qh.A20) over the facet list, dropping facets with no
// outside points. Returns the next facet to process (0 when the list is done);
// *out receives that facet.
extern "C" void* fn_1_2E50DC(void** out) {
    for (;;) {
        void* r28 = QA(void*, 0xA20);
        if (r28 == QA(void*, 0xA1C)) return 0;
        void* set = FLD(void*, r28, 0x2C);
        if (set == 0) {
            QA(void*, 0xA20) = FLD(void*, r28, 0x1C);
            continue;
        }
        if (set_count(set) == 0) {
            fn_1_2E89E4(ADDR(r28, 0x2C));
            QA(void*, 0xA20) = FLD(void*, r28, 0x1C);
            continue;
        }
        if (QA(u32, 0x668) != 0) {
            if (FLD(u8, r28, 0x3E) & 0x20) fn_1_2DFA98(r28);
            fn_1_2E85C8(FLD(void*, r28, 0x2C));
            if (FLD(f32, r28, 0) < QA(f32, 0xC)) {
                QA(void*, 0xA20) = FLD(void*, r28, 0x1C);
                continue;
            }
        }
        if (QA(u32, 0x17C) == 0 && QA(u32, 0x1D8) == 0) {
            if (QA(u32, 0xA4) != 0) {
                fn_1_2DFB78();
                r28 = QA(void*, 0xA20);
            }
            *out = r28;
            return fn_1_2E9004(FLD(void*, r28, 0x2C));
        }
        if (QA(u32, 0x17C) == 0) {
            // Only reached with 0x1D8 set: the facet hanging off the sentinel.
            void* g = FLD(void*, QA(void*, 0xA1C), 0x18);
            void* r = fn_1_2E9004(FLD(void*, g, 0x2C));
            if (r != 0) {
                *out = g;
                return r;
            }
            if (FLD(void*, g, 0x2C) != 0) fn_1_2E89E4(ADDR(g, 0x2C));
            fn_1_2DA868(g);
            fn_1_2DD95C(g, ADDR(lbl_1_bss_673E0, 0xA18));
            continue;
        }
        // Subtract the counts of the facets before the cursor, then walk
        // forward until the running total falls inside one facet's set.
        s32 r26 = 0;
        if (QA(u32, 0x668) != 0) {
            void* p = QA(void*, 0xA18);
            while (p != 0 && FLD(void*, p, 0x1C) != 0) {
                if (p == QA(void*, 0xA20)) break;
                void* s = FLD(void*, p, 0x2C);
                if (s != 0) r26 += fn_1_2E7D68(s);
                p = FLD(void*, p, 0x1C);
            }
        }
        s32 n = fn_1_2C0550();
        f32 f31 = (f32)n / RF(lbl_1_rodata_23D30);
        f32 prod = f31 * (f32)(QA(s32, 0xA54) - r26);
        r26 = (s32)(f32)floor((double)prod);
        void* r28c = QA(void*, 0xA20);
        while (r28c != 0 && FLD(void*, r28c, 0x1C) != 0) {
            void* s = FLD(void*, r28c, 0x2C);
            if (s != 0) {
                s32 cnt = set_count(s);
                if (cnt == 0) {
                    fn_1_2E89E4(ADDR(r28c, 0x2C));
                } else {
                    if (cnt > r26) {
                        *out = r28c;
                        return fn_1_2E8E74(s, r26);
                    }
                    r26 -= cnt;
                }
            }
            r28c = FLD(void*, r28c, 0x1C);
        }
        fn_1_2BB1B4(QA(void*, 0xA04), lbl_1_rodata_23D34, (double)f31, QA(u32, 0xA54), r26 + 1);
        fn_1_2ED2D0(5, 0, 0);
    }
}

// Partitions one point (pt) against the facets of the visible list: stamps
// each facet's outside set and advances the counters cnt_a / cnt_b.
extern "C" void fn_1_2E53E8(f32* pt, void* facet, s32* cnt_a, s32* cnt_b) {
    s32 r18 = 0;
    f32 dist;
    *cnt_b = 0;
    *cnt_a = 0;
    QB(u32, 0x320) += 1;
    fn_1_2DA868(facet);
    fn_1_2DC684(facet);
    QA(u32, 0xA2C) = 1;
    if (FLD(u8, facet, 0x3E) & 0x10) *cnt_a += 1;
    QA(void*, 0xA28) = facet;
    FLD(u8, facet, 0x3D) |= 0x10;
    FLD(void*, facet, 0x10) = 0;
    if (QA(s32, 0x58) >= 4) fn_1_2ED2CC(lbl_1_rodata_23DA4, facet, 0, 0, 0);

    void* pool = ADDR(lbl_1_bss_673E0, 0x844);
    QA(u32, 0xAC4) += 1;
    for (void* f = QA(void*, 0xA28); f != 0 && (FLD(u8, f, 0x3D) & 0x10); f = FLD(void*, f, 0x1C)) {
        if ((FLD(u8, f, 0x3D) & 0x40) && QA(u32, 0x1CC) == 0) {
            fn_1_2BB1B4(QA(void*, 0xA04), lbl_1_rodata_23DAC);
            fn_1_2ED2D0(5, f, 0);
        }
        FLD(u32, f, 0x34) = QA(u32, 0xAC4);
        void* s = FLD(void*, f, 0x28);
        if (s == 0) continue;
        void** ep = elems(s);
        void* e;
        while ((e = *ep++) != 0) {
            if (FLD(u32, e, 0x34) == QA(u32, 0xAC4)) continue;
            FLD(u32, e, 0x34) = QA(u32, 0xAC4);
            QB(u32, 0x268) += 1;
            fn_1_2BE5E0(pt, e, &dist);
            if (dist > QA(f32, 0x8C)) {
                QB(u32, 0x320) += 1;
                fn_1_2DA868(e);
                fn_1_2DC684(e);
                FLD(u8, e, 0x3D) |= 0x10;
                FLD(void*, e, 0x10) = 0;
                QA(u32, 0xA2C) += 1;
                if (FLD(u8, e, 0x3E) & 0x10) *cnt_a += 1;
                if (QA(s32, 0x58) >= 4) fn_1_2ED2CC(lbl_1_rodata_23DA4, e, 0, 0, 0);
                continue;
            }
            if (dist > -QA(f32, 0x70)) {
                FLD(u8, e, 0x3F) |= 0x80;
                QB(u32, 0x78) += 1;
                if (QA(void*, 0xA6C) != 0 && QA(u32, 0xAC) == 0 && QA(u32, 0x74) == 0 &&
                    QA(f32, 0xA80) < FLTMAX * RF(lbl_1_rodata_23B08)) {
                    fn_80007FB0(pool, (void*)3);
                }
                if (QA(u32, 0x7C) != 0) {
                    if (dist > RF(lbl_1_rodata_23CC8)) {
                        if (QA(f32, 0xA88) < dist) QA(f32, 0xA88) = dist;
                        if (QA(f32, 0xA8C) < dist) QA(f32, 0xA8C) = dist;
                        if (FLD(f32, e, 4) < dist) FLD(f32, e, 4) = dist;
                    } else if (QA(f32, 0xA90) > dist) {
                        QA(f32, 0xA90) = dist;
                    }
                }
            } else {
                FLD(u8, e, 0x3F) &= ~0x80;
            }
            QB(u32, 0x308) += 1;
            r18 += 1;
            if (FLD(u8, e, 0x3E) & 0x10) *cnt_b += 1;
            if (QA(s32, 0x58) >= 4) fn_1_2ED2CC(lbl_1_rodata_23DF8, e, 0, 0, 0);
        }
    }
    if (r18 == 0) {
        if (QA(u32, 0xA6C) != 0 && QA(u32, 0xAC) == 0 && QA(u32, 0x74) == 0 &&
            QA(f32, 0xA80) < FLTMAX * RF(lbl_1_rodata_23B08)) {
            fn_80007FB0(pool, (void*)3);
        }
        s32 id = fn_1_2DA8F8(pt);
        fn_1_2BB1B4(QA(void*, 0xA04), lbl_1_rodata_23E00, id);
        fn_1_2ED2C8(QA(void*, 0xA18), 0, 1);
        fn_1_2ED2D0(3, 0, 0);
    }
    if (QA(s32, 0x58) >= 4 && QA(s32, 0xA4C) < 0x32) fn_1_2DD56C();
}

// Logs the fixed message, then reports code; a and b are passed through untouched.
extern "C" void fn_1_2E5868(s32 code, void* a, void* b) {
    fn_1_2ED2CC(lbl_1_rodata_23E58, a, b, 0, 0);
    fn_1_2ED2D0(code, 0, 0);
}

// Per-frame statistics pass for the point a1 / facet a2 (a1 == 0: the
// frame-level record only, without a point).
extern "C" void fn_1_2E58B4(void* a1, void* a2) {
    f32 t10 = RF(lbl_1_rodata_23CC8);
    QA(u32, 0xB1C) = QA(u32, 0x16C);
    QA(u32, 0x16C) = 0;
    if (a1 == 0) {
        u32 t = fn_1_237358();
        f32 f31 = (f32)(u32)(t - QA(u32, 0xA68));
        f32 f0 = (f32)(u32)fn_1_23737C();
        f31 = f31 / f0;
        s32 r27 = QB(s32, 0x90) + (QB(s32, 0x30C) - QB(s32, 0x94));
        fn_1_2BB1B4(QA(void*, 0xA04), lbl_1_rodata_23E64, (double)f31, QA(s32, 0xA5C) - 1, r27,
                    QA(s32, 0xA4C), QA(s32, 0xA50), QA(s32, 0xA78));
        return;
    }
    s32 id = fn_1_2DA8F8(a1);
    if (QA(s32, 0x1BC) == id) {
        QA(s32, 0x58) = QA(s32, 0x1B4);
        FLD(s32, lbl_1_bss_67F10, 0x38) = QA(s32, 0x1B4);
    } else if (QA(s32, 0x1BC) != -1 && QA(f32, 0x1C0) < FLTMAX * RF(lbl_1_rodata_23B08)) {
        QA(s32, 0x58) = 0;
        FLD(s32, lbl_1_bss_67F10, 0x38) = 0;
    }
    s32 r4 = QA(s32, 0x180);
    if (r4 != 0 && (u32)(QA(s32, 0xA5C) - 1) > (u32)(QA(s32, 0xB14) + r4)) {
        QA(s32, 0xB14) = QA(s32, 0xA5C) - 1;
        u32 t = fn_1_237358();
        f32 f31 = (f32)(u32)(t - QA(u32, 0xA68));
        f32 f0 = (f32)(u32)fn_1_23737C();
        QB(u32, 0xCC) += 1;
        f31 = f31 / f0;
        s32 r27 = QB(s32, 0x90) + (QB(s32, 0x30C) - QB(s32, 0x94));
        fn_1_2BE5E0((f32*)a1, a2, &t10);
        s32 loc8 = QA(s32, 0xA64);
        s32 locc = a2 != 0 ? FLD(s32, a2, 0x38) : -1;
        fn_1_2BB1B4(QA(void*, 0xA04), lbl_1_rodata_23EF4, (double)f31, QA(s32, 0xA5C) - 1, r27,
                    QA(s32, 0xA4C), QA(s32, 0xA50), QA(s32, 0xA54) + 1, id, loc8, locc, (double)t10);
    } else if (QA(s32, 0x58) >= 1) {
        u32 t = fn_1_237358();
        f32 f31 = (f32)(u32)(t - QA(u32, 0xA68));
        f32 f0 = (f32)(u32)fn_1_23737C();
        f31 = f31 / f0;
        fn_1_2BE5E0((f32*)a1, a2, &t10);
        fn_1_2BB1B4(QA(void*, 0xA04), lbl_1_rodata_23FB8, (double)t10, id, QA(s32, 0xA64),
                    QA(s32, 0xA4C), a2 != 0 ? FLD(s32, a2, 0x38) : -1, QA(s32, 0xA54) + 1,
                    QA(s32, 0xA78), (double)f31);
    }
    if ((u32)QA(u32, 0xAC4) > 0x7FFFFFFFu) {
        QA(u32, 0xAC4) = 0;
        for (void* p = QA(void*, 0xA18); p != 0 && FLD(void*, p, 0x1C) != 0; p = FLD(void*, p, 0x1C))
            FLD(u32, p, 0x34) = QA(u32, 0xAC4);
    }
    if ((u32)QA(u32, 0xAC8) > 0x7FFFFFFFu) {
        QA(u32, 0xAC8) = 0;
        for (void* p = QA(void*, 0xA40); p != 0 && FLD(void*, p, 0) != 0; p = FLD(void*, p, 0))
            FLD(u32, p, 0x10) = QA(u32, 0xAC8);
    }
    QA(s32, 0xA78) = id;
    QA(u32, 0x16C) = QA(u32, 0xB1C);
}

// Final sweep: reports the facets still in the visible list, then drains the
// outside sets through fn_1_2E50DC / fn_1_2E6258 and reports the leftovers.
extern "C" void fn_1_2E5CDC(void) {
    void* cur = QA(void*, 0xA18);
    while (cur != 0 && FLD(void*, cur, 0x1C) != 0) {
        u8 fl = FLD(u8, cur, 0x3D);
        if ((fl & 0x10) || (fl & 0x20)) {
            fn_1_2BB1B4(QA(void*, 0xA04), lbl_1_rodata_24030, FLD(s32, cur, 0x38));
            fn_1_2ED2D0(5, cur, 0);
        }
        cur = FLD(void*, cur, 0x1C);
    }
    void* r29 = QA(void*, 0xA40);
    while (r29 != 0 && FLD(void*, r29, 0) != 0) {
        if (FLD(u8, r29, 0x17) & 0x08) {
            fn_1_2BB1B4(QA(void*, 0xA04), lbl_1_rodata_24080, (s32)(FLD(u32, r29, 0x14) >> 8));
            fn_1_2ED2CC(lbl_1_rodata_23E58, 0, 0, 0, (s32)r29);
            fn_1_2ED2D0(5, 0, 0);
        }
        s32 id = fn_1_2DA8F8(FLD(void*, r29, 8));
        s32 r4 = QA(s32, 0x1AC);
        if (r4 > 0 && id == r4 - 1) goto done;
        if (r4 < 0 && id == -1 - r4) goto done;
        r4 = QA(s32, 0x1A8);
        if (r4 > 0 && id == r4 - 1) goto done;
        r29 = FLD(void*, r29, 0);
    }
    QA(void*, 0xA20) = QA(void*, 0xA18);
    {
        void* out = 0;
        r29 = fn_1_2E50DC(&out);
        while (r29 != 0) {
            QA(s32, 0xA54) -= 1;
            if (fn_1_2E6258(r29, out, QA(s32, 0xA0)) == 0) break;
            r29 = fn_1_2E50DC(&out);
        }
        if (QA(u32, 0x668) != 0) fn_1_2DDBF4();
        if (QA(s32, 0xA54) != 0 && r29 == 0) {
            fn_1_2BB1B4(QA(void*, 0xA04), lbl_1_rodata_240C4);
            fn_1_2ED2D0(5, 0, 0);
        }
    }
done:
    return;
}
