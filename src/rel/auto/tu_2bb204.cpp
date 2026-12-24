// main_rel unit .text 0x2BB204-0x2BCE6C
//
// qhull geom.c / geom2.c, transferred from the public source: hyperplanes by
// Gaussian elimination and by determinant, qh_setfacetplane,
// qh_projectpoint, qh_normalize2, qh_normalize and qh_getdistance.
// Globals: lbl_1_bss_673E0 (qh), lbl_1_bss_67F78 (qhstat),
// lbl_1_bss_67F10 (qhmem); qh fields are read at their retail offsets.

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

#define NULL 0
#define QA(T, off) (*(T*)(lbl_1_bss_673E0 + (off)))
#define QB(T, off) (*(T*)(lbl_1_bss_67F78 + (off)))
#define QM(T, off) (*(T*)(lbl_1_bss_67F10 + (off)))

struct vertexT {
    u8 pad0[8];
    f32* point;      // 0x08
    u8 padC[8];
    u32 id : 24;     // 0x14
    u32 seen : 1;
};

// (maxsize, elements..., NULL)
struct setT {
    s32 maxsize;
    vertexT* e[1];
};

struct facetT {
    u8 pad0[8];
    f32 offset;      // 0x08
    f32* normal;     // 0x0C
    u8 pad10[0x10];
    setT* vertices;  // 0x20
    u8 pad24[0x14];
    u32 id;          // 0x38
    u32 nummerge : 9;  // 0x3C
    u32 tricoplanar : 1;
    u32 newfacet : 1;
    u32 visible : 1;
    u32 toporient : 1;
    u32 simplicial : 1;
    u32 seen : 1;
    u32 seen2 : 1;
    u32 flipped : 1;
    u32 upperdelaunay : 1;
};

extern "C" {
extern char lbl_1_bss_673E0[];
extern char lbl_1_bss_67F78[];
extern char lbl_1_bss_67F10[];
extern int __float_max[];  // float source
extern f32 __float_nan;

extern char lbl_1_rodata_1C4A4[];
extern char lbl_1_rodata_1C4CC[];
extern char lbl_1_rodata_1C4F0[];
extern char lbl_1_rodata_1C508[];
extern char lbl_1_rodata_1C524[];
extern char lbl_1_rodata_1C58C[];
extern char lbl_1_rodata_1C594[];
extern char lbl_1_rodata_1C5C0[];
extern char lbl_1_rodata_1C5C8[];

void fn_1_2BB1B4(void* ctx, const char* fmt, ...);
void fn_1_2BD388(f32** rows, s32 dim, s32 ncols, s32* sign, u32* nearzero);
void fn_1_2BD6AC(f32** rows, s32 last, s32 numcol, s32 sign, f32* out, u32* zerodiv);
void fn_1_2BE5E0(f32* point, void* facet, f32* dist);
f32 fn_1_2C0464(void);
void fn_1_2C157C(void* facet);
f32* fn_1_2C22DC(f32* vec, s32 dim);
f32 fn_1_2C3B08(s32* zerodiv, f32 numer, f32 denom, f32 mindenom1);
void* fn_1_2D4B38(s32 size);
s32 fn_1_2DA8F8(void* point);
void fn_1_2E35A0(void* ferr);
void fn_1_2ED2CC(const char* msg, void* a, void* b, s32 c, s32 d);
f64 fn_80082268(f64 x);

void fn_1_2BC47C(f32* normal, s32 dim, s32 toporient, f32* minnorm, s32* ismin);
}

// MSL sqrtf with its NaN classification.
static inline s32 qh_fpclassifyf(f32 x) {
    switch (*(s32*)&x & 0x7f800000) {
    case 0x7f800000:
        if (*(s32*)&x & 0x007fffff) return 1;
        else return 2;
    case 0:
        if (*(s32*)&x & 0x007fffff) return 5;
        else return 3;
    }
    return 4;
}

static inline f32 qh_sqrtf(f32 x) {
    if (x > 0.0f) {
        f64 g = __frsqrte(x);
        g = 0.5 * g * (3.0 - g * g * x);
        g = 0.5 * g * (3.0 - g * g * x);
        g = 0.5 * g * (3.0 - g * g * x);
        return (f32)(x * g);
    }
    if (x < 0.0) {
        return __float_nan;
    }
    if (qh_fpclassifyf(x) == 1) {
        return __float_nan;
    }
    return x;
}

