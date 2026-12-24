// main_rel unit .text 0x2E1B80-0x2E4294
//
// qhull (public source, qhull.org, poly2.c and qhull.c): qh_checkconvex,
// qh_check_points, qh_check_output, qh_check_maxout, qh_check_bestdist,
// qh_addhash and qh_printsummary, transferred against the retail asm.

#include "rel/qhull.h"

extern "C" {
extern int __float_max[];
extern const float lbl_1_rodata_216F0;  // 0.0f
extern const float lbl_1_rodata_216F4;  // 2.0f
extern const double lbl_1_rodata_219D0;  // 0.0
extern const float lbl_1_rodata_219D8;  // 0.5f
extern const float lbl_1_rodata_22E30;  // qh_VERIFYdirect
extern const double lbl_1_rodata_23B00;  // 100.0
extern const float lbl_1_rodata_23B08;  // 0.5f
extern const double lbl_1_rodata_23B58;  // 0.0
extern const float lbl_1_rodata_23BAC;  // 2.0f
extern const double lbl_1_rodata_23BF0;  // 0.05
extern const float lbl_1_rodata_23C08;  // -2.0f

extern const char lbl_1_rodata_21844[], lbl_1_rodata_21880[], lbl_1_rodata_220D8[],
    lbl_1_rodata_2240C[], lbl_1_rodata_2244C[], lbl_1_rodata_226C0[], lbl_1_rodata_22B94[],
    lbl_1_rodata_22BA4[], lbl_1_rodata_22BE8[], lbl_1_rodata_22C04[], lbl_1_rodata_22C4C[],
    lbl_1_rodata_22C5C[], lbl_1_rodata_22CAC[], lbl_1_rodata_22CBC[], lbl_1_rodata_22D18[],
    lbl_1_rodata_22D7C[], lbl_1_rodata_22DD0[], lbl_1_rodata_22E34[], lbl_1_rodata_22EB8[],
    lbl_1_rodata_22F30[], lbl_1_rodata_22FCC[], lbl_1_rodata_2304C[], lbl_1_rodata_23054[],
    lbl_1_rodata_230CC[], lbl_1_rodata_2310C[], lbl_1_rodata_23168[], lbl_1_rodata_231EC[],
    lbl_1_rodata_2321C[], lbl_1_rodata_23244[], lbl_1_rodata_232A0[], lbl_1_rodata_23344[],
    lbl_1_rodata_233D0[], lbl_1_rodata_23418[], lbl_1_rodata_23464[], lbl_1_rodata_234A0[],
    lbl_1_rodata_234C4[], lbl_1_rodata_234D8[], lbl_1_rodata_234DC[], lbl_1_rodata_23514[],
    lbl_1_rodata_2353C[], lbl_1_rodata_2356C[], lbl_1_rodata_23590[], lbl_1_rodata_23598[],
    lbl_1_rodata_235CC[], lbl_1_rodata_23620[], lbl_1_rodata_23664[], lbl_1_rodata_23684[],
    lbl_1_rodata_236A8[], lbl_1_rodata_236DC[], lbl_1_rodata_23720[], lbl_1_rodata_2373C[],
    lbl_1_rodata_23768[], lbl_1_rodata_23780[], lbl_1_rodata_2378C[], lbl_1_rodata_23794[],
    lbl_1_rodata_237B4[], lbl_1_rodata_237DC[], lbl_1_rodata_23808[], lbl_1_rodata_23840[],
    lbl_1_rodata_23868[], lbl_1_rodata_23884[], lbl_1_rodata_2389C[], lbl_1_rodata_238A8[],
    lbl_1_rodata_238B4[], lbl_1_rodata_238D0[], lbl_1_rodata_238E8[], lbl_1_rodata_23908[],
    lbl_1_rodata_23934[], lbl_1_rodata_2395C[], lbl_1_rodata_23978[], lbl_1_rodata_23980[],
    lbl_1_rodata_23984[], lbl_1_rodata_239A8[], lbl_1_rodata_239D0[], lbl_1_rodata_239F0[],
    lbl_1_rodata_23A1C[], lbl_1_rodata_23A48[], lbl_1_rodata_23A78[], lbl_1_rodata_23A98[],
    lbl_1_rodata_23ACC[], lbl_1_rodata_23B0C[], lbl_1_rodata_23B3C[], lbl_1_rodata_23B60[],
    lbl_1_rodata_23B7C[], lbl_1_rodata_23B88[], lbl_1_rodata_23B90[], lbl_1_rodata_23BB0[],
    lbl_1_rodata_23BE4[], lbl_1_rodata_23BF8[], lbl_1_rodata_23C04[], lbl_1_rodata_23C0C[];

unsigned int fn_1_23737C(void);                                  // qh_SECticks
void fn_1_2BB1B4(void* fp, const char* fmt, ...);                // fprintf
facetT* fn_1_2BDD94(int ischeckmax, pointT* point, facetT* start, int noupper,
                    realT* bestdist, int* numpart);              // qh_findbesthorizon
pointT* fn_1_2BCE6C(facetT* facet);                              // qh_getcentrum
void fn_1_2BE5E0(pointT* point, facetT* facet, realT* dist);     // qh_distplane
void fn_1_2C1364(facetT* facet, realT* outerplane, realT* innerplane);  // qh_outerinner
realT fn_1_2C1F68(void);                                         // qh_maxouter
facetT* fn_1_2C3184(pointT* point, facetT* facet, realT* distp, facetT** facetlist);  // qh_findgooddist
void fn_1_2D4A70(void* object, int size);                        // qh_memfree
int fn_1_2DA8F8(pointT* point);                                  // qh_pointid
boolT fn_1_2DC21C(facetT* facet, realT* distp, boolT allerror);  // qh_checkflipped
void fn_1_2DE098(void);                                          // qh_nearcoplanar
void fn_1_2E08E0(facetT* facetlist);                             // qh_checkpolygon
void fn_1_2E4294(const char* msg);                               // qh_precision
void fn_1_2E5868(int exitcode, facetT* facet, facetT* otherfacet);  // qh_errexit2
void fn_1_2E6B58(setT* set, int idx, int size);                  // qh_setzero
void fn_1_2E7638(setT** set);                                    // qh_settempfree
setT* fn_1_2E7AEC(int setsize);                                  // qh_settemp
int fn_1_2E7D68(setT* set);                                      // qh_setsize
int fn_1_2EA764(int i, int* nextindex);                          // qh_newstats
void fn_1_2ED2CC(const char* msg, facetT* a, facetT* b, ridgeT* r, vertexT* v);  // qh_errprint
void fn_1_2ED2D0(int exitcode, facetT* facet, ridgeT* ridge);    // qh_errexit

void fn_1_2E1B80(facetT* facetlist, int fault);
void fn_1_2E2F5C(void);
}

