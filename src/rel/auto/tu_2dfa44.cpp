// main_rel unit .text 0x2DFA44-0x2E1B80
//
// qhull (public source, qhull.org), poly2.c: qh_infiniteloop back to
// qh_checkfacet (retail emits the file's functions in reverse source order).

#include "rel/qhull.h"

// qhT fields the header does not name
#define QH_I(off) (*(int*)((char*)&lbl_1_bss_673E0 + (off)))
#define QH_B(off) (*(boolT*)((char*)&lbl_1_bss_673E0 + (off)))
#define Q_GOODpoint QH_I(0x40)
#define Q_GOODpointp (*(pointT**)((char*)&lbl_1_bss_673E0 + 0x44))
#define Q_GOODthreshold QH_B(0x48)
#define Q_GOODvertex QH_I(0x4C)
#define Q_GOODvertexp (*(pointT**)((char*)&lbl_1_bss_673E0 + 0x50))
#define Q_MERGING QH_B(0x7C)
#define Q_ONLYgood QH_B(0x9C)
#define Q_SPLITthresholds QH_B(0x1A4)
#define Q_NARROWhull QH_B(0x668)
#define Q_tracevertex_id (*(unsigned*)((char*)&lbl_1_bss_673E0 + 0xA38))
#define Q_tracevertex (*(vertexT**)((char*)&lbl_1_bss_673E0 + 0xA3C))
#define Q_num_good QH_I(0xA58)
#define Q_vertex_id (*(unsigned*)((char*)&lbl_1_bss_673E0 + 0xA64))
#define Q_furthest_id QH_I(0xA78)
#define Q_vertex_visit (*(unsigned*)((char*)&lbl_1_bss_673E0 + 0xAC8))

enum {
    Zcomputefurthest = 0x4C / 4,
    Zdistgood = 0xC8 / 4,
    Zgoodfacet = 0x17C / 4,
    Ztotvertices = 0x31C / 4
};

#define REALmax (*(float*)__float_max)
#define qh_ERRinput 1
#define qh_ERRprec 3
#define qh_DUPLICATEridge ((facetT*)1)
#define qh_MERGEridge ((facetT*)2)

#define FORALLfacet_(facetlist) \
    if (facetlist) for (facet = (facetlist); facet && facet->next; facet = facet->next)
#define FORALLfacets for (facet = qh facet_list; facet && facet->next; facet = facet->next)
#define getid_(p) ((p) ? (p)->id : -1)

