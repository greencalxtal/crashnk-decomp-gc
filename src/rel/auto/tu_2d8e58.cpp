// main_rel unit .text 0x2D8E58-0x2D9C5C
//
// qhull (public source, qhull.org) merge.c: qh_flippedmerges,
// qh_findbestneighbor, qh_find_newvertex, qh_degen_redundant_neighbors, the
// three qsort comparators and qh_checkzero.

#include "rel/qhull.h"

extern "C" {
extern const char lbl_1_rodata_211EC[];
extern int __float_max[];  // REALmax

int fn_1_2BB1B4(void* fp, const char* fmt, ...);                               // fprintf
realT fn_1_2BCD1C(facetT* facet, facetT* neighbor, realT* mindist, realT* maxdist);  // qh_getdistance
coordT* fn_1_2BCE6C(facetT* facet);                                            // qh_getcentrum
void fn_1_2BE5E0(pointT* point, facetT* facet, realT* dist);                   // qh_distplane
void fn_1_2D4A70(void* object, int size);                                      // qh_memfree
void fn_1_2D6608(facetT* facet1, facetT* facet2, realT* mindist, realT* maxdist, boolT mergeapex);  // qh_mergefacet
int fn_1_2D809C(void);                                                         // qh_merge_degenredundant
void fn_1_2D9C5C(facetT* facet, facetT* neighbor, mergeType mergetype, realT* angle);  // qh_appendmergeset
facetT* fn_1_2D9064(facetT* facet, realT* distp, realT* mindistp, realT* maxdistp);
int fn_1_2D9980(const void* p1, const void* p2);
int fn_1_2DBB4C(int hashsize, setT* set, int size, int firstindex, void* skipelem);  // qh_gethash
int fn_1_2DDD5C(int newsize);                                                  // qh_newhashtable
void fn_1_2E6EA4(setT* set);                                                   // qh_settemppush
setT* fn_1_2E7190(void);                                                       // qh_settemppop
void fn_1_2E7638(setT** set);                                                  // qh_settempfree
setT* fn_1_2E7AEC(int setsize);                                                // qh_settemp
int fn_1_2E7D68(setT* set);                                                    // qh_setsize
int fn_1_2E894C(setT* set, void* elem);                                        // qh_setin
void fn_1_2E89E4(void* setp);                                                  // qh_setfree
int fn_1_2E8AF0(setT* setA, void* skipelemA, setT* setB, void* skipelemB);     // qh_setequal_except
void* fn_1_2E8E74(setT* set, int nth);                                         // qh_setdelnth
void fn_1_2E99B4(setT** setp, void* elem);                                     // qh_setappend
void fn_1_2ED2D0(int exitcode, facetT* facet, ridgeT* ridge);                  // qh_errexit
void fn_8007B464(void* base, unsigned long n, unsigned long size, int (*cmp)(const void*, const void*));  // qsort
}

#define FORALLfacet_(list) \
    if (list) \
        for (facet = (list); facet && facet->next; facet = facet->next)

#define qh_BESTcentrum 20
#define qh_BESTcentrum2 2
#define qh_BESTnonconvex 15

