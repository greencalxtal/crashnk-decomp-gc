// main_rel unit .text 0x2D4D84-0x2D7198
//
// qhull (public source, qhull.org, merge.c): qh_willdelete, the vertex
// neighbour tests, vertex renaming and reduction, and qh_mergefacet with the
// helpers that retail inlines into it.

#include "rel/qhull.h"

// qhT fields the header does not name
#define QH_I(off) (*(int*)((char*)&lbl_1_bss_673E0 + (off)))
#define QH_F(off) (*(realT*)((char*)&lbl_1_bss_673E0 + (off)))
#define Q_MERGEvertices (*(boolT*)((char*)&lbl_1_bss_673E0 + 0x88))
#define Q_REPORTfreq2 QH_I(0x184)
#define Q_SKIPconvex (*(boolT*)((char*)&lbl_1_bss_673E0 + 0x1A0))
#define Q_TRInormals (*(boolT*)((char*)&lbl_1_bss_673E0 + 0x1CC))
#define Q_WIDEfacet QH_F(0x67C)
#define Q_tracevertex_id (*(unsigned*)((char*)&lbl_1_bss_673E0 + 0xA38))
#define Q_tracevertex (*(vertexT**)((char*)&lbl_1_bss_673E0 + 0xA3C))
#define Q_furthest_id QH_I(0xA78)
#define Q_max_outside QH_F(0xA88)
#define Q_max_vertex QH_F(0xA8C)
#define Q_min_vertex QH_F(0xA90)
#define Q_vertex_visit (*(unsigned*)((char*)&lbl_1_bss_673E0 + 0xAC8))
#define Q_mergereport QH_I(0xB18)

#define REALmax (*(float*)__float_max)

extern "C" {
extern int __float_max[];
unsigned int fn_1_237358(void);                                                // clock
unsigned int fn_1_23737C(void);                                                // ticks per second
int abs(int x);
void fn_1_2BB1B4(void* fp, const char* fmt, ...);                              // fprintf
void* fn_1_2BCE6C(void* facet);                                                // qh_getcentrum
double fn_1_2BD21C(void* a, void* b);                                          // qh_getangle
void fn_1_2BE5E0(pointT* point, facetT* facet, realT* dist);                   // qh_distplane
void fn_1_2D4A70(void* object, int size);                                      // qh_memfree
int fn_1_2D809C(void);                                                         // qh_merge_degenredundant
void fn_1_2D8588(facetT* facet);                                               // qh_makeridges
void* fn_1_2D9370(vertexT* vertex, setT* vertices, setT* ridges);              // qh_find_newvertex
void fn_1_2D9808(facetT* facet, facetT* delfacet);                             // qh_degen_redundant_neighbors
void fn_1_2D9C5C(facetT* facet, facetT* neighbor, mergeType type, realT* angle);
void fn_1_2DA804(vertexT* vertex);                                             // qh_removevertex
void fn_1_2DA868(facetT* facet);                                               // qh_removefacet
void fn_1_2DC610(vertexT* vertex);                                             // qh_appendvertex
void fn_1_2DC684(facetT* facet);                                               // qh_appendfacet
void fn_1_2DC700(void);                                                        // qh_vertexneighbors
setT* fn_1_2DC7CC(setT* a, setT* b);                                           // qh_vertexintersect_new
void fn_1_2DC880(setT** a, setT* b);                                           // qh_vertexintersect
void fn_1_2DD95C(facetT* facet, facetT** list);                                // qh_prependfacet
void fn_1_2E0560(ridgeT* ridge);                                               // qh_delridge
void fn_1_2E10F8(facetT* facet, boolT newmerge, boolT* waserror);              // qh_checkfacet
void fn_1_2E5868(int exitcode, facetT* facet, facetT* otherfacet);             // qh_errexit2
void fn_1_2E6EA4(setT* set);                                                   // qh_settemppush
void fn_1_2E7190(void);                                                        // qh_settemppop
void fn_1_2E7638(setT** set);                                                  // qh_settempfree
setT* fn_1_2E7AEC(int setsize);                                                // qh_settemp
int fn_1_2E7D68(setT* set);                                                    // qh_setsize
void fn_1_2E7ECC(setT* set, void* oldelem, void* newelem);                     // qh_setreplace
int fn_1_2E88E4(setT* set, void* elem);                                        // qh_setindex
int fn_1_2E894C(setT* set, void* elem);                                        // qh_setin
void fn_1_2E89E4(setT** set);                                                  // qh_setfree
void fn_1_2E8C44(setT* set, void* elem);                                       // qh_setdelsorted
void fn_1_2E8CD0(setT* set, int nth);                                          // qh_setdelnthsorted
void* fn_1_2E9074(setT* set, void* oldelem);                                   // qh_setdel
setT* fn_1_2E9104(setT* set, int extra);                                       // qh_setcopy
void fn_1_2E99B4(setT** setp, void* elem);                                     // qh_setappend
void fn_1_2E9A5C(setT** setp, int nth, void* newelem);                         // qh_setaddnth
void fn_1_2ED2CC(const char* string, facetT* facet, facetT* otherfacet, ridgeT* ridge,
                 vertexT* vertex);                                             // qh_errprint
void fn_1_2ED2D0(int exitcode, facetT* facet, ridgeT* ridge);                  // qh_errexit
extern const char lbl_1_rodata_20CC0[];
extern const char lbl_1_rodata_20D40[];
extern const char lbl_1_rodata_20D7C[];
extern const char lbl_1_rodata_20DB4[];
extern const char lbl_1_rodata_20DF8[];
extern const char lbl_1_rodata_20E44[];
extern const char lbl_1_rodata_20E50[];
extern const char lbl_1_rodata_20E98[];
extern const char lbl_1_rodata_20EDC[];
extern const char lbl_1_rodata_20EE4[];
extern const char lbl_1_rodata_20F2C[];
extern const char lbl_1_rodata_20F90[];
extern const char lbl_1_rodata_21028[];
extern const char lbl_1_rodata_21050[];

boolT fn_1_2D4F90(facetT* facet, facetT* neighbor);
boolT fn_1_2D59D4(facetT* facet);
void fn_1_2D4D94(facetT* facet, facetT* replace);
}

