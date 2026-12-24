// main_rel unit .text 0x2E4294-0x2E50DC
//
// qhull: the visible-facet / partition step around qh_partitionall and the
// point-to-facet search it drives. Equivalent C: qhull's structures are not
// transferred; fields are read at their retail offsets, as in rel_2bd100.cpp.
// Globals: lbl_1_bss_673E0 (qh, "A"), lbl_1_bss_67F78 (qh statistics, "B").
//
// Set: u32 maxsize, then elements from +4; the element at index maxsize holds the count.
// Facet: 0x0 max outside, 0x1C next, 0x2C outside set, 0x30 coplanar set,
// 0x3D flags (0x10 in list, 0x20 flag). Point: 0x8 facet id, 0xC normal.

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

extern "C" {
extern char lbl_1_bss_673E0[];
extern char lbl_1_bss_67F78[];
extern int __float_max[];

extern char lbl_1_rodata_23B08[];
extern char lbl_1_rodata_23C50[];
extern char lbl_1_rodata_23CC8[];
extern char lbl_1_rodata_23CCC[];
extern char lbl_1_rodata_23D28[];

void fn_1_2BB1B4(void* ctx, const char* fmt, ...);
void fn_1_2ED2D0(s32 code, void* a, void* b);
void fn_1_2ED2C8(void* a, s32 b, s32 c);
void fn_1_2ED2CC(const char* msg, void* a, void* b, s32 c, s32 d);
void fn_80007FB0(void* pool, void* object);
s32 fn_1_2DA8F8(void* p);
void fn_1_2DA868(void* f);
void fn_1_2DC684(void* f);
void fn_1_2DFA44(void* f);
void fn_1_2E7638(void** p);
void* fn_1_2E7AEC(s32 n, void* g);
s32 fn_1_2E7D68(void* set);
void fn_1_2E6D44(void* set, s32 n);
void* fn_1_2E84CC(s32 n);
void* fn_1_2E85C8(void* set);
void fn_1_2E89E4(void* set);
void fn_1_2E95DC(void* set, void* elem);
void fn_1_2E99B4(void* set, void* elem, ...);
void* fn_1_2BD98C(f32* point, void* startfacet, f32* dist, s32 bestoutside, s32* isoutside, s32* numpart);
void* fn_1_2BE124(f32* point, void* start, s32 a, s32 b, s32 c, f32* dist, s32* isout, s32* numpart);
void fn_1_2BE5E0(f32* point, void* facet, f32* dist);
f32 fn_1_2BD21C(void* a, void* b);
}

// Retail: the precision check that calls fn_80007FB0 (object 3, the
// precision error code) when the hull is degenerate and the limit is open.
extern "C" void fn_1_2E4294(void) {
    if (QA(void*, 0xA6C) != 0 && QA(u32, 0xAC) == 0 && QA(u32, 0x74) == 0 &&
        QA(f32, 0xA80) < FLTMAX * RF(lbl_1_rodata_23B08)) {
        fn_80007FB0(lbl_1_bss_673E0 + 0x844, (void*)3);
    }
}

extern "C" void fn_1_2E4534(void* a1, void* a2);
extern "C" void fn_1_2E48BC(void* a1, void* a2, f32* p);