extern "C" {
extern int __float_max[];
extern const char lbl_1_rodata_2179C[];
extern const char lbl_1_rodata_217B4[];
extern const char lbl_1_rodata_217BC[];
extern const char lbl_1_rodata_217C0[];
extern const char lbl_1_rodata_21818[];
extern const char lbl_1_rodata_218C4[];
extern const double lbl_1_rodata_219D0;  // 0.0
extern const char lbl_1_rodata_21F10[];
extern const char lbl_1_rodata_21F5C[];
extern const char lbl_1_rodata_21FAC[];
extern const char lbl_1_rodata_21FE0[];
extern const char lbl_1_rodata_22024[];
extern const char lbl_1_rodata_22078[];
extern const char lbl_1_rodata_220D8[];  // "ERRONEOUS"
extern const char lbl_1_rodata_220E4[];
extern const char lbl_1_rodata_2213C[];
extern const char lbl_1_rodata_22190[];
extern const char lbl_1_rodata_221E8[];
extern const char lbl_1_rodata_22264[];
extern const char lbl_1_rodata_22274[];
extern const char lbl_1_rodata_222E0[];
extern const char lbl_1_rodata_22348[];
extern const char lbl_1_rodata_2238C[];
extern const char lbl_1_rodata_2240C[];
extern const char lbl_1_rodata_2244C[];
extern const char lbl_1_rodata_224C0[];
extern const char lbl_1_rodata_22508[];
extern const char lbl_1_rodata_22554[];
extern const char lbl_1_rodata_22564[];
extern const char lbl_1_rodata_22574[];
extern const char lbl_1_rodata_22588[];
extern const char lbl_1_rodata_2259C[];
extern const char lbl_1_rodata_225AC[];
extern const char lbl_1_rodata_225F0[];
extern const char lbl_1_rodata_22650[];
extern const char lbl_1_rodata_226C0[];
extern const char lbl_1_rodata_226C4[];
extern const char lbl_1_rodata_22728[];
extern const char lbl_1_rodata_227A4[];
extern const char lbl_1_rodata_227F8[];
extern const char lbl_1_rodata_22860[];
extern const char lbl_1_rodata_228B0[];
extern const char lbl_1_rodata_228C0[];
extern const char lbl_1_rodata_2290C[];
extern const char lbl_1_rodata_22960[];
extern const char lbl_1_rodata_229C0[];
extern const char lbl_1_rodata_22A18[];
extern const char lbl_1_rodata_22A6C[];
extern const char lbl_1_rodata_22AF8[];
extern const char lbl_1_rodata_22B58[];

void* memset(void*, int, unsigned long);
void fn_1_2BB1B4(void* fp, const char* fmt, ...);                   // fprintf
void fn_1_2BE5E0(pointT* point, facetT* facet, realT* dist);        // qh_distplane
boolT fn_1_2C29D4(coordT* normal, realT* angle);                    // qh_inthresholds
void fn_1_2D4A70(void* object, int size);                           // qh_memfree
void* fn_1_2D4B38(int insize);                                      // qh_memalloc
void fn_1_2DA804(vertexT* vertex);                                  // qh_removevertex
void fn_1_2DA868(facetT* facet);                                    // qh_removefacet
int fn_1_2DA8F8(pointT* point);                                     // qh_pointid
facetT* fn_1_2DAA98(void);                                          // qh_newfacet
boolT fn_1_2DC21C(facetT* facet, realT* dist, boolT allerror);      // qh_checkflipped
void fn_1_2DC610(vertexT* vertex);                                  // qh_appendvertex
void fn_1_2DC684(facetT* facet);                                    // qh_appendfacet
void fn_1_2E6D44(setT* set, int size);                              // qh_settruncate
void fn_1_2E6EA4(setT* set);                                        // qh_settemppush
void fn_1_2E7638(setT** set);                                       // qh_settempfree
setT* fn_1_2E7AEC(int setsize);                                     // qh_settemp
int fn_1_2E7D68(setT* set);                                         // qh_setsize
void fn_1_2E8024(void* fp, const char* string, setT* set);          // qh_setprint
setT* fn_1_2E8110(setT* set, int size, int nth, int prepend);       // qh_setnew_delnthsorted
setT* fn_1_2E84CC(int size);                                        // qh_setnew
int fn_1_2E88E4(setT* set, void* elem);                             // qh_setindex
int fn_1_2E894C(setT* set, void* elem);                             // qh_setin
void fn_1_2E89E4(setT** set);                                       // qh_setfree
int fn_1_2E8A80(setT* setA, int skipA, setT* setB, int skipB);      // qh_setequal_skip
int fn_1_2E8BA8(setT* setA, setT* setB);                            // qh_setequal
void* fn_1_2E9074(setT* set, void* oldelem);                        // qh_setdel
void fn_1_2E9414(setT* set, const char* type, unsigned id);         // qh_setcheck
void fn_1_2E99B4(setT** setp, void* elem);                          // qh_setappend
void fn_1_2E9A5C(setT** setp, int nth, void* newelem);              // qh_setaddnth
void fn_1_2ED2CC(const char* string, facetT* facet, facetT* otherfacet, ridgeT* ridge,
                 vertexT* vertex);                                  // qh_errprint
void fn_1_2ED2D0(int exitcode, facetT* facet, ridgeT* ridge);       // qh_errexit

int fn_1_2DFF60(facetT* facetlist, int goodhorizon);
void fn_1_2E10F8(facetT* facet, boolT newmerge, boolT* waserrorp);
}

// qh_prependfacet
static inline void prependFacet(facetT* facet, facetT** facetlist) {
    facetT *prevfacet, *list;

    if (!*facetlist)
        *facetlist = qh facet_tail;
    list = *facetlist;
    prevfacet = list->previous;
    facet->previous = prevfacet;
    if (prevfacet)
        prevfacet->next = facet;
    list->previous = facet;
    facet->next = *facetlist;
    if (qh facet_list == list)
        qh facet_list = facet;
    if (qh facet_next == list)
        qh facet_next = facet;
    *facetlist = facet;
    qh num_facets++;
}

// qh_isvertex
static inline vertexT* isVertex(pointT* point, setT* vertices) {
    vertexT *vertex, **vertexp;

    FOREACHvertex_(vertices) {
        if (vertex->point == point)
            return vertex;
    }
    return NULL;
}