// qh_newvertices
static inline void newVertices(setT* vertices) {
    vertexT* vertex;
    vertexT** vertexp;
    FOREACHvertex_(vertices) {
        if (!vertex->newlist) {
            fn_1_2DA804(vertex);
            fn_1_2DC610(vertex);
        }
    }
}

// qh_mergevertex_del
static inline void mergeVertexDel(vertexT* vertex, facetT* facet2) {
    zinc_(0x200 / 4);
    fn_1_2E8C44(facet2->vertices, vertex);
    vertex->deleted = True;
    fn_1_2E99B4(&qh del_vertices, vertex);
}

// int comparator for qsort
extern "C" int fn_1_2D4D84(const void* a, const void* b) {
    return *(const int*)a - *(const int*)b;
}

// qh_willdelete
extern "C" void fn_1_2D4D94(facetT* facet, facetT* replace) {
    fn_1_2DA868(facet);
    fn_1_2DD95C(facet, &qh visible_list);
    qh num_visible++;
    facet->visible = True;
    facet->f.replace = replace;
}

// retail inlines qh_willdelete but calls the unit's other functions
#pragma auto_inline off

// qh_test_vneighbors
extern "C" int fn_1_2D4E08(void) {
    facetT* newfacet;
    facetT* neighbor;
    facetT** neighborp;
    vertexT* vertex;
    vertexT** vertexp;
    int nummerges = 0;

    if (!qh VERTEXneighbors)
        fn_1_2DC700();
    FORALLnew_facets
        newfacet->seen = False;
    FORALLnew_facets {
        newfacet->seen = True;
        newfacet->visitid = qh visit_id++;
        FOREACHneighbor_(newfacet)
            newfacet->visitid = qh visit_id;  // sic: qhull marks newfacet here
        FOREACHvertex_(newfacet->vertices) {
            FOREACHneighbor_(vertex) {
                if (neighbor->seen || neighbor->visitid == qh visit_id)
                    continue;
                if (fn_1_2D4F90(newfacet, neighbor))
                    nummerges++;
            }
        }
    }
    zadd_(0x300 / 4, nummerges);
    return nummerges > 0;
}

// qh_test_appendmerge
extern "C" boolT fn_1_2D4F90(facetT* facet, facetT* neighbor) {
    realT dist;
    realT dist2 = -REALmax;
    realT angle = -REALmax;
    boolT isconcave = False;
    boolT iscoplanar = False;
    boolT okangle = False;

    if (Q_SKIPconvex && !qh POSTmerging)
        return False;
    if ((!qh MERGEexact || qh POSTmerging) && qh cos_max < REALmax * 0.5f) {
        angle = fn_1_2BD21C(facet->normal, neighbor->normal);
        zinc_(0x1C / 4);
        if (angle > qh cos_max) {
            zinc_(0x70 / 4);
            fn_1_2D9C5C(facet, neighbor, MRGanglecoplanar, &angle);
            return True;
        }
        okangle = True;
    }
    if (!facet->center)
        facet->center = (coordT*)fn_1_2BCE6C(facet);
    zinc_(0x44 / 4);
    fn_1_2BE5E0(facet->center, neighbor, &dist);
    if (dist > qh centrum_radius)
        isconcave = True;
    else {
        if (dist > -qh centrum_radius)
            iscoplanar = True;
        if (!neighbor->center)
            neighbor->center = (coordT*)fn_1_2BCE6C(neighbor);
        zinc_(0x44 / 4);
        fn_1_2BE5E0(neighbor->center, facet, &dist2);
        if (dist2 > qh centrum_radius)
            isconcave = True;
        else if (!iscoplanar && dist2 > -qh centrum_radius)
            iscoplanar = True;
    }
    if (!isconcave && (!iscoplanar || (qh MERGEexact && !qh POSTmerging)))
        return False;
    if (!okangle && qh ANGLEmerge) {
        angle = fn_1_2BD21C(facet->normal, neighbor->normal);
        zinc_(0x1C / 4);
    }
    if (isconcave) {
        zinc_(0x60 / 4);
        if (qh ANGLEmerge)
            angle += 2.0;  // qh_ANGLEconcave + 0.5
        fn_1_2D9C5C(facet, neighbor, MRGconcave, &angle);
    } else {
        zinc_(0x74 / 4);
        fn_1_2D9C5C(facet, neighbor, MRGcoplanar, &angle);
    }
    return True;
}