// Walks the facet list and the pending set, appending the points of each
// facet's set to *out. mode != 0 selects fn_1_2E4534, else fn_1_2E48BC.
extern "C" void fn_1_2E4308(void* mode, s32* out) {
    if (QA(u32, 0xA0) != 0 && QA(f32, 0xC) < QA(f32, 0xA8C)) {
        QA(f32, 0xC) = QA(f32, 0xA8C);
    }
    *out = 0;
    void* f = QA(void*, 0xA28);
    while (f != 0 && (FLD(u8, f, 0x3D) & 0x10)) {
        if (FLD(void*, f, 0x2C) == 0 && FLD(void*, f, 0x30) == 0) {
            f = FLD(void*, f, 0x1C);
            continue;
        }
        void* r29 = FLD(void*, f, 0x10);
        s32 r26 = 0;
        while (r29 != 0 && (FLD(u8, r29, 0x3D) & 0x10)) {
            s32 a5c = QA(u32, 0xA5C);
            r29 = FLD(void*, r29, 0x10);
            if ((u32)r26 > (u32)a5c) fn_1_2DFA44(f);
            r26++;
        }
        if (r29 == 0) r29 = QA(void*, 0xA24);
        if (r29 == QA(void*, 0xA1C)) {
            fn_1_2BB1B4(QA(void*, 0xA04), lbl_1_rodata_23C50);
            fn_1_2ED2D0(3, 0, 0);
        }
        void* s = FLD(void*, f, 0x2C);
        if (s != 0) {
            s32 n = fn_1_2E7D68(s);
            *out += n;
            QA(u32, 0xA54) -= n;
            void** p = elems(s);
            void* e;
            while ((e = *p++) != 0) fn_1_2E4534(e, r29);
        }
        void* s2 = FLD(void*, f, 0x30);
        if (s2 != 0 && (QA(u32, 0x64) + QA(u32, 0x1F4) + QA(u32, 0x60)) != 0) {
            fn_1_2E7D68(s2);
            void** p = elems(s2);
            void* e;
            while ((e = *p++) != 0) {
                if (mode != 0) fn_1_2E4534(e, r29);
                else fn_1_2E48BC(e, r29, 0);
            }
        }
        f = FLD(void*, f, 0x1C);
    }
    void* a = QA(void*, 0xAE4);
    if (a != 0) {
        void** p = elems(a);
        void* e;
        while ((e = *p++) != 0) {
            void* f8 = FLD(void*, e, 8);
            if (f8 == 0) continue;
            if (mode == 0) fn_1_2E48BC(f8, QA(void*, 0xA24), 0);
            else fn_1_2E4534(f8, QA(void*, 0xA24));
        }
    }
}

// Adds one point (a1) to a facet's outside set and keeps the furthest one.
extern "C" void fn_1_2E4534(void* a1, void* a2) {
    f32 t10;
    s32 t0c = 0, t08 = 0;
    void* f;
    if (QA(u32, 0xA98) != 0) {
        f = fn_1_2BD98C((f32*)a1, a2, &t10, QA(u32, 0x18), &t0c, &t08);
    } else {
        f = fn_1_2BE124((f32*)a1, a2, QA(u32, 0x18), 1, 0, &t10, &t0c, &t08);
    }
    QB(u32, 0x314) += 1;
    QB(u32, 0x288) += t08;
    if (QA(u32, 0x668) != 0) {
        if (QA(u32, 0x30) != 0 && t0c == 0 && t10 >= -QA(f32, 0x70)) {
            fn_1_2E4294();
        }
        if (QA(u32, 0x1F4) != 0) {
            if (t10 >= -QA(f32, 0x670)) t0c = 1;
        } else {
            if (t10 >= -QA(f32, 0x70)) t0c = 1;
        }
    }
    if (t0c != 0) {
        void* set = FLD(void*, f, 0x2C);
        if (set == 0 || fn_1_2E85C8(set) == 0) {
            fn_1_2E99B4(ADDR(f, 0x2C), a1);
            if (!(FLD(u8, f, 0x3D) & 0x20)) {
                fn_1_2DA868(f);
                fn_1_2DC684(f);
            }
            FLD(f32, f, 0) = t10;
        } else if (FLD(f32, f, 0) < t10) {
            fn_1_2E99B4(ADDR(f, 0x2C), a1);
            FLD(f32, f, 0) = t10;
        } else {
            fn_1_2E95DC(ADDR(f, 0x2C), a1);
        }
        QA(u32, 0xA54) += 1;
        return;
    }
    if (QA(u32, 0x30) != 0 || t10 >= -QA(f32, 0x70)) {
        QB(u32, 0x80) += 1;
        if (QA(u32, 0x30) != 0) fn_1_2E4294();
        if (QA(u32, 0x60) + QA(u32, 0x1F4) != 0 || t10 > QA(f32, 0xA88)) {
            fn_1_2E48BC(a1, f, &t10);
        }
        return;
    }
    if (QA(u32, 0x1F4) != 0 && t10 > -QA(f32, 0x670)) {
        QB(u32, 0x290) += 1;
        fn_1_2E48BC(a1, f, &t10);
        return;
    }
    QB(u32, 0x284) += 1;
    if (QA(u32, 0x64) != 0) fn_1_2E48BC(a1, f, &t10);
}