// qh_nextridge3d
static inline ridgeT* nextRidge3d(ridgeT* atridge, facetT* facet, vertexT** vertexp) {
    vertexT *atvertex, *vertex, *othervertex;
    ridgeT *ridge, **ridgep;

    if (atridge->top == facet)
        atvertex = (vertexT*)atridge->vertices->e[1];
    else
        atvertex = (vertexT*)atridge->vertices->e[0];
    FOREACHridge_(facet->ridges) {
        if (ridge == atridge)
            continue;
        if (ridge->top == facet) {
            othervertex = (vertexT*)ridge->vertices->e[1];
            vertex = (vertexT*)ridge->vertices->e[0];
        } else {
            vertex = (vertexT*)ridge->vertices->e[1];
            othervertex = (vertexT*)ridge->vertices->e[0];
        }
        if (vertex == atvertex) {
            if (vertexp)
                *vertexp = othervertex;
            return ridge;
        }
    }
    return NULL;
}

// qh_newvertex
static inline vertexT* newVertex(pointT* point) {
    vertexT* vertex;

    zinc_(Ztotvertices);
    vertex = (vertexT*)fn_1_2D4B38(sizeof(vertexT));
    memset(vertex, 0, sizeof(vertexT));
    if (Q_vertex_id == 0xFFFFFF) {
        fn_1_2BB1B4(qh ferr, lbl_1_rodata_218C4, 0xFFFFFF);
        fn_1_2ED2D0(qh_ERRinput, NULL, NULL);
    }
    if (Q_vertex_id == Q_tracevertex_id)
        Q_tracevertex = vertex;
    vertex->id = Q_vertex_id++;
    vertex->point = point;
    return vertex;
}

// qh_printlists
static inline void printLists(void) {
    facetT* facet;
    vertexT* vertex;
    int count = 0;

    fn_1_2BB1B4(qh ferr, lbl_1_rodata_2179C);
    FORALLfacets {
        if (++count % 100 == 0)
            fn_1_2BB1B4(qh ferr, lbl_1_rodata_217B4);
        fn_1_2BB1B4(qh ferr, lbl_1_rodata_217BC, facet->id);
    }
    fn_1_2BB1B4(qh ferr, lbl_1_rodata_217C0, getid_(qh newfacet_list), getid_(qh visible_list),
                getid_(qh facet_next), getid_(qh newvertex_list));
    count = 0;
    FORALLvertices {
        if (++count % 100 == 0)
            fn_1_2BB1B4(qh ferr, lbl_1_rodata_217B4);
        fn_1_2BB1B4(qh ferr, lbl_1_rodata_217BC, vertex->id);
    }
    fn_1_2BB1B4(qh ferr, lbl_1_rodata_21818);
}

// qh_vertexintersect_new
static inline setT* vertexIntersectNew(setT* vertexsetA, setT* vertexsetB) {
    setT* intersection = fn_1_2E84CC(qh hull_dim - 1);
    vertexT** vertexA = SETaddr_(vertexsetA, vertexT);
    vertexT** vertexB = SETaddr_(vertexsetB, vertexT);

    while (*vertexA && *vertexB) {
        if (*vertexA == *vertexB) {
            fn_1_2E99B4(&intersection, *vertexA);
            vertexA++;
            vertexB++;
        } else {
            if ((*vertexA)->id > (*vertexB)->id)
                vertexA++;
            else
                vertexB++;
        }
    }
    return intersection;
}

// qh_infiniteloop
extern "C" void fn_1_2DFA44(facetT* facet) {
    fn_1_2BB1B4(qh ferr, lbl_1_rodata_21F10);
    fn_1_2ED2D0(qh_ERRqhull, facet, NULL);
}

// qh_furthestout
extern "C" void fn_1_2DFA98(facetT* facet) {
    pointT *point, **pointp, *bestpoint = NULL;
    realT dist, bestdist = -REALmax;

    FOREACHsetelement_(pointT, facet->outsideset, point) {
        fn_1_2BE5E0(point, facet, &dist);
        zinc_(Zcomputefurthest);
        if (dist > bestdist) {
            bestpoint = point;
            bestdist = dist;
        }
    }
    if (bestpoint) {
        // 'point' is NULL here, not bestpoint: a bug of the public source, kept.
        fn_1_2E9074(facet->outsideset, point);
        fn_1_2E99B4(&facet->outsideset, point);
        facet->furthestdist = bestdist;
    }
    facet->notfurthest = False;
}

// qh_furthestnext
extern "C" void fn_1_2DFB78(void) {
    facetT *facet, *bestfacet = NULL;
    realT dist, bestdist = -REALmax;

    FORALLfacets {
        if (facet->outsideset) {
            dist = facet->furthestdist;
            if (dist > bestdist) {
                bestfacet = facet;
                bestdist = dist;
            }
        }
    }
    if (bestfacet) {
        fn_1_2DA868(bestfacet);
        prependFacet(bestfacet, &qh facet_next);
    }
}