#define REALmax (*(float*)__float_max)
#define ferr (lbl_1_bss_673E0.ferr)
#define print fn_1_2BB1B4
#define zz(off) (lbl_1_bss_67F78.stats[(off) / 4].i)
#define ww(off) (lbl_1_bss_67F78.stats[(off) / 4].r)
#define FORALLfacet_(list) for (facet = (list); facet && facet->next; facet = facet->next)

#pragma always_inline on

// qh_point_add
static inline void point_add(setT* set, pointT* point, void* elem) {
    int id, size;

    size = (int)set->e[set->maxsize];
    size = size ? size - 1 : set->maxsize;
    if ((id = fn_1_2DA8F8(point)) < 0)
        print(ferr, lbl_1_rodata_21844, point, id);
    else if (id >= size) {
        print(ferr, lbl_1_rodata_21880, id, size);
        fn_1_2ED2D0(qh_ERRqhull, NULL, NULL);
    } else
        set->e[id] = elem;
}

// qh_point
static inline pointT* point_of(int id) {
    if (id < 0)
        return NULL;
    if (id < qh num_points)
        return qh first_point + id * qh hull_dim;
    id -= qh num_points;
    if (id < fn_1_2E7D68(qh other_points))
        return (pointT*)qh other_points->e[id];
    return NULL;
}

// qh_pointfacet
static inline setT* pointfacet(void) {
    int numpoints = qh num_points + fn_1_2E7D68(qh other_points);
    setT* facets;
    facetT* facet;
    vertexT *vertex, **vertexp;
    pointT *point, **pointp;

    facets = fn_1_2E7AEC(numpoints);
    fn_1_2E6B58(facets, 0, numpoints);
    qh vertex_visit++;
    FORALLfacet_(qh facet_list) {
        FOREACHvertex_(facet->vertices) {
            if (vertex->visitid != qh vertex_visit) {
                vertex->visitid = qh vertex_visit;
                point_add(facets, vertex->point, facet);
            }
        }
        FOREACHsetelement_(pointT, facet->coplanarset, point)
            point_add(facets, point, facet);
        FOREACHsetelement_(pointT, facet->outsideset, point)
            point_add(facets, point, facet);
    }
    return facets;
}