// qh_flippedmerges
extern "C" void fn_1_2D8E58(facetT* facetlist, boolT* wasmerge) {
    facetT *facet, *neighbor, *facet1;
    realT dist, mindist, maxdist;
    mergeT *merge, **mergep;
    setT* othermerges;
    int nummerge = 0;

    FORALLfacet_(facetlist) {
        if (facet->flipped && !facet->visible)
            fn_1_2D9C5C(facet, facet, MRGflip, NULL);
    }
    othermerges = fn_1_2E7190();
    qh facet_mergeset = fn_1_2E7AEC(qh TEMPsize);
    fn_1_2E6EA4(othermerges);
    FOREACHsetelement_(mergeT, othermerges, merge) {
        facet1 = merge->facet1;
        if (merge->type != MRGflip || facet1->visible)
            continue;
        if (qh TRACEmerge - 1 == zzval_(Ztotmerge))
            qhmem.IStracing = qh IStracing = qh TRACElevel;
        neighbor = fn_1_2D9064(facet1, &dist, &mindist, &maxdist);
        fn_1_2D6608(facet1, neighbor, &mindist, &maxdist, False);
        nummerge++;
        if (qh PRINTstatistics) {
            zinc_(Zflipped);
            qhstat stats[Wflippedtot].r += dist;
            if (qhstat stats[Wflippedmax].r < dist)
                qhstat stats[Wflippedmax].r = dist;
        }
        fn_1_2D809C();
    }
    FOREACHsetelement_(mergeT, othermerges, merge) {
        if (merge->facet1->visible || merge->facet2->visible)
            fn_1_2D4A70(merge, sizeof(mergeT));
        else
            fn_1_2E99B4(&qh facet_mergeset, merge);
    }
    fn_1_2E7638(&othermerges);
    if (nummerge)
        *wasmerge = True;
}

// qh_findbest_test
static inline void findbest_test(boolT testcentrum, facetT* facet, facetT* neighbor,
                                 facetT** bestfacet, realT* distp, realT* mindistp, realT* maxdistp) {
    realT dist, mindist, maxdist;

    if (testcentrum) {
        zinc_(Zbestdist);
        fn_1_2BE5E0(facet->center, neighbor, &dist);
        dist *= qh hull_dim;
        if (dist < 0) {
            maxdist = 0;
            mindist = dist;
            dist = -dist;
        } else
            maxdist = dist;  // mindist stays unset, as in qhull
    } else
        dist = fn_1_2BCD1C(facet, neighbor, &mindist, &maxdist);
    if (dist < *distp) {
        *bestfacet = neighbor;
        *mindistp = mindist;
        *maxdistp = maxdist;
        *distp = dist;
    }
}

// qh_findbestneighbor
extern "C" facetT* fn_1_2D9064(facetT* facet, realT* distp, realT* mindistp, realT* maxdistp) {
    facetT *neighbor, **neighborp, *bestfacet = NULL;
    ridgeT *ridge, **ridgep;
    boolT testcentrum = False;
    int size = fn_1_2E7D68(facet->vertices);

    *distp = *(realT*)__float_max;
    if (size > qh_BESTcentrum2 * qh hull_dim + qh_BESTcentrum) {
        testcentrum = True;
        zinc_(Zbestcentrum);
        if (!facet->center)
            facet->center = fn_1_2BCE6C(facet);
    }
    if (size > qh hull_dim + qh_BESTnonconvex) {
        FOREACHridge_(facet->ridges) {
            if (ridge->nonconvex) {
                neighbor = otherfacet_(ridge, facet);
                findbest_test(testcentrum, facet, neighbor, &bestfacet, distp, mindistp, maxdistp);
            }
        }
    }
    if (!bestfacet) {
        FOREACHneighbor_(facet)
            findbest_test(testcentrum, facet, neighbor, &bestfacet, distp, mindistp, maxdistp);
    }
    if (!bestfacet) {
        fn_1_2BB1B4(qh ferr, lbl_1_rodata_211EC, facet->id);
        fn_1_2ED2D0(qh_ERRqhull, facet, NULL);
    }
    if (testcentrum)
        fn_1_2BCD1C(facet, bestfacet, mindistp, maxdistp);
    return bestfacet;
}

// qh_hashridge
static inline void hashridge(setT* hashtable, int hashsize, ridgeT* ridge, vertexT* oldvertex) {
    int hash;
    ridgeT* ridgeA;

    hash = fn_1_2DBB4C(hashsize, ridge->vertices, qh hull_dim - 1, 0, oldvertex);
    while (True) {
        if (!(ridgeA = (ridgeT*)hashtable->e[hash])) {
            hashtable->e[hash] = ridge;
            break;
        }
        if (ridgeA == ridge)
            break;
        if (++hash == hashsize)
            hash = 0;
    }
}