// qh_findgood_all
extern "C" void fn_1_2DFC84(facetT* facetlist) {
    facetT *facet, *bestfacet = NULL;
    realT angle, bestangle = REALmax;
    int numgood = 0;

    if (!Q_GOODvertex && !Q_GOODthreshold && !Q_GOODpoint && !Q_SPLITthresholds)
        return;
    if (!Q_ONLYgood)
        fn_1_2DFF60(qh facet_list, 0);
    FORALLfacet_(facetlist) {
        if (facet->good)
            numgood++;
    }
    if (Q_GOODvertex < 0 || (Q_GOODvertex > 0 && Q_MERGING)) {
        FORALLfacet_(facetlist) {
            if (facet->good
                && ((Q_GOODvertex > 0) ^ !!isVertex(Q_GOODvertexp, facet->vertices))) {
                if (!--numgood) {
                    if (Q_ONLYgood) {
                        fn_1_2BB1B4(qh ferr, lbl_1_rodata_21F5C, fn_1_2DA8F8(Q_GOODvertexp),
                                    facet->id);
                        return;
                    } else if (Q_GOODvertex > 0)
                        fn_1_2BB1B4(qh ferr, lbl_1_rodata_21FAC, Q_GOODvertex - 1,
                                    Q_GOODvertex - 1);
                    else
                        fn_1_2BB1B4(qh ferr, lbl_1_rodata_21FE0, -Q_GOODvertex - 1,
                                    -Q_GOODvertex - 1);
                }
                facet->good = False;
            }
        }
    }
    if (Q_SPLITthresholds) {
        FORALLfacet_(facetlist) {
            if (facet->good) {
                if (!fn_1_2C29D4(facet->normal, &angle)) {
                    facet->good = False;
                    numgood--;
                    if (angle < bestangle) {
                        bestangle = angle;
                        bestfacet = facet;
                    }
                }
            }
        }
        if (!numgood && bestfacet) {
            bestfacet->good = True;
            return;
        }
    }
    Q_num_good = numgood;
}

// qh_findgood
extern "C" int fn_1_2DFF60(facetT* facetlist, int goodhorizon) {
    facetT *facet, *bestfacet = NULL;
    realT angle, bestangle = REALmax, dist;
    int numgood = 0;

    FORALLfacet_(facetlist) {
        if (facet->good)
            numgood++;
    }
    if (Q_GOODvertex > 0 && !Q_MERGING) {
        FORALLfacet_(facetlist) {
            if (!isVertex(Q_GOODvertexp, facet->vertices)) {
                facet->good = False;
                numgood--;
            }
        }
    }
    if (Q_GOODpoint && numgood) {
        FORALLfacet_(facetlist) {
            if (facet->good && facet->normal) {
                zinc_(Zdistgood);
                fn_1_2BE5E0(Q_GOODpointp, facet, &dist);
                if ((Q_GOODpoint > 0) ^ (dist > lbl_1_rodata_219D0)) {
                    facet->good = False;
                    numgood--;
                }
            }
        }
    }
    if (Q_GOODthreshold && (numgood || goodhorizon || qh GOODclosest)) {
        FORALLfacet_(facetlist) {
            if (facet->good && facet->normal) {
                if (!fn_1_2C29D4(facet->normal, &angle)) {
                    facet->good = False;
                    numgood--;
                    if (angle < bestangle) {
                        bestangle = angle;
                        bestfacet = facet;
                    }
                }
            }
        }
        if (!numgood && (!goodhorizon || qh GOODclosest)) {
            if (qh GOODclosest) {
                if (qh GOODclosest->visible)
                    qh GOODclosest = NULL;
                else {
                    fn_1_2C29D4(qh GOODclosest->normal, &angle);
                    if (angle < bestangle)
                        bestfacet = qh GOODclosest;
                }
            }
            if (bestfacet && bestfacet != qh GOODclosest) {
                if (qh GOODclosest)
                    qh GOODclosest->good = False;
                qh GOODclosest = bestfacet;
                bestfacet->good = True;
                numgood++;
                return numgood;
            }
        } else if (qh GOODclosest) {  // numgood > 0
            qh GOODclosest->good = False;
            qh GOODclosest = NULL;
        }
    }
    zadd_(Zgoodfacet, numgood);
    if (!numgood && Q_GOODvertex > 0 && !Q_MERGING)
        return goodhorizon;
    return numgood;
}