// qh_checkconvex
extern "C" void fn_1_2E1B80(facetT* facetlist, int fault) {
    facetT *facet, *neighbor, **neighborp, *errfacet1 = NULL, *errfacet2 = NULL;
    vertexT* vertex;
    realT dist;
    pointT* centrum;
    boolT waserror = False, centrum_warning = False, tempcentrum = False, allsimplicial;
    int neighbor_i;

    if (!qh RERUN) {
        zz(0x5C) = 0;  // Zconcaveridges
        zz(0x84) = 0;  // Zcoplanarridges
    }
    FORALLfacet_(facetlist) {
        if (facet->flipped) {
            fn_1_2E4294(lbl_1_rodata_22B94);
            print(ferr, lbl_1_rodata_22BA4, facet->id);
            errfacet1 = facet;
            waserror = True;
            continue;
        }
        if (qh MERGING && (!qh ZEROcentrum || !facet->simplicial || facet->tricoplanar))
            allsimplicial = False;
        else {
            allsimplicial = True;
            neighbor_i = 0;
            FOREACHneighbor_(facet) {
                vertex = (vertexT*)facet->vertices->e[neighbor_i++];
                if (!neighbor->simplicial || neighbor->tricoplanar) {
                    allsimplicial = False;
                    continue;
                }
                fn_1_2BE5E0(vertex->point, neighbor, &dist);
                if (dist > -qh DISTround) {
                    if (fault == 1) {  // qh_DATAfault
                        fn_1_2E4294(lbl_1_rodata_22BE8);
                        print(ferr, lbl_1_rodata_22C04, dist);
                        fn_1_2ED2D0(2, NULL, NULL);
                    }
                    if (dist > qh DISTround) {
                        zz(0x5C)++;
                        fn_1_2E4294(lbl_1_rodata_22C4C);
                        print(ferr, lbl_1_rodata_22C5C, facet->id, neighbor->id,
                              fn_1_2DA8F8(vertex->point), vertex->id, dist);
                        errfacet1 = facet;
                        errfacet2 = neighbor;
                        waserror = True;
                    } else if (qh ZEROcentrum) {
                        if (dist > lbl_1_rodata_216F0) {
                            zz(0x84)++;
                            fn_1_2E4294(lbl_1_rodata_22CAC);
                            print(ferr, lbl_1_rodata_22CBC, facet->id, neighbor->id,
                                  fn_1_2DA8F8(vertex->point), vertex->id, dist);
                            errfacet1 = facet;
                            errfacet2 = neighbor;
                            waserror = True;
                        }
                    } else {
                        zz(0x84)++;
                        fn_1_2E4294(lbl_1_rodata_22CAC);
                    }
                }
            }
        }
        if (!allsimplicial) {
            if (qh CENTERtype == 2) {  // qh_AScentrum
                if (!facet->center)
                    facet->center = fn_1_2BCE6C(facet);
                centrum = facet->center;
            } else {
                if (!centrum_warning && (!facet->simplicial || facet->tricoplanar)) {
                    centrum_warning = True;
                    print(ferr, lbl_1_rodata_22D18);
                }
                centrum = fn_1_2BCE6C(facet);
                tempcentrum = True;
            }
            FOREACHneighbor_(facet) {
                if (qh ZEROcentrum && facet->simplicial && neighbor->simplicial)
                    continue;
                if (facet->tricoplanar || neighbor->tricoplanar)
                    continue;
                zz(0xC4)++;  // Zdistconvex
                fn_1_2BE5E0(centrum, neighbor, &dist);
                if (dist > qh DISTround) {
                    zz(0x5C)++;
                    fn_1_2E4294(lbl_1_rodata_22C4C);
                    print(ferr, lbl_1_rodata_22D7C, facet->id, neighbor->id, facet->id, dist,
                          neighbor->id);
                    errfacet1 = facet;
                    errfacet2 = neighbor;
                    waserror = True;
                } else if (dist >= lbl_1_rodata_219D0) {
                    zz(0x84)++;
                    fn_1_2E4294(lbl_1_rodata_22CAC);
                    print(ferr, lbl_1_rodata_22DD0, facet->id, neighbor->id, facet->id, dist,
                          neighbor->id);
                    errfacet1 = facet;
                    errfacet2 = neighbor;
                    waserror = True;
                }
            }
            if (tempcentrum)
                fn_1_2D4A70(centrum, qh normal_size);
        }
    }
    if (waserror && !qh FORCEoutput)
        fn_1_2E5868(3, errfacet1, errfacet2);
}