// qh_copynonconvex
static inline void copyNonconvex(ridgeT* atridge) {
    facetT* facet = atridge->top;
    facetT* otherfacet = atridge->bottom;
    ridgeT* ridge;
    ridgeT** ridgep;

    FOREACHridge_(facet->ridges) {
        if (otherfacet == otherfacet_(ridge, facet) && ridge != atridge) {
            ridge->nonconvex = True;
            break;
        }
    }
}

// qh_renameridgevertex
static inline void renameRidgeVertex(ridgeT* ridge, vertexT* oldvertex, vertexT* newvertex) {
    int nth = 0;
    int oldnth;
    facetT* temp;
    vertexT* vertex;
    vertexT** vertexp;

    oldnth = fn_1_2E88E4(ridge->vertices, oldvertex);
    fn_1_2E8CD0(ridge->vertices, oldnth);
    FOREACHvertex_(ridge->vertices) {
        if (vertex == newvertex) {
            zinc_(0xB0 / 4);
            if (ridge->nonconvex)
                copyNonconvex(ridge);
            fn_1_2E0560(ridge);
            return;
        }
        if (vertex->id < newvertex->id)
            break;
        nth++;
    }
    fn_1_2E9A5C(&ridge->vertices, nth, newvertex);
    if (abs(oldnth - nth) % 2) {
        temp = ridge->top;
        ridge->top = ridge->bottom;
        ridge->bottom = temp;
    }
}

// qh_maydropneighbor
static inline void mayDropNeighbor(facetT* facet) {
    ridgeT* ridge;
    ridgeT** ridgep;
    realT angledegen = 5.0f;  // qh_ANGLEdegen
    facetT* neighbor;
    facetT** neighborp;

    qh visit_id++;
    FOREACHridge_(facet->ridges) {
        ridge->top->visitid = qh visit_id;
        ridge->bottom->visitid = qh visit_id;
    }
    FOREACHneighbor_(facet) {
        if (neighbor->visitid != qh visit_id) {
            zinc_(0x114 / 4);
            fn_1_2E9074(facet->neighbors, neighbor);
            neighborp--;
            fn_1_2E9074(neighbor->neighbors, facet);
            if (fn_1_2E7D68(neighbor->neighbors) < qh hull_dim) {
                zinc_(0x110 / 4);
                fn_1_2D9C5C(neighbor, neighbor, MRGdegen, &angledegen);
            }
        }
    }
    if (fn_1_2E7D68(facet->neighbors) < qh hull_dim) {
        zinc_(0x110 / 4);
        fn_1_2D9C5C(facet, facet, MRGdegen, &angledegen);
    }
}

// qh_renamevertex
extern "C" void fn_1_2D5280(vertexT* oldvertex, vertexT* newvertex, setT* ridges, facetT* oldfacet,
                            facetT* neighborA) {
    facetT* neighbor;
    facetT** neighborp;
    ridgeT* ridge;
    ridgeT** ridgep;
    boolT istrace = False;

    if (qh IStracing >= 2 || oldvertex->id == Q_tracevertex_id || newvertex->id == Q_tracevertex_id)
        istrace = True;
    FOREACHridge_(ridges)
        renameRidgeVertex(ridge, oldvertex, newvertex);
    if (!oldfacet) {
        zinc_(0x2B4 / 4);
        if (istrace)
            fn_1_2BB1B4(qh ferr, lbl_1_rodata_20D40, oldvertex->id, newvertex->id);
        FOREACHneighbor_(oldvertex) {
            mayDropNeighbor(neighbor);
            fn_1_2E8C44(neighbor->vertices, oldvertex);
            if (fn_1_2D59D4(neighbor))
                neighborp--;
        }
        if (!oldvertex->deleted) {
            oldvertex->deleted = True;
            fn_1_2E99B4(&qh del_vertices, oldvertex);
        }
    } else if (fn_1_2E7D68(oldvertex->neighbors) == 2) {
        zinc_(0x2BC / 4);
        if (istrace)
            fn_1_2BB1B4(qh ferr, lbl_1_rodata_20D7C, oldvertex->id, newvertex->id, oldfacet->id);
        FOREACHneighbor_(oldvertex)
            fn_1_2E8C44(neighbor->vertices, oldvertex);
        oldvertex->deleted = True;
        fn_1_2E99B4(&qh del_vertices, oldvertex);
    } else {
        zinc_(0x2B8 / 4);
        if (istrace || qh IStracing)
            fn_1_2BB1B4(qh ferr, lbl_1_rodata_20DB4, oldvertex->id, newvertex->id, oldfacet->id,
                        neighborA->id);
        fn_1_2E8C44(oldfacet->vertices, oldvertex);
        fn_1_2E9074(oldvertex->neighbors, oldfacet);
        fn_1_2D59D4(neighborA);
    }
}