// qh_facet3vertex
extern "C" setT* fn_1_2E030C(facetT* facet) {
    ridgeT *ridge, *firstridge;
    vertexT* vertex;
    int cntvertices, cntprojected = 0;
    setT* vertices;

    cntvertices = fn_1_2E7D68(facet->vertices);
    vertices = fn_1_2E7AEC(cntvertices);
    if (facet->simplicial) {
        if (cntvertices != 3) {
            fn_1_2BB1B4(qh ferr, lbl_1_rodata_22024, cntvertices, facet->id);
            fn_1_2ED2D0(qh_ERRqhull, facet, NULL);
        }
        fn_1_2E99B4(&vertices, facet->vertices->e[0]);
        if (facet->toporient)
            fn_1_2E99B4(&vertices, facet->vertices->e[1]);
        else
            fn_1_2E9A5C(&vertices, 0, facet->vertices->e[1]);
        fn_1_2E99B4(&vertices, facet->vertices->e[2]);
    } else {
        ridge = firstridge = SETfirstt_(facet->ridges, ridgeT);  // no infinite
        while ((ridge = nextRidge3d(ridge, facet, &vertex)) != NULL) {
            fn_1_2E99B4(&vertices, vertex);
            if (++cntprojected > cntvertices || ridge == firstridge)
                break;
        }
        if (!ridge || cntprojected != cntvertices) {
            fn_1_2BB1B4(qh ferr, lbl_1_rodata_22078, facet->id, cntprojected);
            fn_1_2ED2D0(qh_ERRqhull, facet, ridge);
        }
    }
    return vertices;
}

// qh_delvertex
extern "C" void fn_1_2E0500(vertexT* vertex) {
    if (vertex == Q_tracevertex)
        Q_tracevertex = NULL;
    fn_1_2DA804(vertex);
    fn_1_2E89E4(&vertex->neighbors);
    fn_1_2D4A70(vertex, sizeof(vertexT));
}

// qh_delridge
extern "C" void fn_1_2E0560(ridgeT* ridge) {
    void** freelistp;

    fn_1_2E9074(ridge->top->ridges, ridge);
    fn_1_2E9074(ridge->bottom->ridges, ridge);
    fn_1_2E89E4(&ridge->vertices);
    qh_memfree_(ridge, sizeof(ridgeT), freelistp);
}

// qh_createsimplex
extern "C" void fn_1_2E05E8(setT* vertices) {
    facetT *facet = NULL, *newfacet;
    boolT toporient = True;
    int vertex_i, vertex_n, nth;
    setT* newfacets = fn_1_2E7AEC(qh hull_dim + 1);
    vertexT* vertex;

    qh facet_list = qh newfacet_list = qh facet_tail = fn_1_2DAA98();
    qh num_facets = qh num_vertices = qh num_visible = 0;
    qh vertex_list = qh newvertex_list = qh vertex_tail = newVertex(NULL);
    if (vertices) {
        for (vertex_i = 0, vertex = SETfirstt_(vertices, vertexT),
            vertex_n = fn_1_2E7D68(vertices);
             vertex_i < vertex_n; vertex = (vertexT*)vertices->e[++vertex_i]) {
            newfacet = fn_1_2DAA98();
            newfacet->vertices = fn_1_2E8110(vertices, vertex_n, vertex_i, 0);
            newfacet->toporient = toporient;
            fn_1_2DC684(newfacet);
            newfacet->newfacet = True;
            fn_1_2DC610(vertex);
            fn_1_2E99B4(&newfacets, newfacet);
            toporient ^= True;
        }
    }
    FORALLnew_facets {
        nth = 0;
        FORALLfacet_(qh newfacet_list) {
            if (facet != newfacet)
                newfacet->neighbors->e[nth++] = facet;
        }
        fn_1_2E6D44(newfacet->neighbors, qh hull_dim);
    }
    fn_1_2E7638(&newfacets);
}

// qh_clearcenters
extern "C" void fn_1_2E0828(int type) {
    facetT* facet;

    if (qh CENTERtype != type) {
        FORALLfacets {
            if (qh CENTERtype == qh_ASvoronoi) {
                if (facet->center) {
                    fn_1_2D4A70(facet->center, qh center_size);
                    facet->center = NULL;
                }
            } else {  // qh_AScentrum
                if (facet->center) {
                    fn_1_2D4A70(facet->center, qh normal_size);
                    facet->center = NULL;
                }
            }
        }
        qh CENTERtype = type;
    }
}

