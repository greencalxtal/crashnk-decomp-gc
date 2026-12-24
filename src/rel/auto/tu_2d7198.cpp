// main_rel unit .text 0x2D7198-0x2D809C
//
// qhull (public source, qhull.org) merge.c: qh_mergecycle_ridges,
// qh_mergecycle_neighbors, qh_mergecycle_all, qh_mergecycle and
// qh_merge_nonconvex (with their inlined helpers).

#include "rel/qhull.h"

extern "C" {
extern const char lbl_1_rodata_20CC0[];
extern const char lbl_1_rodata_21058[];
extern const char lbl_1_rodata_21094[];
extern const char lbl_1_rodata_210BC[];

unsigned int fn_1_237358(void);                                                // clock
unsigned int fn_1_23737C(void);                                                // ticks per second
int fn_1_2BB1B4(void* fp, const char* fmt, ...);                               // fprintf
void fn_1_2D4A70(void* object, int size);                                      // qh_memfree
void fn_1_2D6608(facetT* facet1, facetT* facet2, realT* mindist, realT* maxdist, boolT mergeapex);  // qh_mergefacet
void fn_1_2D7198(facetT* samecycle, facetT* newfacet);
void fn_1_2D7480(facetT* samecycle, facetT* newfacet);
void fn_1_2D78E0(facetT* samecycle, facetT* newfacet);
void fn_1_2D8588(facetT* facet);                                               // qh_makeridges
facetT* fn_1_2D9064(facetT* facet, realT* distp, realT* mindistp, realT* maxdistp);  // qh_findbestneighbor
void fn_1_2DA804(vertexT* vertex);                                             // qh_removevertex
void fn_1_2DA868(facetT* facet);                                               // qh_removefacet
ridgeT* fn_1_2DA9B0(void);                                                     // qh_newridge
void fn_1_2DC610(vertexT* vertex);                                             // qh_appendvertex
void fn_1_2DC684(facetT* facet);                                               // qh_appendfacet
void fn_1_2DC700(void);                                                        // qh_vertexneighbors
void fn_1_2DD95C(facetT* facet, facetT** facetlist);                           // qh_prependfacet
void fn_1_2DFA44(facetT* facet);                                               // qh_infiniteloop
void fn_1_2E10F8(facetT* facet, boolT newmerge, boolT* waserror);              // qh_checkfacet
void fn_1_2E6D44(setT* set, int size);                                         // qh_settruncate
void fn_1_2E6EA4(setT* set);                                                   // qh_settemppush
void fn_1_2E7638(setT** set);                                                  // qh_settempfree
setT* fn_1_2E7AEC(int setsize);                                                // qh_settemp
int fn_1_2E7D68(setT* set);                                                    // qh_setsize
void fn_1_2E7ECC(setT* set, void* oldelem, void* newelem);                     // qh_setreplace
setT* fn_1_2E8110(setT* set, int size, int nth, int prepend);                  // qh_setnew_delnthsorted
void fn_1_2E89E4(void* setp);                                                  // qh_setfree
void fn_1_2E8C44(setT* set, void* elem);                                       // qh_setdelsorted
void* fn_1_2E9074(setT* set, void* oldelem);                                   // qh_setdel
void fn_1_2E924C(setT* set);                                                   // qh_setcompact
void fn_1_2E99B4(setT** setp, void* elem);                                     // qh_setappend
void fn_1_2E9A5C(setT** setp, int nth, void* newelem);                         // qh_setaddnth
void fn_1_2ED2D0(int exitcode, facetT* facet, ridgeT* ridge);                  // qh_errexit
}

#define FORALLsame_cycle_(cycle) \
    for (same = (cycle)->f.samecycle; same; same = (same == (cycle) ? NULL : same->f.samecycle))

#define qh_MAXnummerge 511
#define qh_MAXnewcentrum 5