// Single-point insertion into a facet's set, used by the search above.
extern "C" void fn_1_2E48BC(void* a1, void* a2, f32* p) {
    f32 t14;
    s32 t08 = 0, t0c = 0;
    void* r31;
    QA(u32, 0xAD0) = 1;
    if (p == 0) {
        if (QA(u32, 0xA98) != 0) {
            r31 = fn_1_2BD98C((f32*)a1, a2, &t14, 1, &t08, &t0c);
        } else {
            r31 = fn_1_2BE124((f32*)a1, a2, 1, 0, QA(u32, 0x30), &t14, &t08, &t0c);
        }
        QB(u32, 0x310) += 1;
        QB(u32, 0x278) += t0c;
        if (QA(u32, 0x30) == 0 && QA(u32, 0x64) == 0) {
            if (QA(u32, 0x1F4) != 0) {
                if (t14 < -QA(f32, 0x670)) {
                    QB(u32, 0x7C) += 1;
                    return;
                }
            } else if (t14 < -QA(f32, 0x70)) {
                QB(u32, 0x7C) += 1;
                return;
            }
        }
    } else {
        t14 = *p;
        r31 = a2;
    }
    if (t14 > QA(f32, 0xA88)) {
        if (p == 0 && a2 != r31) {
            QB(u32, 0x274) += 1;
            f32 d = fn_1_2BD21C(FLD(void*, a2, 0xC), FLD(void*, r31, 0xC));
            if (d < RF(lbl_1_rodata_23CC8)) {
                QB(u32, 0x27C) += 1;
                s32 saved = QA(u32, 0xA98);
                QA(u32, 0xA98) = 0;
                fn_1_2E4534(a1, r31);
                QA(u32, 0xA98) = saved;
                return;
            }
        }
        QA(f32, 0xA88) = t14;
        if (t14 > QA(f32, 0x1C0)) {
            s32 id = fn_1_2DA8F8(a1);
            fn_1_2BB1B4(QA(void*, 0xA04), lbl_1_rodata_23CCC, t14, id,
                        FLD(s32, a2, 0x38), FLD(s32, r31, 0x38), QA(u32, 0xA78));
            fn_1_2ED2CC(lbl_1_rodata_23D28, a2, r31, 0, 0);
        }
    }
    if (QA(u32, 0x60) + QA(u32, 0x64) + QA(u32, 0x1F4) != 0) {
        void* r29n = fn_1_2E85C8(FLD(void*, r31, 0x30));
        if (r29n != 0) {
            QB(u32, 0x4C) += 1;
            f32 t10;
            fn_1_2BE5E0((f32*)r29n, r31, &t10);
            if (t10 < t14) {
                fn_1_2E99B4(ADDR(r31, 0x30), a1);
            } else {
                fn_1_2E95DC(ADDR(r31, 0x30), a1);
            }
        } else {
            fn_1_2E99B4(ADDR(r31, 0x30), a1);
        }
    }
}

