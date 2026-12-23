// main_rel unit .text 0x2BD100-0x2BE124
//
// qhull numeric helpers and the facet search: qh_getcenter, a dot product with
// the RANDOMdist jitter, qh_gausselem (Gaussian elimination with pivoting),
// qh_backnormal (back substitution), qh_findbestnew and the neighbour search
// it calls. Equivalent C: the qhull structures are not transferred, so fields
// are read at their retail offsets. Globals: lbl_1_bss_673E0 (qh, "A"),
// lbl_1_bss_67F78 (qh statistics, "B").
//
// qh fields (A): 0x18 flag, 0x58 IStracing, 0x7C flag, 0x9C flag, 0xA04 ferr,
// 0xA0C normal_size, 0xA24 facet_list, 0xA78 furthest point id, 0xAC4 visit id,
// 0xB2C set pointer, 0x66C NEARzero[], 0x640/0x65C/0x660 divide limits,
// 0x70/0x8C/0xA88 thresholds, 0x16C RANDOMdist, 0x170 RANDOMfactor,
// 0x1B4/0x1BC trace point, 0x1F8 hull_dim.
// Statistics (B): 0x38 counter, 0x154-0x168 counters, 0x178, 0x204 max pivot,
// 0x280, 0x30C.
// Facet: 0x1C next, 0x28 neighbour set, 0x34 visit id, 0x38 id, 0x3E flags
// (0x80 visible, 0x40 flag, 0x10 flag), 0x4 max outside, 0xC.
// Vertex: 0x8 point coordinates.
// Set: s32 maxsize, then elements; the element at index maxsize holds the count.

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

#define NULL 0
#define FLD(T, p, off) (*(T*)((char*)(p) + (off)))
#define QA(T, off) (*(T*)(lbl_1_bss_673E0 + (off)))
#define QB(T, off) (*(T*)(lbl_1_bss_67F78 + (off)))

static inline void** elems(void* set) { return (void**)((char*)set + 4); }

extern "C" {
extern char lbl_1_bss_673E0[];
extern char lbl_1_bss_67F78[];

extern char lbl_1_rodata_1C600[];
extern char lbl_1_rodata_1C650[];
extern char lbl_1_rodata_1C688[];
extern char lbl_1_rodata_1C690[];
extern char lbl_1_rodata_1C6B4[];
extern char lbl_1_rodata_1C6CC[];
extern char lbl_1_rodata_1C6F4[];
extern char lbl_1_rodata_1C768[];
extern char lbl_1_rodata_1C7AC[];
extern char lbl_1_rodata_1C7EC[];
extern char lbl_1_rodata_1C810[];

void fn_1_2BB1B4(void* ctx, const char* fmt, ...);
void fn_1_2ED2D0(s32 code, void* a, void* b);
void fn_1_2E4294(const char* msg);
void* fn_1_2D4B38(s32 size);
void fn_1_2C10D4(void* ferr, const char* fmt, void* rows, s32 dim, s32 ncols);
s32 fn_1_2C0550(void);
f32 fn_1_2C3B08(s32* zerodiv, f32 numer, f32 denom, f32 mindenom1);
void fn_1_2BE5E0(f32* point, void* facet, f32* dist);
s32 fn_1_2DA8F8(f32* point);
s32 fn_1_2E7D68(void* set);
void* fn_1_2E9004(void* list);
void fn_1_2E99B4(void* set, void* elem, ...);
void* fn_1_2BDD94(s32 bestoutside, f32* point, void* facet, s32 arg4, f32* bestdist, s32* numpart);
}

// Weight 1 or 2 from the statistics word (the sign test of the retail sequence).
static s32 weight_from_word(s32 v) {
    s32 x = v ^ 50;
    s32 d = (x >> 1) - (x & v);
    return 1 + (d < 0);
}

// Sets are (maxsize, elements...) with the count stored at element maxsize.
static void set_first(void* set, void* elem) {
    elems(set)[0] = elem;
    ((s32*)elems(set))[*(s32*)set] = 2;
    elems(set)[1] = NULL;
}

