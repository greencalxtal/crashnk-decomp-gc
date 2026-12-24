// main_rel unit .text 0x2DB88C-0x2DC610
//
// qhull (public source, qhull.org), poly.c: qh_makenewfacet, qh_gethash,
// qh_facetintersect, qh_deletevisible, qh_delfacet, qh_checkflipped,
// qh_attachnewfacets.

#include "rel/qhull.h"

extern "C" {
extern const float lbl_1_rodata_2138C;   // 0.0f
extern const char lbl_1_rodata_213DC[];
extern const char lbl_1_rodata_21568[];
extern const char lbl_1_rodata_215B8[];
extern const double lbl_1_rodata_21618;  // 0.0
extern const char lbl_1_rodata_21620[];

void* memset(void*, int, unsigned long);
int fn_1_2BB1B4(void* fp, const char* fmt, ...);                    // fprintf
void fn_1_2BE5E0(pointT* point, facetT* facet, realT* dist);        // qh_distplane
void fn_1_2D4A70(void* object, int size);                           // qh_memfree
void* fn_1_2D4B38(int insize);                                      // qh_memalloc
void fn_1_2DBF9C(facetT* facet);                                    // qh_delfacet
void fn_1_2E0500(vertexT* vertex);                                  // qh_delvertex
void fn_1_2E4294(const char* reason);                               // qh_precision
void fn_1_2E5868(int exitcode, facetT* facet, facetT* otherfacet);  // qh_errexit2
void fn_1_2E6D44(setT* set, int size);                              // qh_settruncate
int fn_1_2E7D68(setT* set);                                         // qh_setsize
void fn_1_2E7ECC(setT* set, void* oldelem, void* newelem);          // qh_setreplace
setT* fn_1_2E8110(setT* set, int size, int nth, int prepend);       // qh_setnew_delnthsorted
setT* fn_1_2E84CC(int size);                                        // qh_setnew
int fn_1_2E8A80(setT* setA, int skipA, setT* setB, int skipB);      // qh_setequal_skip
void fn_1_2E89E4(setT** setp);                                      // qh_setfree
void* fn_1_2E8E74(setT* set, int nth);                              // qh_setdelnth
void* fn_1_2E9074(setT* set, void* oldelem);                        // qh_setdel
void fn_1_2E99B4(setT** setp, void* elem);                          // qh_setappend
void fn_1_2ED2D0(int exitcode, facetT* facet, ridgeT* ridge);       // qh_errexit
}

// Retail inlined these; their out-of-line copies are in tu_2d9c5c.cpp
// (removevertex, removefacet), tu_2daa98.cpp (newfacet) and right after this
// unit (appendvertex fn_1_2DC610, appendfacet fn_1_2DC684).
static inline void removevertex(vertexT* vertex) {
    vertexT* next = vertex->next;
    vertexT* previous = vertex->previous;

    if (vertex == qh newvertex_list)
        qh newvertex_list = next;
    if (previous) {
        previous->next = next;
        next->previous = previous;
    } else {  // 1st vertex in qh vertex_list
        qh vertex_list = vertex->next;
        qh vertex_list->previous = NULL;
    }
    qh num_vertices--;
}

static inline void removefacet(facetT* facet) {
    facetT* next = facet->next;
    facetT* previous = facet->previous;

    if (facet == qh newfacet_list)
        qh newfacet_list = next;
    if (facet == qh facet_next)
        qh facet_next = next;
    if (facet == qh visible_list)
        qh visible_list = next;
    if (previous) {
        previous->next = next;
        next->previous = previous;
    } else {  // 1st facet in qh facet_list
        qh facet_list = next;
        qh facet_list->previous = NULL;
    }
    qh num_facets--;
}

static inline void appendvertex(vertexT* vertex) {
    vertexT* tail = qh vertex_tail;

    if (tail == qh newvertex_list)
        qh newvertex_list = vertex;
    vertex->newlist = True;
    vertex->previous = tail->previous;
    vertex->next = tail;
    if (tail->previous)
        tail->previous->next = vertex;
    else
        qh vertex_list = vertex;
    tail->previous = vertex;
    qh num_vertices++;
}

static inline void appendfacet(facetT* facet) {
    facetT* tail = qh facet_tail;

    if (tail == qh newfacet_list)
        qh newfacet_list = facet;
    if (tail == qh facet_next)
        qh facet_next = facet;
    facet->previous = tail->previous;
    facet->next = tail;
    if (tail->previous)
        tail->previous->next = facet;
    else
        qh facet_list = facet;
    tail->previous = facet;
    qh num_facets++;
}

static inline facetT* newfacet_(void) {
    facetT* facet;
    void** freelistp;

    qh_memalloc_(sizeof(facetT), freelistp, facet, facetT);
    memset((char*)facet, 0, sizeof(facetT));
    if (qh facet_id == qh tracefacet_id)
        qh tracefacet = facet;
    facet->id = qh facet_id++;
    facet->neighbors = fn_1_2E84CC(qh hull_dim);
    facet->furthestdist = lbl_1_rodata_2138C;
    if (qh FORCEoutput && qh APPROXhull)
        facet->maxoutside = qh MINoutside;
    else
        facet->maxoutside = qh DISTround;
    facet->simplicial = True;
    facet->good = True;
    facet->newfacet = True;
    return facet;
}