// qh_check_point
static inline void check_point(pointT* point, facetT* facet, realT* maxoutside, realT* maxdist,
                               facetT** errfacet1, facetT** errfacet2) {
    realT dist;

    fn_1_2BE5E0(point, facet, &dist);
    if (dist > *maxoutside) {
        if (*errfacet1 != facet) {
            *errfacet2 = *errfacet1;
            *errfacet1 = facet;
        }
        print(ferr, lbl_1_rodata_2310C, fn_1_2DA8F8(point), facet->id, dist, *maxoutside);
    }
    if (*maxdist < dist)
        *maxdist = dist;
}

// qh_check_points
extern "C" void fn_1_2E2034(void) {
    facetT *facet, *errfacet1 = NULL, *errfacet2 = NULL;
    realT total, maxoutside, maxdist = -REALmax;
    pointT *point, **pointp, *pointtemp;
    boolT testouter;

    maxoutside = fn_1_2C1F68();
    maxoutside += qh DISTround;
    if (qh num_good)
        total = (float)qh num_good * (float)qh num_points;
    else
        total = (float)qh num_facets * (float)qh num_points;
    if (total >= lbl_1_rodata_22E30 && !qh maxoutdone) {
        if (qh SKIPcheckmax && qh MERGING)
            print(ferr, lbl_1_rodata_22E34);
        fn_1_2E2F5C();
    } else {
        testouter = qh maxoutdone != 0;
        if (qh MERGEexact)
            print(ferr, lbl_1_rodata_22EB8);
        else if (qh SKIPcheckmax || qh NOnearinside)
            print(ferr, lbl_1_rodata_22F30);
        if (qh PRINTprecision) {
            if (testouter)
                print(ferr, lbl_1_rodata_22FCC,
                      qh ONLYgood ? lbl_1_rodata_2304C : lbl_1_rodata_226C0, total);
            else
                print(ferr, lbl_1_rodata_23054, maxoutside,
                      qh ONLYgood ? lbl_1_rodata_2304C : lbl_1_rodata_226C0, total);
        }
        FORALLfacet_(qh facet_list) {
            if (!facet->good && qh ONLYgood)
                continue;
            if (facet->flipped)
                continue;
            if (!facet->normal) {
                print(ferr, lbl_1_rodata_230CC, facet->id);
                continue;
            }
            if (testouter)
                maxoutside = facet->maxoutside + lbl_1_rodata_216F4 * qh DISTround;
            for (point = qh first_point, pointtemp = qh first_point + qh hull_dim * qh num_points;
                 point < pointtemp; point += qh hull_dim) {
                if (point != qh GOODpointp)
                    check_point(point, facet, &maxoutside, &maxdist, &errfacet1, &errfacet2);
            }
            FOREACHsetelement_(pointT, qh other_points, point) {
                if (point != qh GOODpointp)
                    check_point(point, facet, &maxoutside, &maxdist, &errfacet1, &errfacet2);
            }
        }
        if (maxdist > qh outside_err) {
            print(ferr, lbl_1_rodata_23168, maxdist, qh outside_err);
            fn_1_2E5868(3, errfacet1, errfacet2);
        } else if (errfacet1 && qh outside_err > REALmax * lbl_1_rodata_219D8)
            fn_1_2E5868(3, errfacet1, errfacet2);
    }
}