static inline void* qh_memalloc_(s32 size) {
    s32 idx = QM(s32*, 0x20)[size];
    void** freelists = QM(void**, 0x18);
    void* object = freelists[idx];
    if (object != NULL) {
        QM(s32, 0x3C)++;
        freelists[idx] = *(void**)object;
        return object;
    }
    return fn_1_2D4B38(size);
}

// qh_sethyperplane_gauss
extern "C" void fn_1_2BB204(s32 dim, f32** rows, f32* point0, s32 toporient, f32* normal,
                            f32* offset, u32* nearzero) {
    s32 sign = toporient;
    u32 nearzero2 = 0;
    s32 k;

    fn_1_2BD388(rows, dim - 1, dim, &sign, nearzero);
    for (k = dim - 1; k--;) {
        if (rows[k][k] < 0.0f) {
            sign ^= 1;
        }
    }
    if (*nearzero) {
        QB(s32, 0x214)++;
        fn_1_2BD6AC(rows, dim - 1, dim, sign, normal, &nearzero2);
    } else {
        fn_1_2BD6AC(rows, dim - 1, dim, sign, normal, &nearzero2);
        if (nearzero2) {
            QB(s32, 0x214)++;
        }
    }
    if (nearzero2) {
        *nearzero = 1;
    }
    fn_1_2BC47C(normal, dim, 1, NULL, NULL);
    f32* pointcoord = point0;
    f32* normalcoef = normal;
    *offset = -(*pointcoord++ * *normalcoef++);
    for (k = dim - 1; k--;) {
        *offset -= *pointcoord++ * *normalcoef++;
    }
}

#define dX(p1, p2) (rows[p1][0] - rows[p2][0])
#define dY(p1, p2) (rows[p1][1] - rows[p2][1])
#define dZ(p1, p2) (rows[p1][2] - rows[p2][2])
#define dW(p1, p2) (rows[p1][3] - rows[p2][3])
#define det2_(a1, a2, b1, b2) ((a1) * (b2) - (a2) * (b1))
#define det3_(a1, a2, a3, b1, b2, b3, c1, c2, c3) \
    ((a1) * det2_(b2, b3, c2, c3) - (b1) * det2_(a2, a3, c2, c3) + (c1) * det2_(a2, a3, b2, b3))

// qh_sethyperplane_det
extern "C" void fn_1_2BB45C(s32 dim, f32** rows, f32* point0, s32 toporient, f32* normal,
                            f32* offset, u32* nearzero) {
    f32 maxround, dist;
    s32 i;
    f32* point;

    if (dim == 2) {
        normal[0] = dY(1, 0);
        normal[1] = dX(0, 1);
        fn_1_2BC47C(normal, dim, toporient, NULL, NULL);
        *offset = -(point0[0] * normal[0] + point0[1] * normal[1]);
        *nearzero = 0;
    } else if (dim == 3) {
        normal[0] = det2_(dY(2, 0), dZ(2, 0), dY(1, 0), dZ(1, 0));
        normal[1] = det2_(dX(1, 0), dZ(1, 0), dX(2, 0), dZ(2, 0));
        normal[2] = det2_(dX(2, 0), dY(2, 0), dX(1, 0), dY(1, 0));
        fn_1_2BC47C(normal, dim, toporient, NULL, NULL);
        *offset = -(point0[0] * normal[0] + point0[1] * normal[1] + point0[2] * normal[2]);
        maxround = QA(f32, 0x640);
        for (i = dim; i--;) {
            point = rows[i];
            if (point != point0) {
                dist = *offset + (point[0] * normal[0] + point[1] * normal[1] +
                                  point[2] * normal[2]);
                if (dist > maxround || dist < -maxround) {
                    *nearzero = 1;
                    break;
                }
            }
        }
    } else if (dim == 4) {
        normal[0] = -det3_(dY(2, 0), dZ(2, 0), dW(2, 0), dY(1, 0), dZ(1, 0), dW(1, 0),
                           dY(3, 0), dZ(3, 0), dW(3, 0));
        normal[1] = det3_(dX(2, 0), dZ(2, 0), dW(2, 0), dX(1, 0), dZ(1, 0), dW(1, 0),
                          dX(3, 0), dZ(3, 0), dW(3, 0));
        normal[2] = -det3_(dX(2, 0), dY(2, 0), dW(2, 0), dX(1, 0), dY(1, 0), dW(1, 0),
                           dX(3, 0), dY(3, 0), dW(3, 0));
        normal[3] = det3_(dX(2, 0), dY(2, 0), dZ(2, 0), dX(1, 0), dY(1, 0), dZ(1, 0),
                          dX(3, 0), dY(3, 0), dZ(3, 0));
        fn_1_2BC47C(normal, dim, toporient, NULL, NULL);
        *offset = -(point0[0] * normal[0] + point0[1] * normal[1] + point0[2] * normal[2] +
                    point0[3] * normal[3]);
        maxround = QA(f32, 0x640);
        for (i = dim; i--;) {
            point = rows[i];
            if (point != point0) {
                dist = *offset + (point[0] * normal[0] + point[1] * normal[1] +
                                  point[2] * normal[2] + point[3] * normal[3]);
                if (dist > maxround || dist < -maxround) {
                    *nearzero = 1;
                    break;
                }
            }
        }
    }
    if (*nearzero) {
        QB(s32, 0x20C)++;
        QB(s32, 0x214)++;
    }
}

