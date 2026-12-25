// main_rel unit .text 0x2D30DC-0x2D4D84
//
// qhull (public source, qhull.org): io.c (qh_detvridge3, qh_detvnorm,
// qh_countfacets, comparators, qh_produce_output) and mem.c. qhT fields that
// include/rel/qhull.h does not name are read by offset.

#include "rel/qhull.h"

extern "C" {
extern const float lbl_1_rodata_1F468;   // 0.0f
extern const double lbl_1_rodata_1F470;  // 1.0
extern const double lbl_1_rodata_1F4F8;  // 0.0
extern const char lbl_1_rodata_1FB1C[];
extern const float lbl_1_rodata_1FB20;   // 0.5f
extern const char lbl_1_rodata_20748[];
extern const char lbl_1_rodata_20790[];
extern const char lbl_1_rodata_207D0[];
extern const char lbl_1_rodata_207F8[];
extern const char lbl_1_rodata_20878[];
extern const char lbl_1_rodata_208C8[];
extern const char lbl_1_rodata_20A1C[];
extern const char lbl_1_rodata_20A54[];
extern const char lbl_1_rodata_20A70[];
extern const char lbl_1_rodata_20A78[];
extern const char lbl_1_rodata_20A88[];
extern const char lbl_1_rodata_20ABC[];
extern const char lbl_1_rodata_20B04[];
extern const char lbl_1_rodata_20B64[];
extern const char lbl_1_rodata_20B94[];
extern const char lbl_1_rodata_20BC4[];
extern const char lbl_1_rodata_20C00[];
extern const char lbl_1_rodata_20C24[];
extern const char lbl_1_rodata_20C54[];
extern const char lbl_1_rodata_20C9C[];
extern int __float_max[];

void* memset(void*, int, unsigned long);
void* fn_1_236CD0(unsigned long size, int align);                     // malloc
void fn_1_236D24(void* p);                                            // free
void fn_1_2BB1B4(void* fp, const char* fmt, ...);                     // fprintf
void fn_1_2BB204(int dim, coordT** rows, pointT* point0, boolT toporient,
                 coordT* normal, realT* offset, boolT* nearzero);     // qh_sethyperplane_gauss
void fn_1_2BCCF4(coordT* normal, int dim, boolT toporient);           // qh_normalize
void fn_1_2C10D4(void* fp, const char* string, realT** rows, int numrow, int numcol);  // qh_printmatrix
void fn_1_2C1620(int dim, setT* points, pointT* first_point, int numpoints, setT** simplex);  // qh_maxsimplex
boolT fn_1_2C29D4(coordT* normal, realT* angle);                      // qh_inthresholds
void fn_1_2C2F00(facetT* facetlist);                                  // qh_getarea
coordT* fn_1_2C3334(setT* vertices);                                  // qh_facetcenter
float fn_1_2C3BBC(int n, const coordT* a, const coordT* b, const realT* init);  // qh_distnorm
void fn_1_2CB48C(void* fp, int format, facetT* facetlist, setT* facets, boolT printall);  // qh_printfacets
void fn_1_2D27D0(facetT* facetlist);                                  // qh_markkeep
int fn_1_2DA8F8(pointT* point);                                       // qh_pointid
void fn_1_2DC700(void);                                               // qh_vertexneighbors
void fn_1_2DCC18(void);                                               // qh_triangulate
void fn_1_2DFC84(facetT* facetlist);                                  // qh_findgood_all
void fn_1_2E0828(int type);                                           // qh_clearcenters
void fn_1_2E08E0(facetT* facetlist);                                  // qh_checkpolygon
void fn_1_2E35A0(void* fp);                                           // qh_printsummary
int fn_1_2E6CD8(setT** setp, void* elem);                             // qh_setunique
void fn_1_2E7638(setT** set);                                         // qh_settempfree
setT* fn_1_2E7AEC(int setsize);                                       // qh_settemp
int fn_1_2E7D68(setT* set);                                           // qh_setsize
int fn_1_2E894C(setT* set, void* elem);                               // qh_setin
void* fn_1_2E8E74(setT* set, int nth);                                // qh_setdelnth
void fn_1_2E99B4(setT** setp, void* elem);                            // qh_setappend
void fn_1_2E9C94(void* fp, int index, int* nextindex);                // qh_printstats
void fn_1_2EA0D0(void* fp, const char* string);                       // qh_printstatistics
void fn_1_2EA99C(void);                                               // qh_collectstatistics
void fn_1_2EAEEC(void);                                               // qh_allstatistics
void fn_1_2ED2D0(int exitcode, facetT* facet, ridgeT* ridge);         // qh_errexit
void fn_8007B464(void* base, int count, int size,
                 int (*compare)(const void*, const void*));           // qsort

void fn_1_2D43FC(void* fp);
void* fn_1_2D4B38(int size);
int fn_1_2D4D84(const void* a, const void* b);
}