// qh_checkpolygon
extern "C" void fn_1_2E08E0(facetT* facetlist) {
    facetT* facet;
    vertexT *vertex, **vertexp, *vertexlist;
    int numfacets = 0, numvertices = 0, numridges = 0;
    int totvneighbors = 0, totvertices = 0;
    boolT waserror = False, nextseen = False, visibleseen = False;

    if (facetlist != qh facet_list || Q_ONLYgood)
        nextseen = True;
    FORALLfacet_(facetlist) {
        if (facet == qh visible_list)
            visibleseen = True;
        if (!facet->visible) {
            if (!nextseen) {
                if (facet == qh facet_next)
                    nextseen = True;
                else if (fn_1_2E7D68(facet->outsideset)) {
                    if (!Q_NARROWhull || facet->furthestdist >= qh MINoutside) {
                        fn_1_2BB1B4(qh ferr, lbl_1_rodata_220E4, facet->id);
                        fn_1_2ED2D0(qh_ERRqhull, facet, NULL);
                    }
                }
            }
            numfacets++;
            fn_1_2E10F8(facet, False, &waserror);
        }
    }
    if (qh visible_list && !visibleseen && facetlist == qh facet_list) {
        fn_1_2BB1B4(qh ferr, lbl_1_rodata_2213C, qh visible_list->id);
        printLists();
        fn_1_2ED2D0(qh_ERRqhull, qh visible_list, NULL);
    }
    if (facetlist == qh facet_list)
        vertexlist = qh vertex_list;
    else if (facetlist == qh newfacet_list)
        vertexlist = qh newvertex_list;
    else
        vertexlist = NULL;
    FORALLvertex_(vertexlist) {
        vertex->seen = False;
        vertex->visitid = 0;
    }
    FORALLfacet_(facetlist) {
        if (facet->visible)
            continue;
        if (facet->simplicial)
            numridges += qh hull_dim;
        else
            numridges += fn_1_2E7D68(facet->ridges);
        FOREACHvertex_(facet->vertices) {
            vertex->visitid++;
            if (!vertex->seen) {
                vertex->seen = True;
                numvertices++;
                if (fn_1_2DA8F8(vertex->point) == -1) {
                    fn_1_2BB1B4(qh ferr, lbl_1_rodata_22190, vertex->point, vertex->id,
                                qh first_point);
                    waserror = True;
                }
            }
        }
    }
    Q_vertex_visit += numfacets;
    if (facetlist == qh facet_list) {
        if (numfacets != qh num_facets - qh num_visible) {
            fn_1_2BB1B4(qh ferr, lbl_1_rodata_221E8, numfacets, qh num_facets, qh num_visible);
            waserror = True;
        }
        Q_vertex_visit++;
        if (qh VERTEXneighbors) {
            FORALLvertices {
                fn_1_2E9414(vertex->neighbors, lbl_1_rodata_22264, vertex->id);
                if (vertex->deleted)
                    continue;
                totvneighbors += fn_1_2E7D68(vertex->neighbors);
            }
            FORALLfacet_(facetlist)
                totvertices += fn_1_2E7D68(facet->vertices);
            if (totvneighbors != totvertices) {
                fn_1_2BB1B4(qh ferr, lbl_1_rodata_22274, totvneighbors, totvertices);
                waserror = True;
            }
        }
        if (numvertices != qh num_vertices - fn_1_2E7D68(qh del_vertices)) {
            fn_1_2BB1B4(qh ferr, lbl_1_rodata_222E0, numvertices,
                        qh num_vertices - fn_1_2E7D68(qh del_vertices));
            waserror = True;
        }
        if (qh hull_dim == 2 && numvertices != numfacets) {
            fn_1_2BB1B4(qh ferr, lbl_1_rodata_22348, numvertices, numfacets);
            waserror = True;
        }
        if (qh hull_dim == 3 && numvertices + numfacets - numridges / 2 != 2) {
            // occurs if lots of merging and a vertex ends up twice in an edge list
            fn_1_2BB1B4(qh ferr, lbl_1_rodata_2238C, numvertices, numfacets, numridges / 2);
        }
    }
    if (waserror)
        fn_1_2ED2D0(qh_ERRqhull, NULL, NULL);
}

// qh_checkflipped_all
extern "C" void fn_1_2E0FC4(facetT* facetlist) {
    facetT* facet;
    boolT waserror = False;
    realT dist;

    if (facetlist == qh facet_list)
        zzval_(Zflippedfacets) = 0;
    FORALLfacet_(facetlist) {
        if (facet->normal && !fn_1_2DC21C(facet, &dist, !qh_ALL)) {
            fn_1_2BB1B4(qh ferr, lbl_1_rodata_2240C, facet->id, dist);
            if (!qh FORCEoutput) {
                fn_1_2ED2CC(lbl_1_rodata_220D8, facet, NULL, NULL, NULL);
                waserror = True;
            }
        }
    }
    if (waserror) {
        fn_1_2BB1B4(qh ferr, lbl_1_rodata_2244C, -qh DISTround);
        fn_1_2ED2D0(qh_ERRprec, NULL, NULL);
    }
}