// qh_checkflipped_all
static inline void checkflipped_all(facetT* facetlist) {
    facetT* facet;
    boolT waserror = False;
    realT dist;

    if (facetlist == qh facet_list)
        zz(0x13C) = 0;  // Zflippedfacets
    FORALLfacet_(facetlist) {
        if (facet->normal && !fn_1_2DC21C(facet, &dist, False)) {
            print(ferr, lbl_1_rodata_2240C, facet->id, dist);
            if (!qh FORCEoutput) {
                fn_1_2ED2CC(lbl_1_rodata_220D8, facet, NULL, NULL, NULL);
                waserror = True;
            }
        }
    }
    if (waserror) {
        print(ferr, lbl_1_rodata_2244C, -qh DISTround);
        fn_1_2ED2D0(3, NULL, NULL);
    }
}

// qh_check_output
extern "C" void fn_1_2E24DC(void) {
    int i;

    if (qh STOPcone)
        return;
    if (qh VERIFYoutput | qh IStracing | qh CHECKfrequently) {
        fn_1_2E08E0(qh facet_list);
        checkflipped_all(qh facet_list);
        fn_1_2E1B80(qh facet_list, qh_ALGORITHMfault);
    } else if (!qh MERGING && fn_1_2EA764(zz(0xB54), &i)) {  // qhstat precision
        checkflipped_all(qh facet_list);
        fn_1_2E1B80(qh facet_list, qh_ALGORITHMfault);
    }
}

// qh_check_maxout
extern "C" void fn_1_2E2778(void) {
    facetT *facet, *bestfacet, *neighbor, **neighborp, *facetlist;
    realT dist, maxoutside, minvertex, old_maxoutside;
    pointT* point;
    int numpart = 0, facet_i, facet_n, notgood = 0;
    setT *facets, *vertices;
    vertexT* vertex;

    maxoutside = minvertex = lbl_1_rodata_216F0;
    if (qh VERTEXneighbors &&
        (qh PRINTsummary || qh KEEPinside || qh KEEPcoplanar || qh TRACElevel ||
         qh PRINTstatistics || qh PRINTout0 == 0x17 || qh PRINTout0 == 0)) {
        {  // qh_pointvertex
            int numpoints = qh num_points + fn_1_2E7D68(qh other_points);
            vertices = fn_1_2E7AEC(numpoints);
            fn_1_2E6B58(vertices, 0, numpoints);
            FORALLvertices
                point_add(vertices, vertex->point, vertex);
        }
        FORALLvertices {
            FOREACHsetelement_(facetT, vertex->neighbors, neighbor) {
                zz(0xD8)++;  // Zdistvertex
                fn_1_2BE5E0(vertex->point, neighbor, &dist);
                if (minvertex > dist)
                    minvertex = dist;
                if (-dist > qh TRACEdist || dist > qh TRACEdist || neighbor == qh tracefacet ||
                    vertex == qh tracevertex)
                    print(ferr, lbl_1_rodata_231EC, fn_1_2DA8F8(vertex->point), vertex->id, dist,
                          neighbor->id);
            }
        }
        if (qh MERGING) {
            if (ww(0x208) > qh min_vertex)  // Wminvertex
                ww(0x208) = qh min_vertex;
        }
        qh min_vertex = minvertex;
        fn_1_2E7638(&vertices);
    }
    facets = pointfacet();
    do {
        old_maxoutside = qh max_outside < maxoutside ? maxoutside : qh max_outside;
        if (((facet = NULL), facets)) {
            for (facet_i = 0, facet = (facetT*)facets->e[0], facet_n = fn_1_2E7D68(facets);
                 facet_i < facet_n; facet = (facetT*)facets->e[++facet_i]) {
                if (!facet)
                    continue;
                point = point_of(facet_i);
                if (point == qh GOODpointp)
                    continue;
                zz(0x304)++;  // Ztotcheck
                fn_1_2BE5E0(point, facet, &dist);
                numpart++;
                bestfacet = fn_1_2BDD94(1, point, facet, False, &dist, &numpart);
                if (bestfacet && dist > maxoutside) {
                    if (qh ONLYgood && !bestfacet->good &&
                        !((bestfacet = fn_1_2C3184(point, bestfacet, &dist, &facetlist)) &&
                          dist > maxoutside))
                        notgood++;
                    else
                        maxoutside = dist;
                }
                if (dist > qh TRACEdist || (bestfacet && bestfacet == qh tracefacet))
                    print(ferr, lbl_1_rodata_2321C, fn_1_2DA8F8(point), dist, bestfacet->id);
            }
        }
    } while (maxoutside > lbl_1_rodata_216F4 * old_maxoutside);
    zz(0x48) += numpart;  // Zcheckpart
    fn_1_2E7638(&facets);
    ww(0x1AC) = maxoutside - qh max_outside;  // Wmaxout
    if (ww(0x1B0) < qh max_outside)          // Wmaxoutside
        ww(0x1B0) = qh max_outside;
    qh max_outside = maxoutside;
    fn_1_2DE098();
    qh maxoutdone = True;
}