#define QH_(type, offset) (*(type*)((char*)&lbl_1_bss_673E0 + (offset)))
#define qh_GOODvertexp QH_(pointT*, 0x50)
#define qh_KEEParea QH_(int, 0x5C)
#define qh_KEEPmerge QH_(int, 0x68)
#define qh_KEEPminArea QH_(realT, 0x6C)
#define qh_PRINTgood QH_(boolT, 0xC0)
#define qh_PRINTneighbors QH_(boolT, 0xC8)
struct qhPrintT {
    char pad000[0xDC];
    int PRINTout[28];
};
#define qh_PRINTout (((qhPrintT*)&lbl_1_bss_673E0)->PRINTout)
#define qh_TRIangulate QH_(boolT, 0x1C8)
#define qh_GETarea QH_(boolT, 0x1F0)
#define qh_fout QH_(void*, 0xA00)

#define zmax_stat(id, val) { if (qhstat stats[id].r < (val)) qhstat stats[id].r = (val); }
#define qh_REALmax (*(realT*)__float_max)

// qh_detvridge3
extern "C" setT* fn_1_2D30DC(vertexT* atvertex, vertexT* vertex) {
    setT* centers = fn_1_2E7AEC(qh TEMPsize);
    setT* tricenters = fn_1_2E7AEC(qh TEMPsize);
    facetT *neighbor, **neighborp, *facet = NULL;
    boolT firstinf = True;

    FOREACHneighbor_(atvertex)
        neighbor->seen2 = False;
    FOREACHneighbor_(vertex) {
        if (!neighbor->seen2) {
            facet = neighbor;
            break;
        }
    }
    while (facet) {
        facet->seen2 = True;
        if (neighbor->seen) {  // upstream tests neighbor, not facet
            if (facet->visitid) {
                if (!facet->tricoplanar || fn_1_2E6CD8(&tricenters, facet->center))
                    fn_1_2E99B4(&centers, facet);
            } else if (firstinf) {
                firstinf = False;
                fn_1_2E99B4(&centers, facet);
            }
        }
        FOREACHneighbor_(facet) {
            if (!neighbor->seen2) {
                if (fn_1_2E894C(vertex->neighbors, neighbor))
                    break;
                else
                    neighbor->seen2 = True;
            }
        }
        facet = neighbor;
    }
    if (qh CHECKfrequently) {
        FOREACHneighbor_(vertex) {
            if (!neighbor->seen2) {
                fn_1_2BB1B4(NULL, lbl_1_rodata_20748, fn_1_2DA8F8(vertex->point), neighbor->id);
                fn_1_2ED2D0(qh_ERRqhull, neighbor, NULL);
            }
        }
    }
    FOREACHneighbor_(atvertex)
        neighbor->seen2 = True;
    fn_1_2E7638(&tricenters);
    return centers;
}