// Centre of a vertex set: component-wise mean over the vertices.
extern "C" void* fn_1_2BD100(void* vertices) {
    s32 count = fn_1_2E7D68(vertices);
    if (count < 2) {
        fn_1_2BB1B4(QA(void*, 0xA04), lbl_1_rodata_1C600, count);
        fn_1_2ED2D0(5, NULL, NULL);
    }
    f32* centrum = (f32*)fn_1_2D4B38(QA(s32, 0xA0C));
    s32 dim = QA(s32, 0x1F8);
    for (s32 i = 0; i < dim; i++) {
        f32 sum = 0.0f;
        for (void** p = elems(vertices); *p != NULL; p++) {
            sum += FLD(f32*, *p, 8)[i];
        }
        centrum[i] = sum / (f32)count;
    }
    return centrum;
}

// Dot product of point and normal over hull_dim, with the RANDOMdist jitter.
extern "C" f32 fn_1_2BD21C(f32* point, f32* normal) {
    f32 dist = 0.0f;
    s32 dim = QA(s32, 0x1F8);
    for (s32 i = 0; i < dim; i++) {
        dist += point[i] * normal[i];
    }
    if (QA(s32, 0x16C) != 0) {
        s32 r = fn_1_2C0550();
        f32 rf = (f32)r;
        double t = (2.0 * (double)rf) / 2147483646.0 - 1.0;
        dist = (f32)(t * (double)QA(f32, 0x170) + (double)dist);
    }
    return dist;
}

// Gaussian elimination with partial pivoting over the row pointers.
extern "C" void fn_1_2BD388(f32** rows, s32 dim, s32 ncols, s32* sign, s32* nearzero) {
    f32 lastmax = 0.0f;
    *nearzero = 0;
    for (s32 k = 0; k < dim; k++) {
        f32 maxpivot = rows[k][k];
        if (maxpivot < 0.0f) {
            maxpivot = -maxpivot;
        }
        s32 pivrow = k;
        for (s32 i = k + 1; i < dim; i++) {
            f32 v = rows[i][k];
            if (v < 0.0f) {
                v = -v;
            }
            if (v > maxpivot) {
                maxpivot = v;
                pivrow = i;
            }
        }
        if (pivrow != k) {
            f32* t = rows[k];
            rows[k] = rows[pivrow];
            rows[pivrow] = t;
            *sign ^= 1;
        }
        lastmax = maxpivot;
        f32 nearv = QA(f32*, 0x66C)[k];
        if (maxpivot > nearv) {
            *nearzero = 1;
            if (maxpivot == 0.0f) {
                if (QA(s32, 0x58) >= 4) {
                    fn_1_2BB1B4(QA(void*, 0xA04), lbl_1_rodata_1C650, k, maxpivot, QA(f32, 0x640));
                    fn_1_2C10D4(QA(void*, 0xA04), lbl_1_rodata_1C688, rows, dim, ncols);
                }
                QB(s32, 0x178) += 1;
                fn_1_2E4294(lbl_1_rodata_1C690);
                continue;
            }
        }
        f32* pr = rows[k];
        f32 piv = pr[k];
        for (s32 i = k + 1; i < dim; i++) {
            f32* ri = rows[i];
            f32 factor = ri[k] / piv;
            for (s32 c = k + 1; c < ncols; c++) {
                ri[c] -= factor * pr[c];
            }
        }
    }
    if (QB(f32, 0x204) > lastmax) {
        QB(f32, 0x204) = lastmax;
    }
    if (QA(s32, 0x58) >= 5) {
        fn_1_2C10D4(QA(void*, 0xA04), lbl_1_rodata_1C6B4, rows, dim, ncols);
    }
}

// Back substitution for the normal of the last row; a near-zero diagonal
// gets the 0 divide result and sets zerodiv.
extern "C" void fn_1_2BD6AC(f32** rows, s32 last, s32 numcol, s32 sign, f32* out, s32* zerodiv) {
    s32 nz = -1;
    out[numcol - 1] = sign ? -1.0f : 1.0f;
    for (s32 k = last; k >= 0; k--) {
        out[k] = 0.0f;
        for (s32 j = k + 1; j < numcol; j++) {
            out[k] -= rows[k][j] * out[j];
        }
        f32 piv = rows[k][k];
        f32 ap = (piv < 0.0f) ? -piv : piv;
        if (ap > QA(f32, 0x660)) {
            out[k] = out[k] / piv;
            continue;
        }
        s32 flag = 0;
        out[k] = fn_1_2C3B08(&flag, out[k], piv, QA(f32, 0x65C));
        if (flag != 0) {
            nz = k;
            out[k] = sign ? -1.0f : 1.0f;
            for (s32 j = k + 1; j < numcol; j++) {
                out[j] = 0.0f;
            }
        }
    }
    if (nz != -1) {
        QB(s32, 0x38) += 1;
        *zerodiv = 1;
        fn_1_2E4294(lbl_1_rodata_1C6CC);
    }
}