// qh_setfacetplane
extern "C" void fn_1_2BB9E8(facetT* facet) {
    f32* point;
    vertexT* vertex;
    vertexT** vertexp;
    s32 k, i;
    s32 oldtrace = 0;
    f32 dist;
    f32* coord;
    f32* gmcoord;
    f32* point0 = facet->vertices->e[0]->point;
    u32 nearzero = 0;

    QB(s32, 0x2FC)++;
    if (!facet->normal) {
        facet->normal = (f32*)qh_memalloc_(QA(s32, 0xA0C));
    }
    if (facet == QA(facetT*, 0xA34)) {
        oldtrace = QA(s32, 0x58);
        QA(s32, 0x58) = 5;
        fn_1_2BB1B4(QA(void*, 0xA04), lbl_1_rodata_1C4A4, facet->id);
        fn_1_2BB1B4(QA(void*, 0xA04), lbl_1_rodata_1C4CC, QA(s32, 0xA78));
        if (QB(s32, 0x30C) != 0) {
            fn_1_2BB1B4(QA(void*, 0xA04), lbl_1_rodata_1C4F0, QB(s32, 0x30C));
        }
        fn_1_2BB1B4(QA(void*, 0xA04), lbl_1_rodata_1C508);
        fn_1_2E35A0(QA(void*, 0xA04));
    }
    if (QA(s32, 0x1F8) <= 4) {
        i = 0;
        if (QA(u32, 0x16C)) {
            gmcoord = QA(f32*, 0xAE8);
            if (facet->vertices) {
                for (vertexp = facet->vertices->e; (vertex = *vertexp++) != NULL;) {
                    QA(f32**, 0xAEC)[i++] = gmcoord;
                    coord = vertex->point;
                    for (k = QA(s32, 0x1F8); k--;) {
                        *gmcoord++ = *coord++ * fn_1_2C0464();
                    }
                }
            }
        } else if (facet->vertices) {
            for (vertexp = facet->vertices->e; (vertex = *vertexp++) != NULL;) {
                QA(f32**, 0xAEC)[i++] = vertex->point;
            }
        }
        fn_1_2BB45C(QA(s32, 0x1F8), QA(f32**, 0xAEC), point0, facet->toporient, facet->normal,
                    &facet->offset, &nearzero);
    }
    if (QA(s32, 0x1F8) > 4 || nearzero) {
        i = 0;
        gmcoord = QA(f32*, 0xAE8);
        if (facet->vertices) {
            for (vertexp = facet->vertices->e; (vertex = *vertexp++) != NULL;) {
                if (vertex->point != point0) {
                    QA(f32**, 0xAEC)[i++] = gmcoord;
                    coord = vertex->point;
                    point = point0;
                    for (k = QA(s32, 0x1F8); k--;) {
                        *gmcoord++ = *coord++ - *point++;
                    }
                }
            }
        }
        QA(f32**, 0xAEC)[i] = gmcoord;  // for areasimplex
        if (QA(u32, 0x16C)) {
            gmcoord = QA(f32*, 0xAE8);
            for (i = QA(s32, 0x1F8) - 1; i--;) {
                for (k = QA(s32, 0x1F8); k--;) {
                    *gmcoord++ *= fn_1_2C0464();
                }
            }
        }
        fn_1_2BB204(QA(s32, 0x1F8), QA(f32**, 0xAEC), point0, facet->toporient, facet->normal,
                    &facet->offset, &nearzero);
        if (nearzero) {
            fn_1_2C157C(facet);  // qh_orientoutside
        }
    }
    facet->upperdelaunay = 0;
    if (QA(u32, 0x30)) {
        if (QA(u32, 0x1D0)) {
            if (facet->normal[QA(s32, 0x1F8) - 1] >= QA(f32, 0x634) * 2.0f) {
                facet->upperdelaunay = 1;
            }
        } else {
            if (facet->normal[QA(s32, 0x1F8) - 1] > -QA(f32, 0x634) * 2.0f) {
                facet->upperdelaunay = 1;
            }
        }
    }
    if (QA(u32, 0x154) || QA(s32, 0x58) || QA(s32, 0x1B4) ||
        QA(f32, 0xA80) < *(f32*)__float_max) {
        QA(s32, 0xB1C) = QA(s32, 0x16C);  // old_randomdist
        QA(s32, 0x16C) = 0;
        if (facet->vertices) {
            for (vertexp = facet->vertices->e; (vertex = *vertexp++) != NULL;) {
                if (vertex->point != point0) {
                    u32 istrace = 0;
                    QB(s32, 0xD4)++;
                    fn_1_2BE5E0(vertex->point, facet, &dist);
                    if (dist < 0.0f) {
                        dist = -dist;
                    }
                    QB(s32, 0x22C)++;
                    QB(f32, 0x230) += dist;
                    if (dist > QB(f32, 0x234)) {
                        QB(f32, 0x234) = dist;
                        if (dist > QA(f32, 0xA88)) {
                            QA(f32, 0xA88) = dist;  // max_outside
                            if (dist > QA(f32, 0x1C0)) {
                                istrace = 1;
                            }
                        }
                    } else if (-dist > QA(f32, 0x1C0)) {
                        istrace = 1;
                    }
                    if (istrace) {
                        fn_1_2BB1B4(QA(void*, 0xA04), lbl_1_rodata_1C524,
                                    fn_1_2DA8F8(vertex->point), vertex->id, dist, facet->id,
                                    QA(s32, 0xA78));
                        fn_1_2ED2CC(lbl_1_rodata_1C58C, facet, NULL, 0, 0);
                    }
                }
            }
        }
        QA(s32, 0x16C) = QA(s32, 0xB1C);
    }
    if (QA(s32, 0x58) >= 3) {
        fn_1_2BB1B4(QA(void*, 0xA04), lbl_1_rodata_1C594, facet->id, facet->offset);
        for (k = 0; k < QA(s32, 0x1F8); k++) {
            fn_1_2BB1B4(QA(void*, 0xA04), lbl_1_rodata_1C5C0, facet->normal[k]);
        }
        fn_1_2BB1B4(QA(void*, 0xA04), lbl_1_rodata_1C5C8);
    }
    if (facet == QA(facetT*, 0xA34)) {
        QA(s32, 0x58) = oldtrace;
    }
}