// qh_vertexridges_facet
static inline void vertexRidgesFacet(vertexT* vertex, facetT* facet, setT** ridges) {
    ridgeT* ridge;
    ridgeT** ridgep;
    facetT* neighbor;

    FOREACHridge_(facet->ridges) {
        neighbor = otherfacet_(ridge, facet);
        if (neighbor->visitid == qh visit_id && fn_1_2E894C(ridge->vertices, vertex))
            fn_1_2E99B4(ridges, ridge);
    }
    facet->visitid = qh visit_id - 1;
}

// qh_rename_sharedvertex
extern "C" vertexT* fn_1_2D5770(vertexT* vertex, facetT* facet) {
    facetT* neighbor;
    facetT** neighborp;
    facetT* neighborA = NULL;
    setT* vertices;
    setT* ridges;
    vertexT* newvertex;

    if (fn_1_2E7D68(vertex->neighbors) == 2) {
        neighborA = (facetT*)vertex->neighbors->e[0];
        if (neighborA == facet)
            neighborA = (facetT*)vertex->neighbors->e[1];
    } else if (qh hull_dim == 3) {
        return NULL;
    } else {
        qh visit_id++;
        FOREACHneighbor_(facet)
            neighbor->visitid = qh visit_id;
        FOREACHneighbor_(vertex) {
            if (neighbor->visitid == qh visit_id) {
                if (neighborA)
                    return NULL;
                neighborA = neighbor;
            }
        }
        if (!neighborA) {
            fn_1_2BB1B4(qh ferr, lbl_1_rodata_20DF8, vertex->id, facet->id);
            fn_1_2ED2CC(lbl_1_rodata_20E44, facet, NULL, NULL, vertex);
            fn_1_2ED2D0(qh_ERRqhull, NULL, NULL);
        }
    }
    ridges = fn_1_2E7AEC(qh TEMPsize);
    neighborA->visitid = ++qh visit_id;
    vertexRidgesFacet(vertex, facet, &ridges);
    zinc_(0x1A0 / 4);
    vertices = fn_1_2DC7CC(facet->vertices, neighborA->vertices);
    fn_1_2E9074(vertices, vertex);
    fn_1_2E6EA4(vertices);
    newvertex = (vertexT*)fn_1_2D9370(vertex, vertices, ridges);
    if (newvertex)
        fn_1_2D5280(vertex, newvertex, ridges, facet, neighborA);
    fn_1_2E7638(&vertices);
    fn_1_2E7638(&ridges);
    return newvertex;
}

// qh_remove_extravertices
extern "C" boolT fn_1_2D59D4(facetT* facet) {
    ridgeT* ridge;
    ridgeT** ridgep;
    vertexT* vertex;
    vertexT** vertexp;
    boolT foundrem = False;

    FOREACHvertex_(facet->vertices)
        vertex->seen = False;
    FOREACHridge_(facet->ridges) {
        FOREACHvertex_(ridge->vertices)
            vertex->seen = True;
    }
    FOREACHvertex_(facet->vertices) {
        if (!vertex->seen) {
            foundrem = True;
            zinc_(0x2AC / 4);
            fn_1_2E8C44(facet->vertices, vertex);
            fn_1_2E9074(vertex->neighbors, facet);
            if (!fn_1_2E7D68(vertex->neighbors)) {
                vertex->deleted = True;
                fn_1_2E99B4(&qh del_vertices, vertex);
                zinc_(0x2B0 / 4);
            }
            vertexp--;
        }
    }
    return foundrem;
}

// qh_neighbor_intersections
static inline setT* neighborIntersections(vertexT* vertex) {
    facetT* neighbor;
    facetT** neighborp;
    facetT* neighborA;
    facetT* neighborB;
    setT* intersect;
    int neighbor_i;
    int neighbor_n;

    FOREACHneighbor_(vertex) {
        if (neighbor->simplicial)
            return NULL;
    }
    neighborA = (facetT*)vertex->neighbors->e[0];
    neighborB = (facetT*)vertex->neighbors->e[1];
    zinc_(0x1A0 / 4);
    if (!neighborA)
        return NULL;
    if (!neighborB)
        intersect = fn_1_2E9104(neighborA->vertices, 0);
    else
        intersect = fn_1_2DC7CC(neighborA->vertices, neighborB->vertices);
    fn_1_2E6EA4(intersect);
    fn_1_2E8C44(intersect, vertex);
    if (vertex->neighbors) {
        for (neighbor_i = 0, neighbor = (facetT*)vertex->neighbors->e[0],
            neighbor_n = fn_1_2E7D68(vertex->neighbors);
             neighbor_i < neighbor_n; neighbor = (facetT*)vertex->neighbors->e[++neighbor_i]) {
            if (neighbor_i >= 2) {
                zinc_(0x1A0 / 4);
                fn_1_2DC880(&intersect, neighbor->vertices);
                if (!intersect->e[0]) {
                    zinc_(0x198 / 4);
                    fn_1_2E7638(&intersect);
                    return NULL;
                }
            }
        }
    }
    return intersect;
}