// Nearest facet to point, searching the new facets then the facet list.
extern "C" void* fn_1_2BD98C(f32* point, void* startfacet, f32* dist, s32 bestoutside, s32* isoutside, s32* numpart) {
    f32 bestdist = -3.40282347e38f * 0.5f;
    f32 thr = 0.0f;
    void* bestf = NULL;
    s32 savedTrace = QA(s32, 0x58);
    s32 r27 = 0;
    bool early = false;

    if (startfacet == NULL) {
        if (QA(s32, 0x7C) != 0) {
            fn_1_2BB1B4(QA(void*, 0xA04), lbl_1_rodata_1C6F4);
        } else {
            fn_1_2BB1B4(QA(void*, 0xA04), lbl_1_rodata_1C768, QA(s32, 0xA78));
        }
        fn_1_2ED2D0(5, NULL, NULL);
    }
    QB(s32, 0x164) += 1;
    QA(s32, 0xAC4) += 1;
    s32 visit = QA(s32, 0xAC4);

    if (QA(s32, 0x18) == 0 && bestoutside == 0) {
        s32 nz = (QA(s32, 0x7C) != 0);
        f32 cand = QA(f32, 0xC) * (f32)(nz + 1);
        f32 f2 = (cand >= QA(f32, 0xA88)) ? cand : QA(f32, 0xA88);
        thr = (f32)weight_from_word(QB(s32, 0x30C)) * f2;
        r27 = 1;
    }
    if (isoutside != NULL) {
        *isoutside = 1;
    }
    *numpart = 0;

    bool trace = QA(s32, 0x58) >= 3;
    if (!trace && QA(s32, 0x1B4) != 0 && QA(s32, 0x1BC) >= 0) {
        if (QA(s32, 0x1BC) == fn_1_2DA8F8(point)) {
            trace = true;
        }
    }
    if (trace) {
        if (QA(s32, 0x1B4) > QA(s32, 0x58)) {
            QA(s32, 0x58) = QA(s32, 0x1B4);
        }
        s32 pid = fn_1_2DA8F8(point);
        fn_1_2BB1B4(QA(void*, 0xA04), lbl_1_rodata_1C7AC, pid, FLD(s32, startfacet, 0x38), r27, thr);
        fn_1_2BB1B4(QA(void*, 0xA04), lbl_1_rodata_1C7EC, QA(s32, 0xA78), visit);
        fn_1_2BB1B4(QA(void*, 0xA04), lbl_1_rodata_1C810, QB(s32, 0x30C));
    }

    void* list = startfacet;
    for (s32 j = 0; j < 2 && !early; j++) {
        for (void* f = list; f != NULL && FLD(void*, f, 0x1C) != NULL; f = FLD(void*, f, 0x1C)) {
            if (f == startfacet && j != 0) {
                break;
            }
            FLD(s32, f, 0x34) = visit;
            if (FLD(u8, f, 0x3E) & 0x80) {
                continue;
            }
            fn_1_2BE5E0(point, f, dist);
            *numpart += 1;
            f32 d = *dist;
            if (d > bestdist) {
                bool take = true;
                if (FLD(u8, f, 0x3E) & 0x40) {
                    if (d >= QA(f32, 0xC)) {
                        take = false;
                    }
                }
                if (take) {
                    bestf = f;
                    if (r27 != 0 && d >= thr) {
                        early = true;
                        break;
                    }
                    bestdist = d;
                }
            }
        }
        list = QA(void*, 0xA24);
    }

    if (!early) {
        void* start = (bestf != NULL) ? bestf : startfacet;
        bestf = fn_1_2BDD94(0, point, start, 0, &bestdist, numpart);
        *dist = bestdist;
        if (isoutside != NULL && *dist < QA(f32, 0xC)) {
            *isoutside = 0;
        }
    }

    QB(s32, 0x16C) += *numpart;
    if (QB(s32, 0x168) < *numpart) {
        QB(s32, 0x168) = *numpart;
    }
    QA(s32, 0x58) = savedTrace;
    return bestf;
}