// qh_projectpoint
extern "C" f32* fn_1_2BC2F8(f32* point, facetT* facet, f32 dist) {
    f32* newpoint = (f32*)qh_memalloc_(QA(s32, 0xA0C));
    f32* np = newpoint;
    f32* normal = facet->normal;
    for (s32 k = QA(s32, 0x1F8); k--;) {
        *np++ = *point++ - dist * *normal++;
    }
    return newpoint;
}

// qh_normalize2
extern "C" void fn_1_2BC47C(f32* normal, s32 dim, s32 toporient, f32* minnorm, s32* ismin) {
    s32 k;
    f32 *colp, *maxp, norm = 0.0f, temp;
    s32 zerodiv;

    if (dim == 2) {
        norm = qh_sqrtf(normal[0] * normal[0] + normal[1] * normal[1]);
    } else if (dim == 3) {
        norm = qh_sqrtf(normal[0] * normal[0] + normal[1] * normal[1] + normal[2] * normal[2]);
    } else if (dim == 4) {
        norm = qh_sqrtf(normal[0] * normal[0] + normal[1] * normal[1] + normal[2] * normal[2] +
                        normal[3] * normal[3]);
    } else if (dim > 4) {
        norm = normal[0] * normal[0] + normal[1] * normal[1] + normal[2] * normal[2] +
               normal[3] * normal[3];
        for (k = dim - 4, colp = normal + 4; k--; colp++) {
            norm += *colp * *colp;
        }
        norm = qh_sqrtf(norm);
    }
    if (minnorm) {
        if (norm < *minnorm) {
            *ismin = 1;
        } else {
            *ismin = 0;
        }
    }
    if (QB(f32, 0x204) > norm) {  // Wmindenom
        QB(f32, 0x204) = norm;
    }
    if (norm > QA(f32, 0x658)) {  // MINdenom
        if (!toporient) {
            norm = -norm;
        }
        normal[0] /= norm;
        normal[1] /= norm;
        if (dim == 2) {
        } else if (dim == 3) {
            normal[2] /= norm;
        } else if (dim == 4) {
            normal[2] /= norm;
            normal[3] /= norm;
        } else if (dim > 4) {
            normal[2] /= norm;
            normal[3] /= norm;
            for (k = dim - 4, colp = normal + 4; k--;) {
                *colp++ /= norm;
            }
        }
    } else if (norm == 0.0) {
        temp = fn_80082268(1.0 / dim);
        for (k = dim, colp = normal; k--;) {
            *colp++ = temp;
        }
    } else {
        if (!toporient) {
            norm = -norm;
        }
        for (k = dim, colp = normal; k--; colp++) {
            temp = fn_1_2C3B08(&zerodiv, *colp, norm, QA(f32, 0x654));
            if (!zerodiv) {
                *colp = temp;
            } else {
                maxp = fn_1_2C22DC(normal, dim);
                temp = ((*maxp * norm >= 0.0) ? 1.0 : -1.0);
                for (k = dim, colp = normal; k--; colp++) {
                    *colp = 0.0f;
                }
                *maxp = temp;
                QB(s32, 0x214)++;
                return;
            }
        }
    }
}