// qh_detvnorm
extern "C" pointT* fn_1_2D3334(vertexT* vertex, vertexT* vertexA, setT* centers, realT* offsetp) {
    facetT *neighbor, **neighborp;
    int i, k, point_i, point_n;
    setT* simplex = NULL;
    pointT *point, **pointp, *point0, *midpoint, *normal, *inpoint;
    coordT *coord, *gmcoord, *normalp;
    setT* points = fn_1_2E7AEC(qh TEMPsize);
    boolT nearzero = False;
    boolT unbounded = False;
    int numcenters = 0;
    int dim = qh hull_dim - 1;
    realT dist, offset, angle, zero = lbl_1_rodata_1F468;

    midpoint = qh gm_matrix + qh hull_dim * qh hull_dim;  // last row
    for (k = 0; k < dim; k++)
        midpoint[k] = (vertex->point[k] + vertexA->point[k]) * lbl_1_rodata_1FB20;
    FOREACHsetelement_(facetT, centers, neighbor) {
        numcenters++;
        if (!neighbor->visitid)
            unbounded = True;
        else {
            if (!neighbor->center)
                neighbor->center = fn_1_2C3334(neighbor->vertices);
            fn_1_2E99B4(&points, neighbor->center);
        }
    }
    if (numcenters > dim) {
        simplex = fn_1_2E7AEC(qh TEMPsize);
        fn_1_2E99B4(&simplex, vertex->point);
        if (unbounded)
            fn_1_2E99B4(&simplex, midpoint);
        fn_1_2C1620(dim, points, NULL, 0, &simplex);
        fn_1_2E8E74(simplex, 0);
    } else if (numcenters == dim) {
        if (unbounded)
            fn_1_2E99B4(&points, midpoint);
        simplex = points;
    } else {
        fn_1_2BB1B4(qh ferr, lbl_1_rodata_20790, numcenters);
        fn_1_2ED2D0(qh_ERRqhull, NULL, NULL);
    }
    i = 0;
    gmcoord = qh gm_matrix;
    point0 = SETfirstt_(simplex, pointT);
    FOREACHsetelement_(pointT, simplex, point) {
        if (qh IStracing >= 4)
            fn_1_2C10D4(qh ferr, lbl_1_rodata_207D0, &point, 1, dim);
        if (point != point0) {
            qh gm_row[i++] = gmcoord;
            coord = point0;
            for (k = dim; k--;)
                *(gmcoord++) = *point++ - *coord++;
        }
    }
    qh gm_row[i] = gmcoord;  // does not overlap midpoint
    normal = gmcoord;
    fn_1_2BB204(dim, qh gm_row, point0, True, normal, &offset, &nearzero);
    if (qh_GOODvertexp == vertexA->point)
        inpoint = vertexA->point;
    else
        inpoint = vertex->point;
    zinc_(Zdistio);
    dist = fn_1_2C3BBC(dim, inpoint, normal, &offset);
    if (dist > lbl_1_rodata_1F468) {
        offset = -offset;
        normalp = normal;
        for (k = dim; k--;) {
            *normalp = -(*normalp);
            normalp++;
        }
    }
    if (qh VERIFYoutput || qh PRINTstatistics) {
        fn_1_2DA8F8(vertex->point);  // ids only used by traces
        fn_1_2DA8F8(vertexA->point);
        if (!unbounded) {
            zinc_(0xD4 / 4);  // Zdiststat
            dist = fn_1_2C3BBC(dim, midpoint, normal, &offset);
            if (dist < lbl_1_rodata_1F468)
                dist = -dist;
            zinc_(0x2E0 / 4);  // Zridgemid
            zmax_stat(0x2E8 / 4, dist);
            qhstat stats[0x2E4 / 4].r += dist;
            for (k = 0; k < dim; k++)
                midpoint[k] = vertexA->point[k] - vertex->point[k];  // overwrites midpoint
            fn_1_2BCCF4(midpoint, dim, False);
            angle = fn_1_2C3BBC(dim, midpoint, normal, &zero);
            if (angle < lbl_1_rodata_1F4F8)
                angle = angle + lbl_1_rodata_1F470;
            else
                angle = angle - lbl_1_rodata_1F470;
            if (angle < lbl_1_rodata_1F4F8)
                angle -= angle;  // upstream bug, kept
            if (nearzero) {
                zinc_(0x2D4 / 4);  // Zridge0
                zmax_stat(0x2DC / 4, angle);
                qhstat stats[0x2D8 / 4].r += angle;
            } else {
                zinc_(0x2EC / 4);  // Zridgeok
                zmax_stat(0x2F4 / 4, angle);
                qhstat stats[0x2F0 / 4].r += angle;
            }
        }
        if (simplex != points) {
            point = NULL;
            if (points) {
                point = SETfirstt_(points, pointT);
                point_n = fn_1_2E7D68(points);
                for (point_i = 0; point_i < point_n;
                     point_i++, point = (pointT*)points->e[point_i]) {
                    if (!fn_1_2E894C(simplex, point)) {
                        zinc_(0xD4 / 4);  // Zdiststat
                        dist = fn_1_2C3BBC(dim, point, normal, &offset);
                        if (dist < lbl_1_rodata_1F468)
                            dist = -dist;
                        zinc_(0x2C8 / 4);  // Zridge
                        zmax_stat(0x2D0 / 4, dist);
                        qhstat stats[0x2CC / 4].r += dist;
                    }
                }
            }
        }
    }
    *offsetp = offset;
    if (simplex != points)
        fn_1_2E7638(&simplex);
    fn_1_2E7638(&points);
    return normal;
}