// qh_vertexridges
static inline setT* vertexRidges(vertexT* vertex) {
    facetT* neighbor;
    facetT** neighborp;
    setT* ridges = fn_1_2E7AEC(qh TEMPsize);
    int size;

    qh visit_id++;
    FOREACHneighbor_(vertex)
        neighbor->visitid = qh visit_id;
    FOREACHneighbor_(vertex) {
        if (*neighborp)
            vertexRidgesFacet(vertex, neighbor, &ridges);
    }
    if (qh PRINTstatistics || qh IStracing) {
        size = fn_1_2E7D68(ridges);
        zinc_(0x344 / 4);
        zadd_(0x348 / 4, size);
        zmax_(0x34C / 4, size);
    }
    return ridges;
}

// qh_redundant_vertex
extern "C" vertexT* fn_1_2D5B38(vertexT* vertex) {
    vertexT* newvertex = NULL;
    setT* vertices;
    setT* ridges;

    if ((vertices = neighborIntersections(vertex))) {
        ridges = vertexRidges(vertex);
        if ((newvertex = (vertexT*)fn_1_2D9370(vertex, vertices, ridges)))
            fn_1_2D5280(vertex, newvertex, ridges, NULL, NULL);
        fn_1_2E7638(&ridges);
        fn_1_2E7638(&vertices);
    }
    return newvertex;
}

// qh_reducevertices
extern "C" int fn_1_2D5E3C(void) {
    boolT degenredun = False;
    facetT* newfacet;
    vertexT* vertex;
    vertexT** vertexp;

    if (qh hull_dim == 2)
        return False;
    if (fn_1_2D809C())
        degenredun = True;
LABELrestart:
    FORALLnew_facets {
        if (newfacet->newmerge) {
            if (!Q_MERGEvertices)
                newfacet->newmerge = False;
            fn_1_2D59D4(newfacet);
        }
    }
    if (!Q_MERGEvertices)
        return False;
    FORALLnew_facets {
        if (newfacet->newmerge) {
            newfacet->newmerge = False;
            FOREACHvertex_(newfacet->vertices) {
                if (vertex->delridge) {
                    if (fn_1_2D5770(vertex, newfacet))
                        vertexp--;
                }
            }
        }
    }
    FORALLvertex_(qh newvertex_list) {
        if (vertex->delridge && !vertex->deleted) {
            vertex->delridge = False;
            if (qh hull_dim >= 4 && fn_1_2D5B38(vertex)) {
                if (fn_1_2D809C()) {
                    degenredun = True;
                    goto LABELrestart;
                }
            }
        }
    }
    return degenredun;
}