// qh_check_bestdist
extern "C" void fn_1_2E2F5C(void) {
    boolT waserror = False, unassigned;
    facetT *facet, *bestfacet, *errfacet1 = NULL, *errfacet2 = NULL;
    facetT* facetlist;
    realT dist, maxoutside, maxdist = -REALmax;
    pointT* point;
    int numpart = 0, facet_i, facet_n, notgood = 0, notverified = 0;
    setT* facets;

    maxoutside = fn_1_2C1F68();
    maxoutside += qh DISTround;
    facets = pointfacet();
    if (qh PRINTprecision)
        print(ferr, lbl_1_rodata_23244, fn_1_2E7D68(facets), maxoutside,
              qh ONLYgood ? lbl_1_rodata_2304C : lbl_1_rodata_226C0);
    if (((facet = NULL), facets)) {
        for (facet_i = 0, facet = (facetT*)facets->e[0], facet_n = fn_1_2E7D68(facets);
             facet_i < facet_n; facet = (facetT*)facets->e[++facet_i]) {
            if (facet)
                unassigned = False;
            else {
                unassigned = True;
                facet = qh facet_list;
            }
            point = point_of(facet_i);
            if (point == qh GOODpointp)
                continue;
            fn_1_2BE5E0(point, facet, &dist);
            numpart++;
            bestfacet = fn_1_2BDD94(0, point, facet, True, &dist, &numpart);
            facet = bestfacet;
            if (maxdist < dist)
                maxdist = dist;
            if (dist > maxoutside) {
                if (qh ONLYgood && !bestfacet->good &&
                    !((bestfacet = fn_1_2C3184(point, bestfacet, &dist, &facetlist)) &&
                      dist > maxoutside))
                    notgood++;
                else {
                    waserror = True;
                    print(ferr, lbl_1_rodata_2310C, facet_i, bestfacet->id, dist, maxoutside);
                    if (errfacet1 != bestfacet) {
                        errfacet2 = errfacet1;
                        errfacet1 = bestfacet;
                    }
                }
            } else if (unassigned && dist < -qh MAXcoplanar)
                notverified++;
        }
    }
    fn_1_2E7638(&facets);
    if (notverified && !qh DELAUNAY && qh PRINTprecision)
        print(ferr, lbl_1_rodata_232A0, notverified);
    if (maxdist > qh outside_err) {
        print(ferr, lbl_1_rodata_23344, maxdist, qh outside_err);
        fn_1_2E5868(3, errfacet1, errfacet2);
    } else if (waserror && qh outside_err > REALmax * lbl_1_rodata_219D8)
        fn_1_2E5868(3, errfacet1, errfacet2);
}

// qh_addhash
extern "C" void fn_1_2E3554(void* newelem, setT* hashtable, int hashsize, int hash) {
    int scan;
    void* elem;

    for (scan = hash; (elem = hashtable->e[scan]) != NULL;
         scan = (++scan >= hashsize ? 0 : scan)) {
        if (elem == newelem)
            break;
    }
    if (!elem)
        hashtable->e[scan] = newelem;
}