static inline boolT qh_skipfacet(facetT* facet) {
    facetT *neighbor, **neighborp;

    if (qh_PRINTneighbors) {
        if (facet->good)
            return !qh_PRINTgood;
        FOREACHneighbor_(facet) {
            if (neighbor->good)
                return False;
        }
        return True;
    } else if (qh_PRINTgood)
        return !facet->good;
    else if (!facet->normal)
        return True;
    return !fn_1_2C29D4(facet->normal, NULL);
}

#define qh_COUNTfacet_                                        \
    if ((facet->visible && qh NEWfacets) || (!printall && qh_skipfacet(facet))) \
        facet->visitid = 0;                                   \
    else {                                                    \
        facet->visitid = ++numfacets;                         \
        totneighbors += fn_1_2E7D68(facet->neighbors);        \
        if (facet->simplicial) {                              \
            numsimplicial++;                                  \
            if (facet->keepcentrum && facet->tricoplanar)     \
                numtricoplanars++;                            \
        } else                                                \
            numridges += fn_1_2E7D68(facet->ridges);          \
        if (facet->coplanarset)                               \
            numcoplanars += fn_1_2E7D68(facet->coplanarset);  \
    }

// qh_countfacets
extern "C" void fn_1_2D3CDC(facetT* facetlist, setT* facets, boolT printall, int* numfacetsp,
                            int* numsimplicialp, int* totneighborsp, int* numridgesp,
                            int* numcoplanarsp, int* numtricoplanarsp) {
    facetT *facet, **facetp;
    int numfacets = 0, numsimplicial = 0, numridges = 0;
    int totneighbors = 0, numcoplanars = 0, numtricoplanars = 0;

    for (facet = facetlist; facet && facet->next; facet = facet->next) {
        qh_COUNTfacet_
    }
    FOREACHsetelement_(facetT, facets, facet) {
        qh_COUNTfacet_
    }
    qh visit_id += numfacets + 1;
    *numfacetsp = numfacets;
    *numsimplicialp = numsimplicial;
    *totneighborsp = totneighbors;
    *numridgesp = numridges;
    *numcoplanarsp = numcoplanars;
    *numtricoplanarsp = numtricoplanars;
}

// qh_compare_facetvisit
extern "C" int fn_1_2D4040(const void* p1, const void* p2) {
    facetT *a = *((facetT**)p1), *b = *((facetT**)p2);
    int i, j;

    if (!(i = a->visitid))
        i = -a->id;
    if (!(j = b->visitid))
        j = -b->id;
    return i - j;
}