// qh_mergecycle_ridges
extern "C" void fn_1_2D7198(facetT* samecycle, facetT* newfacet) {
    facetT *same, *neighbor = NULL, **neighborp;
    unsigned int samevisitid;
    ridgeT *ridge, **ridgep;
    boolT toporient;
    void** freelistp;
    int neighbor_i, neighbor_n;

    samevisitid = qh visit_id - 1;
    FOREACHridge_(newfacet->ridges) {
        neighbor = otherfacet_(ridge, newfacet);
        if (neighbor->visitid == samevisitid)
            SETref_(ridge) = NULL;
    }
    fn_1_2E924C(newfacet->ridges);
    FORALLsame_cycle_(samecycle) {
        FOREACHridge_(same->ridges) {
            if (ridge->top == same) {
                ridge->top = newfacet;
                neighbor = ridge->bottom;
            } else if (ridge->bottom == same) {
                ridge->bottom = newfacet;
                neighbor = ridge->top;
            } else if (ridge->top == newfacet || ridge->bottom == newfacet) {
                fn_1_2E99B4(&newfacet->ridges, ridge);
                continue;
            } else {
                fn_1_2BB1B4(qh ferr, lbl_1_rodata_21058, ridge->id);
                fn_1_2ED2D0(qh_ERRqhull, NULL, ridge);
            }
            if (neighbor == newfacet) {
                fn_1_2E89E4(&ridge->vertices);
                qh_memfree_(ridge, sizeof(ridgeT), freelistp);
            } else if (neighbor->visitid == samevisitid) {
                fn_1_2E9074(neighbor->ridges, ridge);
                fn_1_2E89E4(&ridge->vertices);
                qh_memfree_(ridge, sizeof(ridgeT), freelistp);
            } else {
                fn_1_2E99B4(&newfacet->ridges, ridge);
            }
        }
        if (same->ridges)
            fn_1_2E6D44(same->ridges, 0);
        if (!same->simplicial)
            continue;
        if ((neighbor = NULL), same->neighbors) {
            neighbor = (facetT*)same->neighbors->e[0];
            neighbor_i = 0;
            neighbor_n = fn_1_2E7D68(same->neighbors);
            for (; neighbor_i < neighbor_n;
                 neighbor = (facetT*)same->neighbors->e[++neighbor_i]) {
                if (neighbor->visitid != samevisitid && neighbor->simplicial) {
                    ridge = fn_1_2DA9B0();
                    ridge->vertices = fn_1_2E8110(same->vertices, qh hull_dim, neighbor_i, 0);
                    toporient = same->toporient ^ (neighbor_i & 0x1);
                    if (toporient) {
                        ridge->top = newfacet;
                        ridge->bottom = neighbor;
                    } else {
                        ridge->top = neighbor;
                        ridge->bottom = newfacet;
                    }
                    fn_1_2E99B4(&newfacet->ridges, ridge);
                    fn_1_2E99B4(&neighbor->ridges, ridge);
                }
            }
        }
    }
}

// qh_mergecycle_neighbors
extern "C" void fn_1_2D7480(facetT* samecycle, facetT* newfacet) {
    facetT *same, *neighbor, **neighborp;
    unsigned int samevisitid;
    ridgeT *ridge, **ridgep;

    samevisitid = ++qh visit_id;
    FORALLsame_cycle_(samecycle) {
        if (same->visitid == samevisitid || same->visible)
            fn_1_2DFA44(samecycle);
        same->visitid = samevisitid;
    }
    newfacet->visitid = ++qh visit_id;
    FOREACHneighbor_(newfacet) {
        if (neighbor->visitid == samevisitid)
            SETref_(neighbor) = NULL;
        else
            neighbor->visitid = qh visit_id;
    }
    fn_1_2E924C(newfacet->neighbors);
    FORALLsame_cycle_(samecycle) {
        FOREACHneighbor_(same) {
            if (neighbor->visitid == samevisitid)
                continue;
            if (neighbor->simplicial) {
                if (neighbor->visitid != qh visit_id) {
                    fn_1_2E99B4(&newfacet->neighbors, neighbor);
                    fn_1_2E7ECC(neighbor->neighbors, same, newfacet);
                    neighbor->visitid = qh visit_id;
                    FOREACHridge_(neighbor->ridges) {
                        if (ridge->top == same) {
                            ridge->top = newfacet;
                            break;
                        } else if (ridge->bottom == same) {
                            ridge->bottom = newfacet;
                            break;
                        }
                    }
                } else {
                    fn_1_2D8588(neighbor);
                    fn_1_2E9074(neighbor->neighbors, same);
                }
            } else {
                fn_1_2E9074(neighbor->neighbors, same);
                if (neighbor->visitid != qh visit_id) {
                    fn_1_2E99B4(&neighbor->neighbors, newfacet);
                    fn_1_2E99B4(&newfacet->neighbors, neighbor);
                    neighbor->visitid = qh visit_id;
                }
            }
        }
    }
}