// qh_hashridge_find
static inline ridgeT* hashridge_find(setT* hashtable, int hashsize, ridgeT* ridge,
                                     vertexT* vertex, vertexT* oldvertex) {
    int hash;
    ridgeT* ridgeA;

    zinc_(Zhashridge);
    hash = fn_1_2DBB4C(hashsize, ridge->vertices, qh hull_dim - 1, 0, vertex);
    while ((ridgeA = (ridgeT*)hashtable->e[hash])) {
        if (ridgeA != ridge) {
            zinc_(Zhashridgetest);
            if (fn_1_2E8AF0(ridge->vertices, vertex, ridgeA->vertices, oldvertex))
                return ridgeA;
        }
        if (++hash == hashsize)
            hash = 0;
    }
    return NULL;
}

// qh_vertexridges_facet
static inline void vertexridges_facet(vertexT* vertex, facetT* facet, setT** ridges) {
    ridgeT *ridge, **ridgep;
    facetT* neighbor;

    FOREACHridge_(facet->ridges) {
        neighbor = otherfacet_(ridge, facet);
        if (neighbor->visitid == qh visit_id && fn_1_2E894C(ridge->vertices, vertex))
            fn_1_2E99B4(ridges, ridge);
    }
    facet->visitid = qh visit_id - 1;
}

// qh_vertexridges
static inline setT* vertexridges(vertexT* vertex) {
    facetT *neighbor, **neighborp;
    setT* ridges = fn_1_2E7AEC(qh TEMPsize);
    int size;

    qh visit_id++;
    FOREACHneighbor_(vertex)
        neighbor->visitid = qh visit_id;
    FOREACHneighbor_(vertex) {
        if (*neighborp)
            vertexridges_facet(vertex, neighbor, &ridges);
    }
    if (qh PRINTstatistics || qh IStracing) {
        size = fn_1_2E7D68(ridges);
        zinc_(Zvertexridge);
        zadd_(Zvertexridgetot, size);
        zmax_(Zvertexridgemax, size);
    }
    return ridges;
}

// qh_find_newvertex
extern "C" vertexT* fn_1_2D9370(vertexT* oldvertex, setT* vertices, setT* ridges) {
    vertexT *vertex, **vertexp;
    setT* newridges;
    ridgeT *ridge, **ridgep;
    int size, hashsize;

    FOREACHvertex_(vertices)
        vertex->visitid = 0;
    FOREACHridge_(ridges) {
        FOREACHvertex_(ridge->vertices)
            vertex->visitid++;
    }
    FOREACHvertex_(vertices) {
        if (!vertex->visitid) {
            fn_1_2E8E74(vertices, SETindex_(vertices, vertex));
            vertexp--;
        }
    }
    qh vertex_visit += fn_1_2E7D68(ridges);
    if (!fn_1_2E7D68(vertices))
        return NULL;
    fn_8007B464(SETaddr_(vertices, vertexT), fn_1_2E7D68(vertices), sizeof(vertexT*), fn_1_2D9980);
    if (qh PRINTstatistics) {
        size = fn_1_2E7D68(vertices);
        zinc_(Zintersect);
        zadd_(Zintersecttot, size);
        zmax_(Zintersectmax, size);
    }
    hashsize = fn_1_2DDD5C(fn_1_2E7D68(ridges));
    FOREACHridge_(ridges)
        hashridge(qh hash_table, hashsize, ridge, oldvertex);
    FOREACHvertex_(vertices) {
        newridges = vertexridges(vertex);
        FOREACHridge_(newridges) {
            if (hashridge_find(qh hash_table, hashsize, ridge, vertex, oldvertex)) {
                zinc_(Zdupridge);
                break;
            }
        }
        fn_1_2E7638(&newridges);
        if (!ridge)
            break;
    }
    if (!vertex)
        zinc_(Zfindfail);
    fn_1_2E89E4(&qh hash_table);
    return vertex;
}