// qh_makenewfacet
extern "C" facetT* fn_1_2DB88C(setT* vertices, boolT toporient, facetT* horizon) {
    facetT* newfacet;
    vertexT* vertex;
    vertexT** vertexp;

    FOREACHvertex_(vertices) {
        if (!vertex->newlist) {
            removevertex(vertex);
            appendvertex(vertex);
        }
    }
    newfacet = newfacet_();
    newfacet->vertices = vertices;
    newfacet->toporient = toporient;
    if (horizon)
        fn_1_2E99B4(&(newfacet->neighbors), horizon);
    appendfacet(newfacet);
    return newfacet;
}

// qh_gethash
extern "C" unsigned fn_1_2DBB4C(int hashsize, setT* set, int size, int firstindex, void* skipelem) {
    void** elemp = SETelemaddr_(set, firstindex, void);
    ptr_intT hash = 0, elem;
    int i;

    switch (size - firstindex) {
    case 1:
        hash = (ptr_intT)(*elemp) - (ptr_intT)skipelem;
        break;
    case 2:
        hash = (ptr_intT)(*elemp) + (ptr_intT)elemp[1] - (ptr_intT)skipelem;
        break;
    case 3:
        hash = (ptr_intT)(*elemp) + (ptr_intT)elemp[1] + (ptr_intT)elemp[2] - (ptr_intT)skipelem;
        break;
    case 4:
        hash = (ptr_intT)(*elemp) + (ptr_intT)elemp[1] + (ptr_intT)elemp[2] + (ptr_intT)elemp[3]
            - (ptr_intT)skipelem;
        break;
    case 5:
        hash = (ptr_intT)(*elemp) + (ptr_intT)elemp[1] + (ptr_intT)elemp[2] + (ptr_intT)elemp[3]
            + (ptr_intT)elemp[4] - (ptr_intT)skipelem;
        break;
    case 6:
        hash = (ptr_intT)(*elemp) + (ptr_intT)elemp[1] + (ptr_intT)elemp[2] + (ptr_intT)elemp[3]
            + (ptr_intT)elemp[4] + (ptr_intT)elemp[5] - (ptr_intT)skipelem;
        break;
    default:
        hash = 0;
        i = 3;
        do {  // this is about 10% in 10-d
            if ((elem = (ptr_intT)*elemp++) != (ptr_intT)skipelem) {
                hash ^= (elem << i) + (elem >> (32 - i));
                i += 3;
                if (i >= 32)
                    i -= 32;
            }
        } while (*elemp);
        break;
    }
    hash %= (ptr_intT)hashsize;
    return hash;
}

// qh_facetintersect
extern "C" setT* fn_1_2DBCAC(facetT* facetA, facetT* facetB, int* skipA, int* skipB, int prepend) {
    setT* intersect;
    int dim = qh hull_dim, i, j;
    facetT** neighborsA;
    facetT** neighborsB;

    neighborsA = SETaddr_(facetA->neighbors, facetT);
    neighborsB = SETaddr_(facetB->neighbors, facetT);
    i = j = 0;
    if (facetB == *neighborsA++)
        *skipA = 0;
    else if (facetB == *neighborsA++)
        *skipA = 1;
    else if (facetB == *neighborsA++)
        *skipA = 2;
    else {
        for (i = 3; i < dim; i++) {
            if (facetB == *neighborsA++) {
                *skipA = i;
                break;
            }
        }
    }
    if (facetA == *neighborsB++)
        *skipB = 0;
    else if (facetA == *neighborsB++)
        *skipB = 1;
    else if (facetA == *neighborsB++)
        *skipB = 2;
    else {
        for (j = 3; j < dim; j++) {
            if (facetA == *neighborsB++) {
                *skipB = j;
                break;
            }
        }
    }
    if (i >= dim || j >= dim) {
        fn_1_2BB1B4(qh ferr, lbl_1_rodata_21568, facetA->id, facetB->id);
        fn_1_2E5868(qh_ERRqhull, facetA, facetB);
    }
    intersect = fn_1_2E8110(facetA->vertices, qh hull_dim, *skipA, prepend);
    return intersect;
}

// qh_deletevisible
extern "C" void fn_1_2DBE54(void) {
    facetT* visible;
    facetT* nextfacet;
    vertexT* vertex;
    vertexT** vertexp;
    int numvisible = 0, numdel = fn_1_2E7D68(qh del_vertices);

    for (visible = qh visible_list; visible && visible->visible; visible = nextfacet) {  // deleting current
        nextfacet = visible->next;
        numvisible++;
        fn_1_2DBF9C(visible);
    }
    if (numvisible != qh num_visible) {
        fn_1_2BB1B4(qh ferr, lbl_1_rodata_215B8, qh num_visible, numvisible);
        fn_1_2ED2D0(qh_ERRqhull, NULL, NULL);
    }
    qh num_visible = 0;
    zadd_(Zvisfacettot, numvisible);
    zmax_(Zvisfacetmax, numvisible);
    zadd_(Zdelvertextot, numdel);
    zmax_(Zdelvertexmax, numdel);
    FOREACHvertex_(qh del_vertices)
        fn_1_2E0500(vertex);
    fn_1_2E6D44(qh del_vertices, 0);
}