// qh_mergecycle_all
extern "C" void fn_1_2D769C(facetT* facetlist, boolT* wasmerge) {
    facetT *facet, *same, *prev, *horizon;
    facetT *nextfacet, *nextsame;
    vertexT *apex, *vertex, **vertexp;
    int cycles = 0, facets, nummerge;

    for (facet = facetlist; facet && (nextfacet = facet->next); facet = nextfacet) {
        if (facet->normal)
            continue;
        if (!facet->mergehorizon) {
            fn_1_2BB1B4(qh ferr, lbl_1_rodata_21094, facet->id);
            fn_1_2ED2D0(qh_ERRqhull, facet, NULL);
        }
        horizon = SETfirstt_(facet->neighbors, facetT);
        if (facet->f.samecycle == facet) {
            zinc_(Zonehorizon);
            apex = SETfirstt_(facet->vertices, vertexT);
            FOREACHvertex_(facet->vertices) {
                if (vertex != apex)
                    vertex->delridge = True;
            }
            horizon->f.newcycle = NULL;
            fn_1_2D6608(facet, horizon, NULL, NULL, True);
        } else {
            facets = 0;
            prev = facet;
            for (same = facet->f.samecycle; same; same = (same == facet ? NULL : nextsame)) {
                nextsame = same->f.samecycle;
                if (same->cycledone || same->visible)
                    fn_1_2DFA44(same);
                same->cycledone = True;
                if (same->normal) {
                    prev->f.samecycle = same->f.samecycle;
                    same->f.samecycle = NULL;
                } else {
                    prev = same;
                    facets++;
                }
            }
            while (nextfacet && nextfacet->cycledone)
                nextfacet = nextfacet->next;
            horizon->f.newcycle = NULL;
            fn_1_2D78E0(facet, horizon);
            nummerge = horizon->nummerge + facets;
            if (nummerge > qh_MAXnummerge)
                horizon->nummerge = qh_MAXnummerge;
            else
                horizon->nummerge = nummerge;
            zinc_(Zcyclehorizon);
            zadd_(Zcyclefacettot, facets);
            zmax_(Zcyclefacetmax, facets);
        }
        cycles++;
    }
    if (cycles)
        *wasmerge = True;
}

// qh_basevertices
static inline setT* basevertices(facetT* samecycle) {
    facetT* same;
    vertexT *apex, *vertex, **vertexp;
    setT* vertices = fn_1_2E7AEC(qh TEMPsize);

    apex = SETfirstt_(samecycle->vertices, vertexT);
    apex->visitid = ++qh vertex_visit;
    FORALLsame_cycle_(samecycle) {
        if (same->mergeridge)
            continue;
        FOREACHvertex_(same->vertices) {
            if (vertex->visitid != qh vertex_visit) {
                fn_1_2E99B4(&vertices, vertex);
                vertex->visitid = qh vertex_visit;
                vertex->seen = False;
            }
        }
    }
    return vertices;
}

// qh_mergecycle_vneighbors
static inline void mergecycle_vneighbors(facetT* samecycle, facetT* newfacet) {
    facetT *neighbor, **neighborp;
    unsigned int mergeid;
    vertexT *vertex, **vertexp, *apex;
    setT* vertices;

    mergeid = qh visit_id - 1;
    newfacet->visitid = mergeid;
    vertices = basevertices(samecycle);
    apex = SETfirstt_(samecycle->vertices, vertexT);
    fn_1_2E99B4(&vertices, apex);
    FOREACHvertex_(vertices) {
        vertex->delridge = True;
        FOREACHneighbor_(vertex) {
            if (neighbor->visitid == mergeid)
                SETref_(neighbor) = NULL;
        }
        fn_1_2E924C(vertex->neighbors);
        fn_1_2E99B4(&vertex->neighbors, newfacet);
        if (!vertex->neighbors->e[1]) {
            zinc_(Zcyclevertex);
            fn_1_2E8C44(newfacet->vertices, vertex);
            vertex->deleted = True;
            fn_1_2E99B4(&qh del_vertices, vertex);
        }
    }
    fn_1_2E7638(&vertices);
}

// qh_newvertices
static inline void newvertices(setT* vertices) {
    vertexT *vertex, **vertexp;

    FOREACHvertex_(vertices) {
        if (!vertex->newlist) {
            fn_1_2DA804(vertex);
            fn_1_2DC610(vertex);
        }
    }
}

// qh_mergecycle_facets
static inline void mergecycle_facets(facetT* samecycle, facetT* newfacet) {
    facetT *same, *next;

    fn_1_2DA868(newfacet);
    fn_1_2DC684(newfacet);
    newfacet->newfacet = True;
    newfacet->simplicial = False;
    newfacet->newmerge = True;
    for (same = samecycle->f.samecycle; same; same = (same == samecycle ? NULL : next)) {
        next = same->f.samecycle;
        // qh_willdelete
        fn_1_2DA868(same);
        fn_1_2DD95C(same, &qh visible_list);
        qh num_visible++;
        same->visible = True;
        same->f.replace = newfacet;
    }
    if (newfacet->center && fn_1_2E7D68(newfacet->vertices) <= qh hull_dim + qh_MAXnewcentrum) {
        fn_1_2D4A70(newfacet->center, qh normal_size);
        newfacet->center = NULL;
    }
}