// qh_compare_facetmerge
extern "C" int fn_1_2D4078(const void* p1, const void* p2) {
    facetT *a = *((facetT**)p1), *b = *((facetT**)p2);

    return a->nummerge - b->nummerge;
}

// qh_compare_facetarea
extern "C" int fn_1_2D4098(const void* p1, const void* p2) {
    facetT *a = *((facetT**)p1), *b = *((facetT**)p2);

    if (!a->isarea)
        return -1;
    if (!b->isarea)
        return 1;
    if (a->f.area > b->f.area)
        return 1;
    else if (a->f.area == b->f.area)
        return 0;
    return -1;
}

// qh_produce_output
extern "C" void fn_1_2D40F8(void) {
    int i, tempsize = fn_1_2E7D68((setT*)qhmem.tempstack), d_1;

    if (qh VORONOI) {
        fn_1_2E0828(qh_ASvoronoi);
        fn_1_2DC700();
    }
    if (qh_TRIangulate) {
        fn_1_2DCC18();
        if (qh VERIFYoutput && !qh CHECKfrequently)
            fn_1_2E08E0(qh facet_list);
    }
    fn_1_2DFC84(qh facet_list);
    if (qh_GETarea)
        fn_1_2C2F00(qh facet_list);
    if (qh_KEEParea || qh_KEEPmerge || qh_KEEPminArea < qh_REALmax * lbl_1_rodata_1FB20)
        fn_1_2D27D0(qh facet_list);
    if (qh PRINTsummary)
        fn_1_2E35A0(qh ferr);
    else if (qh_PRINTout[0] == 0)
        fn_1_2E35A0(qh_fout);
    for (i = 0; i < 28; i++)
        fn_1_2CB48C(qh_fout, qh_PRINTout[i], qh facet_list, NULL, !qh_ALL);
    fn_1_2EAEEC();
    if (qh PRINTprecision && !qh MERGING &&
        (qh JOGGLEmax > qh_REALmax * lbl_1_rodata_1FB20 || qh RERUN))
        fn_1_2E9C94(qh ferr, qhstat stats[0xB54 / 4].i, NULL);  // precision
    if (qh VERIFYoutput && (zzval_(0x2C8 / 4) > 0 || zzval_(0x2E0 / 4) > 0))
        fn_1_2E9C94(qh ferr, qhstat stats[0xB58 / 4].i, NULL);  // vridges
    if (qh PRINTstatistics) {
        fn_1_2EA99C();
        fn_1_2EA0D0(qh ferr, lbl_1_rodata_1FB1C);
        fn_1_2D43FC(qh ferr);
        d_1 = sizeof(setT) + (qh hull_dim - 1) * sizeof(void*);
        fn_1_2BB1B4(qh ferr, lbl_1_rodata_207F8, sizeof(mergeT), sizeof(ridgeT),
                    sizeof(vertexT), sizeof(facetT), qh normal_size, d_1,
                    d_1 + sizeof(void*));
    }
    if (fn_1_2E7D68((setT*)qhmem.tempstack) != tempsize) {
        fn_1_2BB1B4(qh ferr, lbl_1_rodata_20878, fn_1_2E7D68((setT*)qhmem.tempstack));
        fn_1_2ED2D0(qh_ERRqhull, NULL, NULL);
    }
}

// qh_memstatistics
extern "C" void fn_1_2D43FC(void* fp) {
    int i, count, totfree = 0;
    void* object;

    for (i = 0; i < qhmem.TABLEsize; i++) {
        count = 0;
        for (object = qhmem.freelists[i]; object; object = *((void**)object))
            count++;
        totfree += qhmem.sizetable[i] * count;
    }
    fn_1_2BB1B4(fp, lbl_1_rodata_208C8, qhmem.cntquick, qhmem.cntshort, qhmem.cntlong,
                qhmem.freeshort, qhmem.freelong, qhmem.totshort - qhmem.freesize - totfree,
                totfree, qhmem.maxlong, qhmem.totlong, qhmem.cntlong - qhmem.freelong,
                qhmem.BUFsize, qhmem.BUFinit);
    if (qhmem.cntlarger) {
        fn_1_2BB1B4(fp, lbl_1_rodata_20A1C, (float)qhmem.totlarger / qhmem.cntlarger);
        fn_1_2BB1B4(fp, lbl_1_rodata_20A54);
    }
    for (i = 0; i < qhmem.TABLEsize; i++) {
        count = 0;
        for (object = qhmem.freelists[i]; object; object = *((void**)object))
            count++;
        fn_1_2BB1B4(fp, lbl_1_rodata_20A70, qhmem.sizetable[i], count);
    }
    fn_1_2BB1B4(fp, lbl_1_rodata_20A78);
}