// qh_degen_redundant_neighbors
extern "C" void fn_1_2D9808(facetT* facet, facetT* delfacet) {
    vertexT *vertex, **vertexp;
    facetT *neighbor, **neighborp;

    if (fn_1_2E7D68(facet->neighbors) < qh hull_dim)
        fn_1_2D9C5C(facet, facet, MRGdegen, NULL);
    if (!delfacet)
        delfacet = facet;
    qh vertex_visit++;
    FOREACHvertex_(facet->vertices)
        vertex->visitid = qh vertex_visit;
    FOREACHneighbor_(delfacet) {
        if (neighbor == facet)
            continue;
        FOREACHvertex_(neighbor->vertices) {
            if (vertex->visitid != qh vertex_visit)
                break;
        }
        if (!vertex)
            fn_1_2D9C5C(neighbor, facet, MRGredundant, NULL);
    }
    FOREACHneighbor_(delfacet) {
        if (neighbor == facet)
            continue;
        if (fn_1_2E7D68(neighbor->neighbors) < qh hull_dim)
            fn_1_2D9C5C(neighbor, neighbor, MRGdegen, NULL);
    }
}

// qh_comparevisit
extern "C" int fn_1_2D9980(const void* p1, const void* p2) {
    vertexT *a = *((vertexT**)p1), *b = *((vertexT**)p2);
    return (a->visitid - b->visitid);
}

// qh_comparemerge
extern "C" int fn_1_2D9998(const void* p1, const void* p2) {
    mergeT *a = *((mergeT**)p1), *b = *((mergeT**)p2);
    return (a->type - b->type);
}

// qh_compareangle
extern "C" int fn_1_2D99B0(const void* p1, const void* p2) {
    mergeT *a = *((mergeT**)p1), *b = *((mergeT**)p2);
    return ((a->angle > b->angle) ? 1 : -1);
}

// qh_checkzero
extern "C" boolT fn_1_2D99D8(boolT testall) {
    facetT *facet, *neighbor, **neighborp;
    facetT *horizon, *facetlist;
    int neighbor_i;
    vertexT *vertex, **vertexp;
    realT dist;

    if (testall)
        facetlist = qh facet_list;
    else {
        facetlist = qh newfacet_list;
        FORALLfacet_(facetlist) {
            horizon = SETfirstt_(facet->neighbors, facetT);
            if (!horizon->simplicial)
                goto LABELproblem;
            if (facet->flipped || facet->dupridge || !facet->normal)
                goto LABELproblem;
        }
        if (qh MERGEexact && qh ZEROall_ok)
            return True;
    }
    FORALLfacet_(facetlist) {
        qh vertex_visit++;
        neighbor_i = 0;
        horizon = NULL;
        FOREACHneighbor_(facet) {
            if (!neighbor_i && !testall) {
                horizon = neighbor;
                neighbor_i++;
                continue;
            }
            vertex = (vertexT*)facet->vertices->e[neighbor_i++];
            vertex->visitid = qh vertex_visit;
            zinc_(Zdistzero);
            fn_1_2BE5E0(vertex->point, neighbor, &dist);
            if (dist >= -qh DISTround) {
                qh ZEROall_ok = False;
                if (!qh MERGEexact || testall || dist > qh DISTround)
                    goto LABELnonconvex;
            }
        }
        if (!testall) {
            FOREACHvertex_(horizon->vertices) {
                if (vertex->visitid != qh vertex_visit) {
                    zinc_(Zdistzero);
                    fn_1_2BE5E0(vertex->point, facet, &dist);
                    if (dist >= -qh DISTround) {
                        qh ZEROall_ok = False;
                        if (!qh MERGEexact || dist > qh DISTround)
                            goto LABELnonconvex;
                    }
                    break;
                }
            }
        }
    }
    return True;
LABELproblem:
    qh ZEROall_ok = False;
    return False;
LABELnonconvex:
    return False;
}