// qh_mergesimplex
extern "C" void fn_1_2D5FE8(facetT* facet1, facetT* facet2, boolT mergeapex) {
    vertexT* vertex;
    vertexT** vertexp;
    vertexT* apex;
    ridgeT* ridge;
    ridgeT** ridgep;
    boolT issubset = False;
    int vertex_i = -1;
    int vertex_n;
    facetT* neighbor;
    facetT** neighborp;
    facetT* otherfacet;

    if (mergeapex) {
        if (!facet2->newfacet)
            newVertices(facet2->vertices);
        apex = (vertexT*)facet1->vertices->e[0];
        if ((vertexT*)facet2->vertices->e[0] != apex)
            fn_1_2E9A5C(&facet2->vertices, 0, apex);
        else
            issubset = True;
    } else {
        zinc_(0x1FC / 4);
        FOREACHvertex_(facet1->vertices)
            vertex->seen = False;
        FOREACHridge_(facet1->ridges) {
            if (otherfacet_(ridge, facet1) == facet2) {
                FOREACHvertex_(ridge->vertices) {
                    vertex->seen = True;
                    vertex->delridge = True;
                }
                break;
            }
        }
        FOREACHvertex_(facet1->vertices) {
            if (!vertex->seen)
                break;
        }
        apex = vertex;
        if (facet2->vertices) {
            for (vertex_i = 0, vertex = (vertexT*)facet2->vertices->e[0],
                vertex_n = fn_1_2E7D68(facet2->vertices);
                 vertex_i < vertex_n; vertex = (vertexT*)facet2->vertices->e[++vertex_i]) {
                if (vertex->id < apex->id)
                    break;
                else if (vertex->id == apex->id) {
                    issubset = True;
                    break;
                }
            }
        }
        if (!issubset)
            fn_1_2E9A5C(&facet2->vertices, vertex_i, apex);
        if (!facet2->newfacet) {
            newVertices(facet2->vertices);
        } else if (!apex->newlist) {
            fn_1_2DA804(apex);
            fn_1_2DC610(apex);
        }
    }
    FOREACHvertex_(facet1->vertices) {
        if (vertex == apex && !issubset) {
            fn_1_2E7ECC(vertex->neighbors, facet1, facet2);
        } else {
            fn_1_2E9074(vertex->neighbors, facet1);
            if (!vertex->neighbors->e[1])
                mergeVertexDel(vertex, facet2);
        }
    }
    qh visit_id++;
    FOREACHneighbor_(facet2)
        neighbor->visitid = qh visit_id;
    FOREACHridge_(facet1->ridges) {
        otherfacet = otherfacet_(ridge, facet1);
        if (otherfacet == facet2) {
            fn_1_2E9074(facet2->ridges, ridge);
            fn_1_2E89E4(&ridge->vertices);
            fn_1_2D4A70(ridge, sizeof(ridgeT));
            fn_1_2E9074(facet2->neighbors, facet1);
        } else {
            fn_1_2E99B4(&facet2->ridges, ridge);
            if (otherfacet->visitid != qh visit_id) {
                fn_1_2E99B4(&facet2->neighbors, otherfacet);
                fn_1_2E7ECC(otherfacet->neighbors, facet1, facet2);
                otherfacet->visitid = qh visit_id;
            } else {
                if (otherfacet->simplicial)
                    fn_1_2D8588(otherfacet);
                if ((facetT*)otherfacet->neighbors->e[0] != facet1) {
                    fn_1_2E9074(otherfacet->neighbors, facet1);
                } else {
                    fn_1_2E9074(otherfacet->neighbors, facet2);
                    fn_1_2E7ECC(otherfacet->neighbors, facet1, facet2);
                }
            }
            if (ridge->top == facet1)
                ridge->top = facet2;
            else
                ridge->bottom = facet2;
        }
    }
    facet1->ridges->e[0] = NULL;
}

// qh_mergefacet2d
extern "C" void fn_1_2D6494(facetT* facet1, facetT* facet2) {
    vertexT* vertex1A = (vertexT*)facet1->vertices->e[0];
    vertexT* vertex1B = (vertexT*)facet1->vertices->e[1];
    vertexT* vertex2A = (vertexT*)facet2->vertices->e[0];
    vertexT* vertex2B = (vertexT*)facet2->vertices->e[1];
    facetT* neighbor1A = (facetT*)facet1->neighbors->e[0];
    facetT* neighbor1B = (facetT*)facet1->neighbors->e[1];
    facetT* neighbor2A = (facetT*)facet2->neighbors->e[0];
    facetT* neighbor2B = (facetT*)facet2->neighbors->e[1];
    vertexT *vertexA, *vertexB;
    facetT *neighborA, *neighborB;

    if (vertex1A == vertex2A) {
        vertexA = vertex1B;
        vertexB = vertex2B;
        neighborA = neighbor2A;
        neighborB = neighbor1A;
    } else if (vertex1A == vertex2B) {
        vertexA = vertex1B;
        vertexB = vertex2A;
        neighborA = neighbor2B;
        neighborB = neighbor1A;
    } else if (vertex1B == vertex2A) {
        vertexA = vertex1A;
        vertexB = vertex2B;
        neighborA = neighbor2A;
        neighborB = neighbor1B;
    } else {
        vertexA = vertex1A;
        vertexB = vertex2A;
        neighborA = neighbor2B;
        neighborB = neighbor1B;
    }
    if (vertexA->id > vertexB->id) {
        facet2->vertices->e[0] = vertexA;
        facet2->vertices->e[1] = vertexB;
        if (vertexB == vertex2A)
            facet2->toporient = !facet2->toporient;
        facet2->neighbors->e[0] = neighborA;
        facet2->neighbors->e[1] = neighborB;
    } else {
        facet2->vertices->e[0] = vertexB;
        facet2->vertices->e[1] = vertexA;
        if (vertexB == vertex2B)
            facet2->toporient = !facet2->toporient;
        facet2->neighbors->e[0] = neighborB;
        facet2->neighbors->e[1] = neighborA;
    }
    fn_1_2D8588(neighborB);
    fn_1_2E7ECC(neighborB->neighbors, facet1, facet2);
}