// Neighbour walk from facet: collects the facets whose distance beats the
// best so far, with the slack-based counting of the retail code.
extern "C" void* fn_1_2BDD94(s32 bestoutside, f32* point, void* facet, s32 arg4, f32* bestdist, s32* numpart) {
    QA(s32, 0xAC4) += 1;
    s32 visit = QA(s32, 0xAC4);
    void* best = facet;
    s32 n0 = *numpart;
    s32 cnt = 0;
    void* lastnew = NULL;
    bool hit = false;

    if (bestoutside == 0) {
        QB(s32, 0x154) += 1;
    } else if (QA(s32, 0x9C) == 0 || (FLD(u8, facet, 0x3E) & 0x10)) {
        if (*bestdist > FLD(f32, facet, 0x4)) {
            FLD(f32, facet, 0x4) = *bestdist;
        }
    }

    f32 f4 = (QA(f32, 0x8C) >= QA(f32, 0x70)) ? QA(f32, 0x8C) : QA(f32, 0x70);
    f32 slack = (f32)weight_from_word(QB(s32, 0x30C)) * (f32)(2.0f * QA(f32, 0x640) + QA(f32, 0xA88) + f4);
    f32 thr = *bestdist - slack;
    if (bestoutside != 0) {
        f32 neg = -slack;
        if (thr > neg) {
            thr = neg;
        }
    }

    void* cur = facet;
    for (;;) {
        void** set = (void**)FLD(void*, cur, 0x28);
        if (set != NULL) {
            for (void** p = elems(set); *p != NULL; p++) {
                void* n = *p;
                if (FLD(s32, n, 0x34) == visit) {
                    continue;
                }
                FLD(s32, n, 0x34) = visit;
                bool cleanup = true;
                if (!(FLD(u8, n, 0x3E) & 0x80)) {
                    f32 d;
                    fn_1_2BE5E0(point, n, &d);
                    *numpart += 1;
                    if (d > *bestdist) {
                        bool isbest = !(FLD(u8, n, 0x3E) & 0x40) || bestoutside != 0 ||
                                      (arg4 == 0 && d < QA(f32, 0xC));
                        if (isbest) {
                            *bestdist = d;
                            best = n;
                            hit = true;
                            if (bestoutside == 0) {
                                thr = d - slack;
                                if (d > d + slack) {
                                    QB(s32, 0x160) += 1;
                                    cnt = 0;
                                }
                            }
                        }
                        if (bestoutside != 0 && d > FLD(f32, n, 0x4)) {
                            FLD(f32, n, 0x4) = d;
                        }
                    } else {
                        if (d < thr) {
                            cleanup = false;
                        } else if (bestoutside != 0 && d > FLD(f32, n, 0x4)) {
                            FLD(f32, n, 0x4) = d;
                        }
                    }
                }
                if (!cleanup) {
                    continue;
                }
                if (lastnew != NULL) {
                    if (cnt == 0) {
                        set_first(QA(void*, 0xB2C), lastnew);
                    } else {
                        fn_1_2E99B4(&QA(void*, 0xB2C), lastnew);
                    }
                    cnt += 1;
                }
                lastnew = n;
            }
        }
        if (lastnew != NULL) {
            cur = lastnew;
            lastnew = NULL;
            continue;
        }
        if (cnt == 0) {
            break;
        }
        cnt -= 1;
        if (cnt != 0) {
            cur = fn_1_2E9004(QA(void*, 0xB2C));
        } else {
            void* s = QA(void*, 0xB2C);
            s32 maxs = *(s32*)s;
            void* last = elems(s)[0];
            ((s32*)elems(s))[maxs] = 1;
            elems(s)[0] = NULL;
            cur = last;
        }
    }

    if (bestoutside == 0) {
        s32 diff = *numpart - n0;
        QB(s32, 0x15C) += diff;
        if (QB(s32, 0x158) < diff) {
            QB(s32, 0x158) = diff;
        }
        if (hit) {
            QB(s32, 0x280) += 1;
        }
    }
    return best;
}