// qh_delfacet
extern "C" void fn_1_2DBF9C(facetT* facet) {
    void** freelistp;

    if (facet == qh tracefacet)
        qh tracefacet = NULL;
    if (facet == qh GOODclosest)
        qh GOODclosest = NULL;
    removefacet(facet);
    if (!facet->tricoplanar || facet->keepcentrum) {
        qh_memfree_(facet->normal, qh normal_size, freelistp);
        if (qh CENTERtype == qh_ASvoronoi) {
            qh_memfree_(facet->center, qh center_size, freelistp);
        } else {  // AScentrum
            qh_memfree_(facet->center, qh normal_size, freelistp);
        }
    }
    fn_1_2E89E4(&(facet->neighbors));
    if (facet->ridges)
        fn_1_2E89E4(&(facet->ridges));
    fn_1_2E89E4(&(facet->vertices));
    if (facet->outsideset)
        fn_1_2E89E4(&(facet->outsideset));
    if (facet->coplanarset)
        fn_1_2E89E4(&(facet->coplanarset));
    qh_memfree_(facet, sizeof(facetT), freelistp);
}

// qh_checkflipped
extern "C" boolT fn_1_2DC21C(facetT* facet, realT* distp, boolT allerror) {
    realT dist;

    if (facet->flipped && !distp)
        return False;
    zinc_(Zdistcheck);
    fn_1_2BE5E0(qh interior_point, facet, &dist);
    if (distp)
        *distp = dist;
    if ((allerror && dist > -qh DISTround) || (!allerror && dist >= lbl_1_rodata_21618)) {
        facet->flipped = True;
        zinc_(Zflippedfacets);
        fn_1_2E4294(lbl_1_rodata_213DC);
        return False;
    }
    return True;
}

// qh_attachnewfacets
extern "C" void fn_1_2DC334(void) {
    facetT* newfacet = NULL;
    facetT* neighbor;
    facetT** neighborp;
    facetT* horizon;
    facetT* visible;
    ridgeT* ridge;
    ridgeT** ridgep;

    qh NEWfacets = True;
    qh visit_id++;
    FORALLvisible_facets {
        visible->visitid = qh visit_id;
        if (visible->ridges) {
            FOREACHridge_(visible->ridges) {
                neighbor = otherfacet_(ridge, visible);
                if (neighbor->visitid == qh visit_id || (!neighbor->visible && neighbor->simplicial)) {
                    if (!neighbor->visible)  // delete ridge for simplicial horizon
                        fn_1_2E9074(neighbor->ridges, ridge);
                    fn_1_2E89E4(&(ridge->vertices));  // delete on 2nd visit
                    fn_1_2D4A70(ridge, sizeof(ridgeT));
                }
            }
            SETfirst_(visible->ridges) = NULL;
        }
        SETfirst_(visible->neighbors) = NULL;
    }
    FORALLnew_facets {
        horizon = SETfirstt_(newfacet->neighbors, facetT);
        if (horizon->simplicial) {
            visible = NULL;
            FOREACHneighbor_(horizon) {  // may have more than one horizon ridge
                if (neighbor->visible) {
                    if (visible) {
                        if (fn_1_2E8A80(newfacet->vertices, 0, horizon->vertices,
                                        SETindex_(horizon->neighbors, neighbor))) {
                            visible = neighbor;
                            break;
                        }
                    } else
                        visible = neighbor;
                }
            }
            if (visible) {
                visible->f.replace = newfacet;
                fn_1_2E7ECC(horizon->neighbors, visible, newfacet);
            } else {
                fn_1_2BB1B4(qh ferr, lbl_1_rodata_21620, horizon->id, newfacet->id);
                fn_1_2E5868(qh_ERRqhull, horizon, newfacet);
            }
        } else {  // non-simplicial, with a ridge for newfacet
            FOREACHneighbor_(horizon) {  // may hold for many new facets
                if (neighbor->visible) {
                    neighbor->f.replace = newfacet;
                    fn_1_2E8E74(horizon->neighbors, SETindex_(horizon->neighbors, neighbor));
                    neighborp--;  // repeat
                }
            }
            fn_1_2E99B4(&horizon->neighbors, newfacet);
            ridge = SETfirstt_(newfacet->ridges, ridgeT);
            if (ridge->top == horizon)
                ridge->bottom = newfacet;
            else
                ridge->top = newfacet;
        }
    }
    if (qh PRINTstatistics) {
        FORALLvisible_facets {
            if (!visible->f.replace)
                zinc_(Zinsidevisible);
        }
    }
}