// qh_checkfacet
extern "C" void fn_1_2E10F8(facetT* facet, boolT newmerge, boolT* waserrorp) {
    facetT *neighbor, **neighborp, *errother = NULL;
    ridgeT *ridge, **ridgep, *errridge = NULL, *ridge2;
    vertexT *vertex, **vertexp;
    unsigned previousid = 0x7FFFFFFF;
    int numneighbors, numvertices, numridges = 0, numRvertices = 0;
    boolT waserror = False;
    int skipA, skipB, ridge_i, ridge_n, i;
    setT* intersection;

    if (facet->visible) {
        fn_1_2BB1B4(qh ferr, lbl_1_rodata_224C0, facet->id);
        fn_1_2ED2D0(qh_ERRqhull, facet, NULL);
    }
    if (!facet->normal) {
        fn_1_2BB1B4(qh ferr, lbl_1_rodata_22508, facet->id);
        waserror = True;
    }
    fn_1_2E9414(facet->vertices, lbl_1_rodata_22554, facet->id);
    fn_1_2E9414(facet->ridges, lbl_1_rodata_22564, facet->id);
    fn_1_2E9414(facet->outsideset, lbl_1_rodata_22574, facet->id);
    fn_1_2E9414(facet->coplanarset, lbl_1_rodata_22588, facet->id);
    fn_1_2E9414(facet->neighbors, lbl_1_rodata_2259C, facet->id);
    FOREACHvertex_(facet->vertices) {
        if (vertex->deleted) {
            fn_1_2BB1B4(qh ferr, lbl_1_rodata_225AC, vertex->id, facet->id);
            fn_1_2ED2CC(lbl_1_rodata_220D8, NULL, NULL, NULL, vertex);
            waserror = True;
        }
        if (vertex->id >= previousid) {
            fn_1_2BB1B4(qh ferr, lbl_1_rodata_225F0, facet->id, vertex->id);
            waserror = True;
            break;
        }
        previousid = vertex->id;
    }
    numneighbors = fn_1_2E7D68(facet->neighbors);
    numvertices = fn_1_2E7D68(facet->vertices);
    numridges = fn_1_2E7D68(facet->ridges);
    if (facet->simplicial) {
        if (numvertices + numneighbors != 2 * qh hull_dim && !facet->degenerate
            && !facet->redundant) {
            fn_1_2BB1B4(qh ferr, lbl_1_rodata_22650, facet->id, numvertices, numneighbors);
            fn_1_2E8024(qh ferr, lbl_1_rodata_226C0, facet->neighbors);
            waserror = True;
        }
    } else {  // non-simplicial
        if (!newmerge && (numvertices < qh hull_dim || numneighbors < qh hull_dim)
            && !facet->degenerate && !facet->redundant) {
            fn_1_2BB1B4(qh ferr, lbl_1_rodata_226C4, facet->id, numvertices, numneighbors);
            waserror = True;
        }
        // in 3-d, can get a vertex twice in an edge list
        if (numridges < numneighbors
            || (qh hull_dim == 3 && numvertices > numridges && !qh NEWfacets)
            || (qh hull_dim == 2 && numridges + numvertices + numneighbors != 6)) {
            if (!facet->degenerate && !facet->redundant) {
                fn_1_2BB1B4(qh ferr, lbl_1_rodata_22728, facet->id, numridges, numneighbors,
                            numvertices);
                waserror = True;
            }
        }
    }
    FOREACHneighbor_(facet) {
        if (neighbor == qh_MERGEridge || neighbor == qh_DUPLICATEridge) {
            fn_1_2BB1B4(qh ferr, lbl_1_rodata_227A4, facet->id);
            fn_1_2ED2D0(qh_ERRqhull, facet, NULL);
        }
        neighbor->seen = True;
    }
    FOREACHneighbor_(facet) {
        if (!fn_1_2E894C(neighbor->neighbors, facet)) {
            fn_1_2BB1B4(qh ferr, lbl_1_rodata_227F8, facet->id, neighbor->id, neighbor->id,
                        facet->id);
            errother = neighbor;
            waserror = True;
        }
        if (!neighbor->seen) {
            fn_1_2BB1B4(qh ferr, lbl_1_rodata_22860, facet->id, neighbor->id);
            errother = neighbor;
            waserror = True;
        }
        neighbor->seen = False;
    }
    FOREACHridge_(facet->ridges) {
        fn_1_2E9414(ridge->vertices, lbl_1_rodata_228B0, ridge->id);
        ridge->seen = False;
    }
    FOREACHridge_(facet->ridges) {
        if (ridge->seen) {
            fn_1_2BB1B4(qh ferr, lbl_1_rodata_228C0, facet->id, ridge->id);
            errridge = ridge;
            waserror = True;
        }
        ridge->seen = True;
        numRvertices = fn_1_2E7D68(ridge->vertices);
        if (numRvertices != qh hull_dim - 1) {
            fn_1_2BB1B4(qh ferr, lbl_1_rodata_2290C, ridge->top->id, ridge->bottom->id,
                        numRvertices);
            errridge = ridge;
            waserror = True;
        }
        neighbor = otherfacet_(ridge, facet);
        neighbor->seen = True;
        if (!fn_1_2E894C(facet->neighbors, neighbor)) {
            fn_1_2BB1B4(qh ferr, lbl_1_rodata_22960, facet->id, neighbor->id, ridge->id);
            errridge = ridge;
            waserror = True;
        }
    }
    if (!facet->simplicial) {
        FOREACHneighbor_(facet) {
            if (!neighbor->seen) {
                fn_1_2BB1B4(qh ferr, lbl_1_rodata_229C0, facet->id, neighbor->id);
                errother = neighbor;
                waserror = True;
            }
            intersection = vertexIntersectNew(facet->vertices, neighbor->vertices);
            fn_1_2E6EA4(intersection);
            FOREACHvertex_(facet->vertices) {
                vertex->seen = False;
                vertex->seen2 = False;
            }
            FOREACHvertex_(intersection)
                vertex->seen = True;
            FOREACHridge_(facet->ridges) {
                if (neighbor != otherfacet_(ridge, facet))
                    continue;
                FOREACHvertex_(ridge->vertices) {
                    if (!vertex->seen) {
                        fn_1_2BB1B4(qh ferr, lbl_1_rodata_22A18, vertex->id, ridge->id, facet->id,
                                    neighbor->id);
                        fn_1_2ED2D0(qh_ERRqhull, facet, ridge);
                    }
                    vertex->seen2 = True;
                }
            }
            if (!newmerge) {
                FOREACHvertex_(intersection) {
                    if (!vertex->seen2) {
                        if (qh IStracing >= 3 || !Q_MERGING) {
                            fn_1_2BB1B4(qh ferr, lbl_1_rodata_22A6C, vertex->id, facet->id,
                                        neighbor->id, Q_furthest_id);
                            if (!qh FORCEoutput && !Q_MERGING) {
                                fn_1_2ED2CC(lbl_1_rodata_220D8, facet, neighbor, NULL, vertex);
                                if (!Q_MERGING)
                                    fn_1_2ED2D0(qh_ERRqhull, NULL, NULL);
                            }
                        }
                    }
                }
            }
            fn_1_2E7638(&intersection);
        }
    } else {  // simplicial
        FOREACHneighbor_(facet) {
            if (neighbor->simplicial) {
                skipA = SETindex_(facet->neighbors, neighbor);
                skipB = fn_1_2E88E4(neighbor->neighbors, facet);
                if (!fn_1_2E8A80(facet->vertices, skipA, neighbor->vertices, skipB)) {
                    fn_1_2BB1B4(qh ferr, lbl_1_rodata_22AF8, facet->id, skipA, neighbor->id,
                                skipB);
                    errother = neighbor;
                    waserror = True;
                }
            }
        }
    }
    if (qh hull_dim < 5 && (qh IStracing > 2 || qh CHECKfrequently)) {
        if (facet->ridges) {
            for (ridge_i = 0, ridge = SETfirstt_(facet->ridges, ridgeT),
                ridge_n = fn_1_2E7D68(facet->ridges);
                 ridge_i < ridge_n; ridge = (ridgeT*)facet->ridges->e[++ridge_i]) {  // expensive
                for (i = ridge_i + 1; i < ridge_n; i++) {
                    ridge2 = (ridgeT*)facet->ridges->e[i];
                    if (fn_1_2E8BA8(ridge->vertices, ridge2->vertices)) {
                        fn_1_2BB1B4(qh ferr, lbl_1_rodata_22B58, ridge->id, ridge2->id);
                        errridge = ridge;
                        waserror = True;
                    }
                }
            }
        }
    }
    if (waserror) {
        fn_1_2ED2CC(lbl_1_rodata_220D8, facet, errother, errridge, NULL);
        *waserrorp = True;
    }
}