// qh_memsize
extern "C" void fn_1_2D45D8(int size) {
    int k;

    if (qhmem.LASTsize) {
        fn_1_2BB1B4(qhmem.ferr, lbl_1_rodata_20A88);
        fn_1_2ED2D0(qh_ERRqhull, NULL, NULL);
    }
    size = (size + qhmem.ALIGNmask) & ~qhmem.ALIGNmask;
    for (k = qhmem.TABLEsize; k--;) {
        if (qhmem.sizetable[k] == size)
            return;
    }
    if (qhmem.TABLEsize < qhmem.NUMsizes)
        qhmem.sizetable[qhmem.TABLEsize++] = size;
    else
        fn_1_2BB1B4(qhmem.ferr, lbl_1_rodata_20ABC, qhmem.NUMsizes);
}

// qh_memsetup
extern "C" void fn_1_2D46C4(void) {
    int k, i;

    fn_8007B464(qhmem.sizetable, qhmem.TABLEsize, sizeof(int), fn_1_2D4D84);
    qhmem.LASTsize = qhmem.sizetable[qhmem.TABLEsize - 1];
    if (qhmem.LASTsize >= qhmem.BUFsize || qhmem.LASTsize >= qhmem.BUFinit) {
        fn_1_2BB1B4(qhmem.ferr, lbl_1_rodata_20B04, qhmem.LASTsize, qhmem.BUFsize,
                    qhmem.BUFinit);
        fn_1_2ED2D0(4, NULL, NULL);
    }
    if (!(qhmem.indextable = (int*)fn_1_236CD0((qhmem.LASTsize + 1) * sizeof(int), 0x12))) {
        fn_1_2BB1B4(qhmem.ferr, lbl_1_rodata_20B64);
        fn_1_2ED2D0(4, NULL, NULL);
    }
    for (k = qhmem.LASTsize + 1; k--;)
        qhmem.indextable[k] = k;
    i = 0;
    for (k = 0; k <= qhmem.LASTsize; k++) {
        if (qhmem.indextable[k] <= qhmem.sizetable[i])
            qhmem.indextable[k] = i;
        else
            qhmem.indextable[k] = ++i;
    }
}

// qh_meminitbuffers
extern "C" void fn_1_2D484C(int tracelevel, int alignment, int numsizes, int bufsize,
                            int bufinit) {
    qhmem.IStracing = tracelevel;
    qhmem.NUMsizes = numsizes;
    qhmem.BUFsize = bufsize;
    qhmem.BUFinit = bufinit;
    qhmem.ALIGNmask = alignment - 1;
    qhmem.sizetable = (int*)fn_1_236CD0(numsizes * sizeof(int), 0x12);
    memset(qhmem.sizetable, 0, numsizes * sizeof(int));
    qhmem.freelists = (void**)fn_1_236CD0(numsizes * sizeof(void*), 0x12);
    memset(qhmem.freelists, 0, numsizes * sizeof(void*));
    if (!qhmem.sizetable || !qhmem.freelists) {
        fn_1_2BB1B4(qhmem.ferr, lbl_1_rodata_20B94);
        fn_1_2ED2D0(4, NULL, NULL);
    }
    if (qhmem.IStracing >= 1)
        fn_1_2BB1B4(qhmem.ferr, lbl_1_rodata_20BC4, alignment);
}