// Partitions the points a2 (stride qh.1F8 words) over the facets in a1: builds
// the per-point slot array and assigns each facet its outside set.
extern "C" void fn_1_2E4B88(void* a1, void* a2, s32 a3) {
    f32 f31 = -FLTMAX;
    f32 f30;
    void* buf = fn_1_2E7AEC(a3, a2);
    QA(u32, 0xA54) = 0;
    if (a3 != 0) {
        s32 stride = 4 * QA(u32, 0x1F8);
        char* ptr = (char*)a2;
        void** slots = elems(buf);
        for (s32 i = 0; i < a3; i++) {
            slots[i] = ptr;
            ptr += stride;
        }
    }
    fn_1_2E6D44(buf, a3);
    if (a1 != 0) {
        void** p = elems(a1);
        void* e;
        while ((e = *p++) != 0) {
            s32 id = fn_1_2DA8F8(FLD(void*, e, 8));
            if (id >= 0) elems(buf)[id] = 0;
        }
    }
    {
        s32 id = fn_1_2DA8F8(QA(void*, 0x44));
        if (id >= 0 && id != QA(s32, 0x1A8) - 1 && id != -1 - QA(s32, 0x1AC)) {
            elems(buf)[id] = 0;
        }
    }
    if (QA(void*, 0x50) != 0 && QA(u32, 0x9C) != 0 && QA(u32, 0x7C) == 0) {
        s32 id = fn_1_2DA8F8(QA(void*, 0x50));
        if (id >= 0) elems(buf)[id] = 0;
    }
    if (QA(u32, 0x18) == 0) {
        s32 flag = QA(u32, 0x7C) != 0;
        f32 f2 = QA(f32, 0xA88);
        f32 x = QA(f32, 0xC) * (f32)(flag + 1);
        if (x >= f2) f2 = x;
        s32 r8 = QB(u32, 0x30C);
        s32 r7 = r8 ^ 0x32;
        s32 r6 = r7 >> 1;
        s32 t = r6 - (r7 & r8);
        s32 cnt = (s32)((u32)t >> 31) + 1;
        QB(u32, 0x314) = QA(u32, 0x200) - QA(u32, 0x1F8) - 1;
        f30 = (f32)cnt * f2;
        void* node = QA(void*, 0xA18);
        s32 div = QA(u32, 0xA4C);
        while (node != 0 && FLD(void*, node, 0x1C) != 0) {
            FLD(void*, node, 0x2C) = fn_1_2E84CC(a3 / div + 100);
            div--;
            s32 count = 0;
            void* best = 0;
            f32 bestd = 0;
            if (buf != 0) {
                s32 n = fn_1_2E7D68(buf);
                void* cur = elems(buf)[0];
                for (s32 k = 0; k < n; k++) {
                    if (cur != 0) {
                        QB(u32, 0x28C) += 1;
                        f32 dist;
                        fn_1_2BE5E0((f32*)cur, node, &dist);
                        if (dist < f30) {
                            elems(buf)[count] = cur;
                            count++;
                        } else {
                            QA(u32, 0xA54) += 1;
                            if (best == 0) {
                                bestd = dist;
                                best = cur;
                            } else if (dist > bestd) {
                                fn_1_2E99B4(ADDR(node, 0x2C), best);
                                bestd = dist;
                                best = cur;
                            } else {
                                fn_1_2E99B4(ADDR(node, 0x2C), cur);
                            }
                        }
                    }
                    cur = elems(buf)[k + 1];
                }
            }
            if (best != 0) {
                fn_1_2E99B4(ADDR(node, 0x2C), best);
                FLD(f32, node, 0) = bestd;
            } else {
                fn_1_2E89E4(ADDR(node, 0x2C));
            }
            fn_1_2E6D44(buf, count);
            node = FLD(void*, node, 0x1C);
        }
    }
    if (QA(u32, 0x18) != 0 || QA(u32, 0x7C) != 0 || QA(u32, 0x60) != 0 || QA(u32, 0x64) != 0) {
        QA(u32, 0xA98) = 1;
        if (buf != 0) {
            s32 n = fn_1_2E7D68(buf);
            void* cur = elems(buf)[0];
            for (s32 k = 0; k < n; k++) {
                if (cur != 0) fn_1_2E4534(cur, QA(void*, 0xA18));
                cur = elems(buf)[k + 1];
            }
        }
        QA(u32, 0xA98) = 0;
    }
    {
        s32 a288 = QB(u32, 0x288);
        s32 a28c = QB(u32, 0x28C);
        QB(u32, 0x288) = 0;
        QB(u32, 0x28C) = a28c + a288;
    }
    fn_1_2E7638(&buf);
    if (QA(s32, 0x58) >= 4) fn_1_2ED2C8(QA(void*, 0xA18), 0, 1);
}