// qh_printsummary
extern "C" void fn_1_2E35A0(void* fp) {
    realT ratio, outerplane, innerplane;
    float cpu;
    int size, id, nummerged, numvertices, numcoplanars = 0, nonsimplicial = 0;
    int goodused;
    facetT* facet;
    const char* s;
    int numdel = zz(0xB4);  // Zdelvertextot
    int numtricoplanars = 0;

    size = qh num_points + fn_1_2E7D68(qh other_points);
    numvertices = qh num_vertices - fn_1_2E7D68(qh del_vertices);
    id = fn_1_2DA8F8(qh GOODpointp);
    FORALLfacet_(qh facet_list) {
        if (facet->coplanarset)
            numcoplanars += fn_1_2E7D68(facet->coplanarset);
        if (facet->good) {
            if (facet->simplicial) {
                if (facet->keepcentrum && facet->tricoplanar)
                    numtricoplanars++;
            } else if (fn_1_2E7D68(facet->vertices) != qh hull_dim)
                nonsimplicial++;
        }
    }
    if (id >= 0 && qh STOPcone - 1 != id && -qh STOPpoint - 1 != id)
        size--;
    if (qh STOPcone || qh STOPpoint)
        print(fp, lbl_1_rodata_233D0);
    if (qh UPPERdelaunay)
        goodused = qh GOODvertex + qh GOODpoint + qh SPLITthresholds;
    else if (qh DELAUNAY)
        goodused = qh GOODpoint + qh GOODthreshold + qh SPLITthresholds;
    else
        goodused = qh num_good;
    nummerged = zz(0x30C) - zz(0x94) + zz(0x90);
    if (qh VORONOI) {
        if (qh UPPERdelaunay)
            print(fp, lbl_1_rodata_23418, size, qh hull_dim);
        else
            print(fp, lbl_1_rodata_23464, size, qh hull_dim);
        print(fp, lbl_1_rodata_234A0, qh ATinfinity ? lbl_1_rodata_234C4 : lbl_1_rodata_234D8,
              numvertices);
        if (numdel)
            print(fp, lbl_1_rodata_234DC, numdel);
        if (numcoplanars - numdel > 0)
            print(fp, lbl_1_rodata_23514, numcoplanars - numdel);
        else if (size - numvertices - numdel > 0)
            print(fp, lbl_1_rodata_2353C, size - numvertices - numdel);
        print(fp, lbl_1_rodata_2356C, goodused ? lbl_1_rodata_23590 : lbl_1_rodata_234D8,
              qh num_good);
        if (nonsimplicial)
            print(fp, lbl_1_rodata_23598, goodused ? lbl_1_rodata_23590 : lbl_1_rodata_234D8,
                  nonsimplicial);
    } else if (qh DELAUNAY) {
        if (qh UPPERdelaunay)
            print(fp, lbl_1_rodata_235CC, size, qh hull_dim);
        else
            print(fp, lbl_1_rodata_23620, size, qh hull_dim);
        print(fp, lbl_1_rodata_23664, qh ATinfinity ? lbl_1_rodata_234C4 : lbl_1_rodata_234D8,
              numvertices);
        if (numdel)
            print(fp, lbl_1_rodata_234DC, numdel);
        if (numcoplanars - numdel > 0)
            print(fp, lbl_1_rodata_23514, numcoplanars - numdel);
        else if (size - numvertices - numdel > 0)
            print(fp, lbl_1_rodata_2353C, size - numvertices - numdel);
        print(fp, lbl_1_rodata_23684, goodused ? lbl_1_rodata_23590 : lbl_1_rodata_234D8,
              qh num_good);
        if (nonsimplicial)
            print(fp, lbl_1_rodata_236A8, goodused ? lbl_1_rodata_23590 : lbl_1_rodata_234D8,
                  nonsimplicial);
    } else if (qh HALFspace) {
        print(fp, lbl_1_rodata_236DC, size, qh hull_dim);
        print(fp, lbl_1_rodata_23720, size);
        print(fp, lbl_1_rodata_2373C, numvertices);
        if (numcoplanars) {
            if (qh KEEPinside && qh KEEPcoplanar)
                s = lbl_1_rodata_23768;
            else if (qh KEEPinside)
                s = lbl_1_rodata_23780;
            else
                s = lbl_1_rodata_2378C;
            print(fp, lbl_1_rodata_23794, s, numcoplanars);
        }
        print(fp, lbl_1_rodata_237B4, qh num_facets - qh num_visible);
        if (goodused)
            print(fp, lbl_1_rodata_237DC, qh num_good);
        if (nonsimplicial)
            print(fp, lbl_1_rodata_23808, goodused ? lbl_1_rodata_23590 : lbl_1_rodata_234D8,
                  nonsimplicial);
    } else {
        print(fp, lbl_1_rodata_23840, size, qh hull_dim);
        print(fp, lbl_1_rodata_23868, numvertices);
        if (numcoplanars) {
            if (qh KEEPinside && qh KEEPcoplanar)
                s = lbl_1_rodata_23884;
            else if (qh KEEPinside)
                s = lbl_1_rodata_2389C;
            else
                s = lbl_1_rodata_238A8;
            print(fp, lbl_1_rodata_238B4, s, numcoplanars);
        }
        print(fp, lbl_1_rodata_238D0, qh num_facets - qh num_visible);
        if (goodused)
            print(fp, lbl_1_rodata_238E8, qh num_good);
        if (nonsimplicial)
            print(fp, lbl_1_rodata_23908, goodused ? lbl_1_rodata_23590 : lbl_1_rodata_234D8,
                  nonsimplicial);
    }
    if (numtricoplanars)
        print(fp, lbl_1_rodata_23934, numtricoplanars);
    print(fp, lbl_1_rodata_2395C, qh rbox_command, qh qhull_command);
    if (qh ROTATErandom != (int)0x80000000)
        print(fp, lbl_1_rodata_23978, qh ROTATErandom);
    else
        print(fp, lbl_1_rodata_23980);
    print(fp, lbl_1_rodata_23984, zz(0x2A8));  // Zprocessed
    print(fp, lbl_1_rodata_239A8, zz(0x2FC));  // Zsetplane
    if (qh DELAUNAY)
        print(fp, lbl_1_rodata_239D0, qh num_facets - qh num_visible);
    print(fp, lbl_1_rodata_239F0, zz(0x28C) + zz(0x268) + zz(0x278) + zz(0x288));
    if (nummerged) {
        print(fp, lbl_1_rodata_23A1C, zz(0x40) + zz(0x44) + zz(0xC4) + zz(0xC0) + zz(0xDC));
        print(fp, lbl_1_rodata_23A48, zz(0x48));
        print(fp, lbl_1_rodata_23A78, nummerged);
    }
    if (!qh RANDOMoutside && qh QHULLfinished) {
        cpu = qh hulltime;
        cpu /= fn_1_23737C();
        ww(0x88) = cpu;  // Wcpu
        print(fp, lbl_1_rodata_23A98, cpu);
    }
    if (qh RERUN) {
        if (!qh PREmerge && !qh MERGEexact)
            print(fp, lbl_1_rodata_23ACC, zz(0x2C0) * lbl_1_rodata_23B00 / qh build_cnt);
    } else if (qh JOGGLEmax < REALmax * lbl_1_rodata_23B08) {
        if (zz(0x2C0))  // Zretry
            print(fp, lbl_1_rodata_23B0C, zz(0x2C0), qh JOGGLEmax);
        else
            print(fp, lbl_1_rodata_23B3C, qh JOGGLEmax);
    }
    if (qh totarea != lbl_1_rodata_23B58)
        print(fp, lbl_1_rodata_23B60, zz(0x30C) ? lbl_1_rodata_23B7C : lbl_1_rodata_23B88,
              qh totarea);
    if (qh totvol != lbl_1_rodata_23B58)
        print(fp, lbl_1_rodata_23B90, zz(0x30C) ? lbl_1_rodata_23B7C : lbl_1_rodata_23B88,
              qh totvol);
    if (qh MERGING) {
        fn_1_2C1364(NULL, &outerplane, &innerplane);
        if (outerplane > lbl_1_rodata_23BAC * qh DISTround) {
            print(fp, lbl_1_rodata_23BB0,
                  qh QHULLfinished ? lbl_1_rodata_234D8 : lbl_1_rodata_23BE4, outerplane);
            ratio = outerplane / (qh ONEmerge + qh DISTround);
            if (ratio > lbl_1_rodata_23BF0 && lbl_1_rodata_23BAC * qh ONEmerge > qh MINoutside &&
                qh JOGGLEmax > REALmax * lbl_1_rodata_23B08)
                print(fp, lbl_1_rodata_23BF8, ratio);
            else
                print(fp, lbl_1_rodata_23C04);
        }
        if (innerplane < lbl_1_rodata_23C08 * qh DISTround) {
            print(fp, lbl_1_rodata_23C0C,
                  qh QHULLfinished ? lbl_1_rodata_234D8 : lbl_1_rodata_23BE4, innerplane);
            ratio = -innerplane / (qh ONEmerge + qh DISTround);
            if (ratio > lbl_1_rodata_23BF0 && qh JOGGLEmax > REALmax * lbl_1_rodata_23B08)
                print(fp, lbl_1_rodata_23BF8, ratio);
            else
                print(fp, lbl_1_rodata_23C04);
        }
    }
    print(fp, lbl_1_rodata_23C04);
}