// qh_tracemerging
static inline void tracemerging(void) {
    realT cpu;
    int total;

    qh mergereport = zzval_(Ztotmerge);
    cpu = fn_1_237358();
    cpu /= fn_1_23737C();
    total = zzval_(Ztotmerge) - zzval_(Zcyclehorizon) + zzval_(Zcyclefacettot);
    fn_1_2BB1B4(qh ferr, lbl_1_rodata_20CC0, cpu, total, qh num_facets - qh num_visible,
                qh num_vertices - fn_1_2E7D68(qh del_vertices));
}

// qh_tracemerge
static inline void tracemerge(facetT* newfacet) {
    boolT waserror = False;

    if (qh CHECKfrequently || qh IStracing >= 4)
        fn_1_2E10F8(newfacet, True, &waserror);
    if (waserror)
        fn_1_2ED2D0(qh_ERRqhull, NULL, NULL);
}

// qh_mergecycle
extern "C" void fn_1_2D78E0(facetT* samecycle, facetT* newfacet) {
    vertexT* apex;

    if (newfacet->tricoplanar) {
        if (!qh TRInormals) {
            fn_1_2BB1B4(qh ferr, lbl_1_rodata_210BC);
            fn_1_2ED2D0(qh_ERRqhull, newfacet, NULL);
        }
        newfacet->tricoplanar = False;
        newfacet->keepcentrum = False;
    }
    if (!qh VERTEXneighbors)
        fn_1_2DC700();
    zinc_(Ztotmerge);
    if (qh REPORTfreq2 && qh POSTmerging) {
        if (zzval_(Ztotmerge) > qh mergereport + qh REPORTfreq2)
            tracemerging();
    }
    apex = SETfirstt_(samecycle->vertices, vertexT);
    fn_1_2D8588(newfacet);
    fn_1_2D7480(samecycle, newfacet);
    fn_1_2D7198(samecycle, newfacet);
    mergecycle_vneighbors(samecycle, newfacet);
    if (SETfirstt_(newfacet->vertices, vertexT) != apex)
        fn_1_2E9A5C(&newfacet->vertices, 0, apex);
    if (!newfacet->newfacet)
        newvertices(newfacet->vertices);
    mergecycle_facets(samecycle, newfacet);
    tracemerge(newfacet);
}

// qh_merge_nonconvex
extern "C" void fn_1_2D7E14(facetT* facet1, facetT* facet2, mergeType mergetype) {
    facetT *bestfacet, *bestneighbor, *neighbor;
    realT dist, dist2, mindist, mindist2, maxdist, maxdist2;

    if (qh TRACEmerge - 1 == zzval_(Ztotmerge))
        qhmem.IStracing = qh IStracing = qh TRACElevel;
    if (!facet1->newfacet) {
        bestfacet = facet2;
        facet2 = facet1;
        facet1 = bestfacet;
    } else
        bestfacet = facet1;
    bestneighbor = fn_1_2D9064(bestfacet, &dist, &mindist, &maxdist);
    neighbor = fn_1_2D9064(facet2, &dist2, &mindist2, &maxdist2);
    if (dist < dist2) {
        fn_1_2D6608(bestfacet, bestneighbor, &mindist, &maxdist, False);
    } else if (qh AVOIDold && !facet2->newfacet &&
               ((mindist >= -qh MAXcoplanar && maxdist <= qh max_outside) || dist * 1.5 < dist2)) {
        zinc_(Zavoidold);
        qhstat stats[Wavoidoldtot].r += dist;
        if (qhstat stats[Wavoidoldmax].r < dist)
            qhstat stats[Wavoidoldmax].r = dist;
        fn_1_2D6608(bestfacet, bestneighbor, &mindist, &maxdist, False);
    } else {
        fn_1_2D6608(facet2, neighbor, &mindist2, &maxdist2, False);
        dist = dist2;
    }
    if (qh PRINTstatistics) {
        if (mergetype == MRGanglecoplanar) {
            zinc_(Zacoplanar);
            qhstat stats[Wacoplanartot].r += dist;
            if (qhstat stats[Wacoplanarmax].r < dist)
                qhstat stats[Wacoplanarmax].r = dist;
        } else if (mergetype == MRGconcave) {
            zinc_(Zconcave);
            qhstat stats[Wconcavetot].r += dist;
            if (qhstat stats[Wconcavemax].r < dist)
                qhstat stats[Wconcavemax].r = dist;
        } else {
            zinc_(Zcoplanar);
            qhstat stats[Wcoplanartot].r += dist;
            if (qhstat stats[Wcoplanarmax].r < dist)
                qhstat stats[Wcoplanarmax].r = dist;
        }
    }
}
