// main_rel unit .text 0x2E5EE8-0x2E6CD8
//
// qhull (2003.1, qhull.c / qset.c): qh_build_withrestart (fn_1_2E5EE8),
// qh_addpoint (fn_1_2E6258), qh_qhull (fn_1_2E6870) and qh_setzero
// (fn_1_2E6B58). Equivalent C: fields are read at their retail offsets, as in
// tu_2e6cd8.cpp. Globals: lbl_1_bss_673E0 (qh), lbl_1_bss_67F78 (qhstat),
// lbl_1_bss_67F10 (qhmem). Set layout: see tu_2e6cd8.cpp.

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

#define FLD(T, p, off) (*(T*)((char*)(p) + (off)))
#define QH(T, off) (*(T*)(lbl_1_bss_673E0 + (off)))
#define ST(T, off) (*(T*)(lbl_1_bss_67F78 + (off)))
#define QM(T, off) (*(T*)(lbl_1_bss_67F10 + (off)))
#define HALFMAX (__float_max * lbl_1_rodata_23B08)
#define NOTFURTHEST(f) (FLD(u8, f, 0x3E) |= 0x20)

extern "C" {
extern f32 __float_max;
extern const f32 lbl_1_rodata_23B08;
extern char lbl_1_bss_673E0[];
extern char lbl_1_bss_67F78[];
extern char lbl_1_bss_67F10[];
extern char lbl_1_rodata_24114[];
extern char lbl_1_rodata_241C0[];
extern char lbl_1_rodata_241C8[];
extern char lbl_1_rodata_2420C[];
extern char lbl_1_rodata_24220[];
extern char lbl_1_rodata_24240[];
extern char lbl_1_rodata_24254[];
extern char lbl_1_rodata_24274[];
extern char lbl_1_rodata_242B8[];
extern char lbl_1_rodata_24308[];
extern char lbl_1_rodata_2431C[];
extern char lbl_1_rodata_24320[];
extern char lbl_1_rodata_24344[];
extern char lbl_1_rodata_24348[];

s32 fn_80007EAC(void* env);  // setjmp
void* memset(void*, int, unsigned long);
unsigned long strlen(const char*);
u32 fn_1_237358();
void fn_1_2BB1B4(void* ctx, const char* fmt, ...);
void* fn_1_2BE124(f32* point, void* start, s32 a, s32 b, s32 c, f32* dist, s32* isout, s32* numpart);
void fn_1_2C2334(void);
void fn_1_2C4C48(const char* option, s32* i, f32* r);
void fn_1_2C9220(s32 allmem);
s32 fn_1_2D99D8(s32 allfacets);
void fn_1_2DA130(const char* reason, f32 centrum, f32 cos, s32 vneighbors);
void fn_1_2DA3D4(void* apex, f32 centrum, f32 cos);
void fn_1_2DA5C4(void);
s32 fn_1_2DA8F8(void* point);
void fn_1_2DAC6C(void);
void fn_1_2DB7E4(void);
void fn_1_2DBE54(void);
void fn_1_2DBF9C(void* facet);
void fn_1_2DC334(void);
void fn_1_2DD3D8(s32 a, s32 b);
void fn_1_2DD56C(void);
void fn_1_2DE098(void);
void* fn_1_2DE64C(f32* point);
void fn_1_2DF174(void);
s32 fn_1_2DFF60(void* facetlist, s32 goodhorizon);
void fn_1_2E0500(void* vertex);
void fn_1_2E08E0(void* facetlist);
void fn_1_2E1B80(void* facetlist, s32 fault);
void fn_1_2E2778(void);
void fn_1_2E4308(s32 allpoints, s32* numoutside);
void fn_1_2E48BC(f32* point, void* facet, f32* dist);
void fn_1_2E53E8(f32* point, void* facet, s32* goodvisible, s32* goodhorizon);
void fn_1_2E58B4(f32* furthest, void* facet);
void fn_1_2E5CDC(void);
s32 fn_1_2E7D68(void* set);
void fn_1_2E99B4(void* set, void* elem, ...);
void fn_1_2ED2C8(void* facetlist, void* facets, s32 printall);
void fn_1_2ED2D0(s32 code, void* a, void* b);

void fn_1_2E5EE8(void) {
    QH(s32, 0xA6C) = 1;
    for (;;) {
        s32 restart = fn_80007EAC(lbl_1_bss_673E0 + 0x844);
        if (restart) {
            ST(s32, 0x2C0) += 1;
            if (ST(f32, 0x2C4) < QH(f32, 0xA80)) ST(f32, 0x2C4) = QH(f32, 0xA80);
            QH(s32, 0xB00) = 0;
            QH(s32, 0x1A8) = 1;
        }
        if (QH(s32, 0x188) == 0 && QH(f32, 0xA80) < HALFMAX) {
            if (QH(s32, 0xA70) > 100) {
                fn_1_2BB1B4(QH(void*, 0xA04), lbl_1_rodata_24114, QH(s32, 0xA70), QH(f32, 0xA80));
                fn_1_2ED2D0(5, 0, 0);
            }
            if (QH(s32, 0xA70) != 0 && !restart) break;
        } else if (QH(s32, 0xA70) != 0 && QH(s32, 0xA70) >= QH(s32, 0x188)) {
            break;
        }
        QH(s32, 0x1A8) = 0;
        fn_1_2C9220(1);
        QH(s32, 0xA70) += 1;
        if (QH(s32, 0x618) == 0) {
            QH(s32, 0x618) = strlen(lbl_1_bss_673E0 + 0x414);
        } else {
            lbl_1_bss_673E0[0x414 + QH(s32, 0x618)] = 0;
            QH(s32, 0x614) = 80;
        }
        fn_1_2C4C48(lbl_1_rodata_241C0, (s32*)(lbl_1_bss_673E0 + 0xA70), 0);
        if (QH(s32, 0xA70) == QH(s32, 0x188)) {
            QH(s32, 0x58) = QH(s32, 0x1B8);
            if (QH(s32, 0x1BC) != -1 || QH(f32, 0x1C0) < HALFMAX || QH(s32, 0x1C4) != 0) {
                QH(s32, 0x1B4) = QH(s32, 0x58) != 0 ? QH(s32, 0x58) : 3;
                QH(s32, 0x58) = 0;
            }
            QM(s32, 0x38) = QH(s32, 0x58);
        }
        if (QH(f32, 0xA80) < HALFMAX) fn_1_2C2334();
        fn_1_2DF174();
        fn_1_2E5CDC();
        if (QH(f32, 0xA80) < HALFMAX && QH(u32, 0x7C) == 0) fn_1_2E1B80(QH(void*, 0xA18), 0);
    }
    QH(s32, 0xA6C) = 0;
}

s32 fn_1_2E6258(f32* furthest, void* facet, s32 checkdist) {
    f32 dist;
    s32 numpart;
    s32 numpoints;
    s32 goodvisible;
    s32 goodhorizon;
    s32 isoutside = 0;

    QH(s32, 0xA84) = 0;
    if (fn_1_2DA8F8(furthest) == -1) fn_1_2E99B4(lbl_1_bss_673E0 + 0xAE0, furthest);
    if (facet == 0) {
        fn_1_2BB1B4(QH(void*, 0xA04), lbl_1_rodata_241C8);
        fn_1_2ED2D0(5, 0, 0);
    }
    if (checkdist) {
        facet = fn_1_2BE124(furthest, facet, 0, 0, 0, &dist, &isoutside, &numpart);
        ST(s32, 0x288) += numpart;
        if (!isoutside) {
            ST(s32, 0x24C) += 1;
            NOTFURTHEST(facet);
            fn_1_2E48BC(furthest, facet, &dist);
            return 1;
        }
    }
    fn_1_2E58B4(furthest, facet);
    if (QH(s32, 0x1AC) < 0 && QH(s32, 0xA78) == -1 - QH(s32, 0x1AC)) {
        NOTFURTHEST(facet);
        return 0;
    }
    fn_1_2E53E8(furthest, facet, &goodvisible, &goodhorizon);
    if (QH(u32, 0x9C) && goodvisible + goodhorizon == 0 && !QH(u32, 0xA7C)) {
        ST(s32, 0x244) += 1;
        NOTFURTHEST(facet);
        fn_1_2DD3D8(0, 1);
        return 1;
    }
    ST(s32, 0x2A8) += 1;
    s32 firstnew = QH(s32, 0xA5C);
    void* vertex = fn_1_2DE64C(furthest);
    fn_1_2DB7E4();
    s32 numnew = QH(s32, 0xA5C) - firstnew;
    f32 newbalance = (f32)numnew - (f32)QH(s32, 0x1F8) * (f32)(QH(s32, 0xA4C) - QH(s32, 0xA2C)) /
                                       (f32)QH(s32, 0xA50);
    ST(f32, 0x21C) += newbalance;
    ST(f32, 0x220) += newbalance * newbalance;
    if (QH(u32, 0x9C) && !fn_1_2DFF60(QH(void*, 0xA24), goodhorizon) && !QH(u32, 0xA7C)) {
        for (void* f = QH(void*, 0xA24); f != 0 && FLD(void*, f, 0x1C) != 0; f = FLD(void*, f, 0x1C))
            fn_1_2DBF9C(f);
        fn_1_2E0500(vertex);
        fn_1_2DD3D8(1, 1);
        ST(s32, 0x248) += 1;
        NOTFURTHEST(facet);
        return 1;
    }
    if (QH(u32, 0x9C)) fn_1_2DC334();
    fn_1_2DAC6C();
    fn_1_2DA5C4();
    if (QH(s32, 0x1A8) != 0 && QH(s32, 0xA78) == QH(s32, 0x1A8) - 1) {
        NOTFURTHEST(facet);
        return 0;
    }
    QH(s32, 0xA98) = 0;
    if (QH(u32, 0xAC) || QH(u32, 0x74)) {
        fn_1_2DA3D4(vertex, QH(f32, 0x80), QH(f32, 0x28));
        if (ST(s32, 0x30C) > 50) {
            QH(s32, 0xA98) = 1;
        } else {
            for (void* f = QH(void*, 0xA24); f != 0 && FLD(void*, f, 0x1C) != 0;
                 f = FLD(void*, f, 0x1C)) {
                if (!(FLD(u8, f, 0x3D) & 0x04)) {
                    QH(s32, 0xA98) = 1;
                    break;
                }
            }
        }
    } else if (QH(u32, 0x18)) {
        QH(s32, 0xA98) = 1;
    }
    fn_1_2E4308(0, &numpoints);
    QH(s32, 0xA98) = 0;
    QH(s32, 0xA9C) = 0;
    ST(s32, 0x294) += 1;
    f32 pbalance = (f32)numpoints - (f32)QH(s32, 0x1F8) *
                                        (f32)(QH(s32, 0x200) - QH(s32, 0xA50)) /
                                        (f32)QH(s32, 0xA50);
    ST(f32, 0x298) += pbalance;
    ST(f32, 0x29C) += pbalance * pbalance;
    fn_1_2DBE54();
    if (ST(s32, 0x1B8) < QH(s32, 0xA50)) ST(s32, 0x1B8) = QH(s32, 0xA50);
    QH(s32, 0xA94) = 0;
    if (QH(s32, 0x58) >= 4) {
        if (QH(s32, 0xA4C) < 2000) fn_1_2DD56C();
        fn_1_2ED2C8(QH(void*, 0xA24), 0, 1);
        fn_1_2E08E0(QH(void*, 0xA18));
    } else if (QH(u32, 0x24)) {
        if (QH(s32, 0xA4C) < 50)
            fn_1_2E08E0(QH(void*, 0xA18));
        else
            fn_1_2E08E0(QH(void*, 0xA24));
    }
    if (QH(s32, 0x1AC) > 0 && QH(s32, 0xA78) == QH(s32, 0x1AC) - 1) return 0;
    fn_1_2DD3D8(1, 1);
    return 1;
}

void fn_1_2E6870(void) {
    s32 numoutside;

    QH(u32, 0xA68) = fn_1_237358();
    if (QH(s32, 0x188) != 0 || QH(f32, 0xA80) < HALFMAX) {
        fn_1_2E5EE8();
    } else {
        fn_1_2DF174();
        fn_1_2E5CDC();
    }
    if (QH(s32, 0x1AC) == 0 && QH(s32, 0x1A8) == 0) {
        if (QH(u32, 0xACC) && !QH(u32, 0x1B0) && QH(u32, 0x74)) fn_1_2D99D8(1);
        if (QH(u32, 0xACC) && !QH(u32, 0x1B0) && !QH(u32, 0xAD0)) {
            QH(u32, 0x1E4) = 0;
        } else {
            if (QH(u32, 0x74) || (QH(s32, 0x1F8) > 5 && QH(u32, 0xAC))) {
                fn_1_2DA130(lbl_1_rodata_2420C, QH(f32, 0x80), QH(f32, 0x28),
                            QH(u32, 0xA8) ? 0 : QH(u32, 0x1B0));
            } else if (!QH(u32, 0xA8) && QH(u32, 0x1B0)) {
                fn_1_2DA130(lbl_1_rodata_24220, QH(f32, 0x80), QH(f32, 0x28), 1);
            }
            if (QH(u32, 0xA8))
                fn_1_2DA130(lbl_1_rodata_24240, QH(f32, 0x84), QH(f32, 0x2C), QH(u32, 0x1B0));
            if (QH(u32, 0xA28) == QH(u32, 0xA18)) {
                QH(s32, 0xA98) = 1;
                fn_1_2E4308(0, &numoutside);
                QH(s32, 0xA98) = 0;
                fn_1_2DBE54();
                fn_1_2DD3D8(0, 1);
            }
        }
        if (QH(u32, 0x1E4)) {
            if (QH(s32, 0x180) != 0) {
                fn_1_2E58B4(0, 0);
                fn_1_2BB1B4(QH(void*, 0xA04), lbl_1_rodata_24254);
            }
            fn_1_2E2778();
        }
        if (QH(u32, 0x1F4) && !QH(u32, 0xA84)) fn_1_2DE098();
    }
    if (fn_1_2E7D68(QM(void*, 0x30)) != 0) {
        s32 depth = fn_1_2E7D68(QM(void*, 0x30));
        fn_1_2BB1B4(QH(void*, 0xA04), lbl_1_rodata_24274, depth);
        fn_1_2ED2D0(5, 0, 0);
    }
    u32 start = QH(u32, 0xA68);
    u32 now = fn_1_237358();
    QH(s32, 0xAB8) = 1;
    QH(u32, 0xA68) = now - start;
}

// qh_setzero: elements [index, size] become 0 and the set's size becomes size.
void fn_1_2E6B58(void* set, s32 index, s32 size) {
    if (index < 0 || index >= size || size > FLD(s32, set, 0)) {
        fn_1_2BB1B4(QM(void*, 0x34), lbl_1_rodata_242B8, index, size);
        void* ferr = QM(void*, 0x34);
        if (set == 0) {
            fn_1_2BB1B4(ferr, lbl_1_rodata_24308, lbl_1_rodata_2431C);
        } else {
            s32 maxsize = FLD(s32, set, 0);
            s32 c = FLD(s32, set, 4 + 4 * maxsize);
            s32 sz = c ? c - 1 : maxsize;
            fn_1_2BB1B4(ferr, lbl_1_rodata_24320, lbl_1_rodata_2431C, set, maxsize, sz);
            if (sz > FLD(s32, set, 0)) sz = FLD(s32, set, 0) + 1;
            for (s32 i = 0; i < sz; i++)
                fn_1_2BB1B4(ferr, lbl_1_rodata_24344, FLD(void*, set, 4 + 4 * i));
            fn_1_2BB1B4(ferr, lbl_1_rodata_24348);
        }
        fn_1_2ED2D0(5, 0, 0);
    }
    FLD(s32, set, 4 + 4 * FLD(s32, set, 0)) = size + 1;
    memset((char*)set + 4 + 4 * index, 0, (size - index + 1) * 4);
}
}