// qh_meminit
extern "C" void fn_1_2D4968(void* ferr) {
    memset(&qhmem, 0, sizeof qhmem);
    qhmem.ferr = ferr;
}

// qh_memfreeshort
extern "C" void fn_1_2D49B0(int* curlong, int* totlong) {
    void *buffer, *nextbuffer;

    *curlong = qhmem.cntlong - qhmem.freelong;
    *totlong = qhmem.totlong;
    for (buffer = qhmem.curbuffer; buffer; buffer = nextbuffer) {
        nextbuffer = *((void**)buffer);
        fn_1_236D24(buffer);
    }
    qhmem.curbuffer = NULL;
    if (qhmem.LASTsize) {
        fn_1_236D24(qhmem.indextable);
        fn_1_236D24(qhmem.freelists);
        fn_1_236D24(qhmem.sizetable);
    }
    memset(&qhmem, 0, sizeof qhmem);  // retail does not preserve ferr
}

// qh_memfree
extern "C" void fn_1_2D4A70(void* object, int size) {
    void** freelistp;

    if (!object)
        return;
    if (size <= qhmem.LASTsize) {
        qhmem.freeshort++;
        freelistp = qhmem.freelists + qhmem.indextable[size];
        *((void**)object) = *freelistp;
        *freelistp = object;
    } else {
        qhmem.freelong++;
        qhmem.totlong -= size;
        fn_1_236D24(object);
        if (qhmem.IStracing >= 5)
            fn_1_2BB1B4(qhmem.ferr, lbl_1_rodata_20C00, size, object);
    }
}

// qh_memalloc
extern "C" void* fn_1_2D4B38(int insize) {
    void **freelistp, *newbuffer;
    int index, size;
    int outsize, bufsize;
    void* object;

    if ((unsigned)insize <= (unsigned)qhmem.LASTsize) {
        index = qhmem.indextable[insize];
        freelistp = qhmem.freelists + index;
        if ((object = *freelistp) != NULL) {
            qhmem.cntquick++;
            *freelistp = *((void**)*freelistp);
            return object;
        } else {
            outsize = qhmem.sizetable[index];
            qhmem.cntshort++;
            if (outsize > qhmem.freesize) {
                if (!qhmem.curbuffer)
                    bufsize = qhmem.BUFinit;
                else
                    bufsize = qhmem.BUFsize;
                qhmem.totshort += bufsize;
                if (!(newbuffer = fn_1_236CD0(bufsize, 0x12))) {
                    fn_1_2BB1B4(qhmem.ferr, lbl_1_rodata_20C24);
                    fn_1_2ED2D0(4, NULL, NULL);
                }
                *((void**)newbuffer) = qhmem.curbuffer;
                qhmem.curbuffer = newbuffer;
                size = (sizeof(void**) + qhmem.ALIGNmask) & ~qhmem.ALIGNmask;
                qhmem.freemem = (void*)((char*)newbuffer + size);
                qhmem.freesize = bufsize - size;
            }
            object = qhmem.freemem;
            qhmem.freemem = (void*)((char*)qhmem.freemem + outsize);
            qhmem.freesize -= outsize;
            return object;
        }
    } else {
        if (!qhmem.indextable) {
            fn_1_2BB1B4(qhmem.ferr, lbl_1_rodata_20C54);
            fn_1_2ED2D0(qh_ERRqhull, NULL, NULL);
        }
        outsize = insize;
        qhmem.cntlong++;
        qhmem.curlong++;
        qhmem.totlong += outsize;
        if (qhmem.maxlong < qhmem.totlong)
            qhmem.maxlong = qhmem.totlong;
        if (!(object = fn_1_236CD0(outsize, 0x12))) {
            fn_1_2BB1B4(qhmem.ferr, lbl_1_rodata_20C24);
            fn_1_2ED2D0(4, NULL, NULL);
        }
        if (qhmem.IStracing >= 5)
            fn_1_2BB1B4(qhmem.ferr, lbl_1_rodata_20C9C, outsize, object);
    }
    return object;
}