// qh_updatetested
static inline void updateTested(facetT* facet1, facetT* facet2) {
    ridgeT* ridge;
    ridgeT** ridgep;
    int size;

    facet2->tested = False;
    FOREACHridge_(facet1->ridges)
        ridge->tested = False;
    if (!facet2->center)
        return;
    size = fn_1_2E7D68(facet2->vertices);
    if (!facet2->keepcentrum) {
        if (size > qh hull_dim + 5) {  // qh_MAXnewcentrum
            facet2->keepcentrum = True;
            zinc_(0x368 / 4);
        }
    } else if (size <= qh hull_dim + 5) {
        if (size == qh hull_dim || qh POSTmerging)
            facet2->keepcentrum = False;
    }
    if (!facet2->keepcentrum) {
        fn_1_2D4A70(facet2->center, qh normal_size);
        facet2->center = NULL;
        FOREACHridge_(facet2->ridges)
            ridge->tested = False;
    }
}

// qh_tracemerging (no wall-clock time in retail)
static inline void traceMerging(void) {
    realT cpu;
    int total;

    Q_mergereport = zzval_(0x30C / 4);
    cpu = fn_1_237358();
    cpu /= fn_1_23737C();
    total = zzval_(0x30C / 4) - zzval_(0x94 / 4) + zzval_(0x90 / 4);
    fn_1_2BB1B4(qh ferr, lbl_1_rodata_20CC0, cpu, total, qh num_facets - qh num_visible,
                qh num_vertices - fn_1_2E7D68(qh del_vertices));
}

// qh_mergeneighbors
static inline void mergeNeighbors(facetT* facet1, facetT* facet2) {
    facetT* neighbor;
    facetT** neighborp;

    qh visit_id++;
    FOREACHneighbor_(facet2)
        neighbor->visitid = qh visit_id;
    FOREACHneighbor_(facet1) {
        if (neighbor->visitid == qh visit_id) {
            if (neighbor->simplicial)
                fn_1_2D8588(neighbor);
            if ((facetT*)neighbor->neighbors->e[0] != facet1) {
                fn_1_2E9074(neighbor->neighbors, facet1);
            } else {
                fn_1_2E9074(neighbor->neighbors, facet2);
                fn_1_2E7ECC(neighbor->neighbors, facet1, facet2);
            }
        } else if (neighbor != facet2) {
            fn_1_2E99B4(&facet2->neighbors, neighbor);
            fn_1_2E7ECC(neighbor->neighbors, facet1, facet2);
        }
    }
    fn_1_2E9074(facet1->neighbors, facet2);
    fn_1_2E9074(facet2->neighbors, facet1);
}

// qh_mergevertices
static inline void mergeVertices(setT* vertices1, setT** vertices2) {
    int newsize = fn_1_2E7D68(vertices1) + fn_1_2E7D68(*vertices2) - qh hull_dim + 1;
    setT* mergedvertices;
    vertexT* vertex;
    vertexT** vertexp;
    vertexT** vertex2 = (vertexT**)&(*vertices2)->e[0];

    mergedvertices = fn_1_2E7AEC(newsize);
    FOREACHvertex_(vertices1) {
        if (!*vertex2 || vertex->id > (*vertex2)->id) {
            fn_1_2E99B4(&mergedvertices, vertex);
        } else {
            while (*vertex2 && (*vertex2)->id > vertex->id)
                fn_1_2E99B4(&mergedvertices, *vertex2++);
            if (!*vertex2 || (*vertex2)->id < vertex->id)
                fn_1_2E99B4(&mergedvertices, vertex);
            else
                fn_1_2E99B4(&mergedvertices, *vertex2++);
        }
    }
    while (*vertex2)
        fn_1_2E99B4(&mergedvertices, *vertex2++);
    if (newsize < fn_1_2E7D68(mergedvertices)) {
        fn_1_2BB1B4(qh ferr, lbl_1_rodata_20E50);
        fn_1_2ED2D0(qh_ERRqhull, NULL, NULL);
    }
    fn_1_2E89E4(vertices2);
    *vertices2 = mergedvertices;
    fn_1_2E7190();
}

// qh_mergeridges
static inline void mergeRidges(facetT* facet1, facetT* facet2) {
    ridgeT* ridge;
    ridgeT** ridgep;
    vertexT* vertex;
    vertexT** vertexp;

    FOREACHridge_(facet2->ridges) {
        if (ridge->top == facet1 || ridge->bottom == facet1) {
            FOREACHvertex_(ridge->vertices)
                vertex->delridge = True;
            fn_1_2E0560(ridge);
            ridgep--;
        }
    }
    FOREACHridge_(facet1->ridges) {
        if (ridge->top == facet1)
            ridge->top = facet2;
        else
            ridge->bottom = facet2;
        fn_1_2E99B4(&facet2->ridges, ridge);
    }
}