// qh_normalize
extern "C" void fn_1_2BCCF4(f32* normal, s32 dim, s32 toporient) {
    fn_1_2BC47C(normal, dim, toporient, NULL, NULL);
}

// qh_getdistance
extern "C" f32 fn_1_2BCD1C(facetT* facet, facetT* neighbor, f32* mindist, f32* maxdist) {
    vertexT* vertex;
    vertexT** vertexp;
    f32 dist, maxd, mind;

    if (facet->vertices) {
        for (vertexp = facet->vertices->e; (vertex = *vertexp++) != NULL;) {
            vertex->seen = 0;
        }
    }
    if (neighbor->vertices) {
        for (vertexp = neighbor->vertices->e; (vertex = *vertexp++) != NULL;) {
            vertex->seen = 1;
        }
    }
    mind = 0.0f;
    maxd = 0.0f;
    if (facet->vertices) {
        for (vertexp = facet->vertices->e; (vertex = *vertexp++) != NULL;) {
            if (!vertex->seen) {
                QB(s32, 0x40)++;
                fn_1_2BE5E0(vertex->point, neighbor, &dist);
                if (dist < mind) {
                    mind = dist;
                } else if (dist > maxd) {
                    maxd = dist;
                }
            }
        }
    }
    *mindist = mind;
    *maxdist = maxd;
    mind = -mind;
    if (maxd > mind) {
        return maxd;
    }
    return mind;
}