// qh_mergevertex_neighbors
static inline void mergeVertexNeighbors(facetT* facet1, facetT* facet2) {
    vertexT* vertex;
    vertexT** vertexp;

    if (Q_tracevertex) {
        fn_1_2BB1B4(qh ferr, lbl_1_rodata_20E98, facet1->id, facet2->id, Q_furthest_id,
                    Q_tracevertex->neighbors->e[0]);
        fn_1_2ED2CC(lbl_1_rodata_20EDC, NULL, NULL, NULL, Q_tracevertex);
    }
    FOREACHvertex_(facet1->vertices) {
        if (vertex->visitid != Q_vertex_visit) {
            fn_1_2E7ECC(vertex->neighbors, facet1, facet2);
        } else {
            fn_1_2E9074(vertex->neighbors, facet1);
            if (!vertex->neighbors->e[1])
                mergeVertexDel(vertex, facet2);
        }
    }
    if (Q_tracevertex)
        fn_1_2ED2CC(lbl_1_rodata_20EDC, NULL, NULL, NULL, Q_tracevertex);
}

// qh_mergefacet
extern "C" void fn_1_2D6608(facetT* facet1, facetT* facet2, realT* mindist, realT* maxdist,
                            boolT mergeapex) {
    vertexT* vertex;
    vertexT** vertexp;
    int nummerge;
    boolT waserror;

    if (facet1->tricoplanar || facet2->tricoplanar) {
        if (!Q_TRInormals) {
            fn_1_2BB1B4(qh ferr, lbl_1_rodata_20EE4);
            fn_1_2E5868(qh_ERRqhull, facet1, facet2);
        }
        if (facet2->tricoplanar) {
            facet2->tricoplanar = False;
            facet2->keepcentrum = False;
        }
    }
    zinc_(0x30C / 4);
    if (Q_REPORTfreq2 && qh POSTmerging) {
        if (zzval_(0x30C / 4) > Q_mergereport + Q_REPORTfreq2)
            traceMerging();
    }
    if (facet1 == facet2 || facet1->visible || facet2->visible) {
        fn_1_2BB1B4(qh ferr, lbl_1_rodata_20F2C, facet1->id, facet2->id);
        fn_1_2E5868(qh_ERRqhull, facet1, facet2);
    }
    if (qh num_facets - qh num_visible <= qh hull_dim + 1) {
        fn_1_2BB1B4(qh ferr, lbl_1_rodata_20F90, qh hull_dim + 1);
        if (qh hull_dim >= 5 && !qh MERGEexact)
            fn_1_2BB1B4(qh ferr, lbl_1_rodata_21028);
        fn_1_2ED2D0(1, NULL, NULL);  // qh_ERRinput
    }
    if (!qh VERTEXneighbors)
        fn_1_2DC700();
    fn_1_2D8588(facet1);
    fn_1_2D8588(facet2);
    if (qh IStracing >= 4)
        fn_1_2ED2CC(lbl_1_rodata_21050, facet1, facet2, NULL, NULL);
    if (mindist) {
        if (Q_max_outside < *maxdist)
            Q_max_outside = *maxdist;
        if (Q_max_vertex < *maxdist)
            Q_max_vertex = *maxdist;
        if (facet2->maxoutside < *maxdist)
            facet2->maxoutside = *maxdist;
        if (Q_min_vertex > *mindist)
            Q_min_vertex = *mindist;
        if (!facet2->keepcentrum && (*maxdist > Q_WIDEfacet || *mindist < -Q_WIDEfacet)) {
            facet2->keepcentrum = True;
            zinc_(0x364 / 4);
        }
    }
    nummerge = facet1->nummerge + facet2->nummerge + 1;
    if (nummerge >= 511)  // qh_MAXnummerge
        facet2->nummerge = 511;
    else
        facet2->nummerge = nummerge;
    facet2->newmerge = True;
    facet2->dupridge = False;
    updateTested(facet1, facet2);
    if (qh hull_dim > 2 && fn_1_2E7D68(facet1->vertices) == qh hull_dim) {
        fn_1_2D5FE8(facet1, facet2, mergeapex);
    } else {
        Q_vertex_visit++;
        FOREACHvertex_(facet2->vertices)
            vertex->visitid = Q_vertex_visit;
        if (qh hull_dim == 2) {
            fn_1_2D6494(facet1, facet2);
        } else {
            mergeNeighbors(facet1, facet2);
            mergeVertices(facet1->vertices, &facet2->vertices);
        }
        mergeRidges(facet1, facet2);
        mergeVertexNeighbors(facet1, facet2);
        if (!facet2->newfacet)
            newVertices(facet2->vertices);
    }
    if (!mergeapex)
        fn_1_2D9808(facet2, facet1);
    if (facet2->coplanar || !facet2->newfacet) {
        zinc_(0x1E8 / 4);
    } else if (!facet1->newfacet && facet2->newfacet) {
        zinc_(0x1D8 / 4);
    } else {
        zinc_(0x1EC / 4);
    }
    fn_1_2D4D94(facet1, facet2);
    fn_1_2DA868(facet2);
    fn_1_2DC684(facet2);
    facet2->newfacet = True;
    facet2->tested = False;
    waserror = False;
    if (qh CHECKfrequently || qh IStracing >= 4) {
        fn_1_2E10F8(facet2, True, &waserror);
        if (waserror)
            fn_1_2ED2D0(qh_ERRqhull, NULL, NULL);
    }
}
