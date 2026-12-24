// main_rel unit .text 0x2DC610-0x2DE260
//
// qhull (public source, qhull.org): poly.c, poly2.c, merge.c and geom code
// around qh_triangulate. qhT fields that include/rel/qhull.h does not name are
// read by offset.

#include "rel/qhull.h"

extern "C" {
extern const float lbl_1_rodata_216F0;   // 0.0f
extern const float lbl_1_rodata_216F4;
extern const char lbl_1_rodata_21688[];
extern const char lbl_1_rodata_216F8[];
extern const char lbl_1_rodata_21734[];
extern const char lbl_1_rodata_2179C[];
extern const char lbl_1_rodata_217B4[];
extern const char lbl_1_rodata_217BC[];
extern const char lbl_1_rodata_217C0[];
extern const char lbl_1_rodata_21818[];
extern const char lbl_1_rodata_2181C[];
extern const char lbl_1_rodata_2182C[];
extern const char lbl_1_rodata_21834[];
extern const char lbl_1_rodata_21844[];
extern const char lbl_1_rodata_21880[];
extern const char lbl_1_rodata_21954[];
extern const float lbl_1_rodata_219D8;
extern int __float_max[];
extern int __float_nan[];

int fn_1_2BB1B4(void* fp, const char* fmt, ...);                      // fprintf
void* fn_1_2BCE6C(facetT* facet);                                     // qh_getcentrum
void fn_1_2BE5E0(pointT* point, facetT* facet, realT* dist);          // qh_distplane
float fn_1_2C118C(pointT* a, pointT* b, int dim);                     // qh_pointdist
void fn_1_2C1364(facetT* facet, realT* outerplane, realT* innerplane);  // qh_outerinner
coordT* fn_1_2C3334(setT* vertices);                                  // qh_facetcenter
coordT* fn_1_2C4AF0(const coordT* points, int numpoints, int dim);    // qh_copypoints
void fn_1_2CE9AC(void* fp, facetT* facet);                            // qh_printfacet
void fn_1_2D4A70(void* object, int size);                             // qh_memfree
void fn_1_2D4D94(facetT* facet, facetT* replace);                     // qh_willdelete
void fn_1_2D9C5C(facetT* facet, facetT* neighbor, mergeType type, realT* angle);  // qh_appendmergeset
void fn_1_2DA5C4(void);                                               // qh_updatevertices
int fn_1_2DA8F8(pointT* point);                                       // qh_pointid
void fn_1_2DAC6C(void);                                               // qh_matchnewfacets
vertexT* fn_1_2DB560(facetT* visible, void* apex, int* numnew);       // qh_makenew_nonsimplicial
void fn_1_2DBF9C(facetT* facet);                                      // qh_delfacet
void fn_1_2E08E0(facetT* facetlist);                                  // qh_checkpolygon
void fn_1_2E48BC(pointT* point, facetT* facet, realT* dist);          // qh_partitioncoplanar
void fn_1_2E5868(int exitcode, facetT* facet, facetT* otherfacet);    // qh_errexit2
void fn_1_2E6B58(setT* set, int idx, int size);                       // qh_setzero
void fn_1_2E6EA4(setT* set);                                          // qh_settemppush
void fn_1_2E7638(setT** set);                                         // qh_settempfree
setT* fn_1_2E7AEC(int setsize);                                       // qh_settemp
int fn_1_2E7D68(setT* set);                                           // qh_setsize
void fn_1_2E7ECC(setT* set, void* oldelem, void* newelem);            // qh_setreplace
setT* fn_1_2E84CC(int size);                                          // qh_setnew
int fn_1_2E894C(setT* set, void* elem);                               // qh_setin
void fn_1_2E89E4(setT** setp);                                        // qh_setfree
void fn_1_2E924C(setT* set);                                          // qh_setcompact
void* fn_1_2E9004(setT* set);                                         // qh_setdellast
void fn_1_2E99B4(setT** setp, void* elem);                            // qh_setappend
void fn_1_2ED2D0(int exitcode, facetT* facet, ridgeT* ridge);         // qh_errexit
double fn_80082268(double x);                                         // sqrt
}

#define QH_(type, offset) (*(type*)((char*)&lbl_1_bss_673E0 + (offset)))
#define qh_KEEPcoplanar QH_(boolT, 0x60)
#define qh_KEEPinside QH_(boolT, 0x64)
#define qh_ONLYgood QH_(boolT, 0x9C)
#define qh_hash_table QH_(setT*, 0xADC)
#define qh_num_outside QH_(int, 0xA54)
#define qh_vertex_visit QH_(unsigned, 0xAC8)

extern "C" void fn_1_2DD3D8(boolT stats, boolT resetVisible);

// qh_appendvertex
extern "C" void fn_1_2DC610(vertexT* vertex) {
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

// qh_appendfacet
extern "C" void fn_1_2DC684(facetT* facet) {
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

static inline void vertexneighbors() {
    vertexT *vertex, **vertexp;
    facetT* facet;

    if (qh VERTEXneighbors)
        return;
    qh_vertex_visit++;
    for (facet = qh facet_list; facet && facet->next; facet = facet->next) {
        if (facet->visible)
            continue;
        FOREACHvertex_(facet->vertices) {
            if (vertex->visitid != qh_vertex_visit) {
                vertex->visitid = qh_vertex_visit;
                vertex->neighbors = fn_1_2E84CC(qh hull_dim);
            }
            fn_1_2E99B4(&vertex->neighbors, facet);
        }
    }
    qh VERTEXneighbors = True;
}

// qh_vertexneighbors
extern "C" void fn_1_2DC700(void) {
    vertexneighbors();
}

// qh_vertexintersect: both sets are sorted by decreasing id
extern "C" setT* fn_1_2DC7CC(setT* setA, setT* setB) {
    setT* intersection = fn_1_2E84CC(qh hull_dim - 1);
    vertexT** pa = (vertexT**)&setA->e[0];
    vertexT** pb = (vertexT**)&setB->e[0];

    while (*pa && *pb) {
        if (*pa == *pb) {
            fn_1_2E99B4(&intersection, *pa);
            pa++;
            pb++;
        } else if ((*pa)->id > (*pb)->id)
            pa++;
        else
            pb++;
    }
    return intersection;
}

// qh_vertexintersect_new: *setp = intersection of *setp and setB
extern "C" void fn_1_2DC880(setT** setp, setT* setB) {
    vertexT** pa = (vertexT**)&(*setp)->e[0];
    setT* intersection = fn_1_2E84CC(qh hull_dim - 1);
    vertexT** pb = (vertexT**)&setB->e[0];

    while (*pa && *pb) {
        if (*pa == *pb) {
            fn_1_2E99B4(&intersection, *pa);
            pa++;
            pb++;
        } else if ((*pa)->id > (*pb)->id)
            pa++;
        else
            pb++;
    }
    fn_1_2E7638(setp);
    *setp = intersection;
    fn_1_2E6EA4(intersection);
}

// qh_triangulate_facet
extern "C" void fn_1_2DC954(facetT* facetA, vertexT** first_vertex) {
    facetT* newfacet;
    facetT *neighbor, **neighborp;
    int numnew = 0;

    if (qh IStracing >= 4)
        fn_1_2CE9AC(qh ferr, facetA);
    FOREACHneighbor_(facetA) {
        neighbor->seen = False;
        neighbor->coplanar = False;
    }
    if (qh CENTERtype == qh_ASvoronoi && !facetA->center) {
        realT last = facetA->normal[qh hull_dim - 1];
        if (last < lbl_1_rodata_216F0)
            last = -last;
        if (last >= lbl_1_rodata_216F4 * QH_(realT, 0x634))
            facetA->center = fn_1_2C3334(facetA->vertices);
    }
    fn_1_2D4D94(facetA, NULL);
    qh newfacet_list = qh facet_tail;
    facetA->visitid = qh visit_id;
    fn_1_2DB560(facetA, facetA->vertices->e[0], &numnew);
    facetA->neighbors->e[0] = NULL;
    for (newfacet = qh newfacet_list; newfacet && newfacet->next; newfacet = newfacet->next) {
        newfacet->tricoplanar = True;
        newfacet->f.samecycle = facetA;
        newfacet->degenerate = False;
        newfacet->upperdelaunay = facetA->upperdelaunay;
        newfacet->good = facetA->good;
        if (QH_(boolT, 0x1CC)) {
            newfacet->keepcentrum = True;
            newfacet->normal = fn_1_2C4AF0(facetA->normal, 1, qh hull_dim);
            if (qh CENTERtype == 2)  // qh_AScentrum
                newfacet->center = (coordT*)fn_1_2BCE6C(newfacet);
            else
                newfacet->center = fn_1_2C4AF0(facetA->center, 1, qh hull_dim);
        } else {
            newfacet->keepcentrum = False;
            newfacet->normal = facetA->normal;
            newfacet->center = facetA->center;
        }
        newfacet->offset = facetA->offset;
        newfacet->maxoutside = facetA->maxoutside;
    }
    fn_1_2DAC6C();
    qhstat stats[0x324 / 4].i++;
    zadd_(0x32C / 4, numnew);
    zmax_(0x328 / 4, numnew);
    qh visible_list = NULL;
    if (!(*first_vertex))
        *first_vertex = qh newvertex_list;
    qh newvertex_list = NULL;
    fn_1_2DA5C4();
    fn_1_2DD3D8(False, False);
}

// qh_triangulate_link
static inline void triangulate_link(facetT* oldfacetA, facetT* facetA, facetT* oldfacetB,
                                    facetT* facetB) {
    int errmirror = False;

    if (fn_1_2E894C(facetA->neighbors, facetB)) {
        if (!fn_1_2E894C(facetB->neighbors, facetA))
            errmirror = True;
        else
            fn_1_2D9C5C(facetA, facetB, MRGmirror, NULL);
    } else if (fn_1_2E894C(facetB->neighbors, facetA))
        errmirror = True;
    if (errmirror) {
        fn_1_2BB1B4(qh ferr, lbl_1_rodata_21688, facetA->id, facetB->id, oldfacetA->id,
                    oldfacetB->id);
        fn_1_2E5868(qh_ERRqhull, facetA, facetB);
    }
    fn_1_2E7ECC(facetB->neighbors, oldfacetB, facetA);
    fn_1_2E7ECC(facetA->neighbors, oldfacetA, facetB);
}

// qh_triangulate
extern "C" void fn_1_2DCC18(void) {
    facetT *facet, *nextfacet, *new_facet_list = NULL;
    facetT *visible, *owner, *neighbor, *otherfacet = NULL;
    vertexT* new_vertex_list = NULL;
    mergeT* merge;
    boolT onlygood = qh_ONLYgood;
    int i, n;

    if (qh hull_dim == 2)
        return;
    if (QH_(boolT, 0x1DC)) {
        if (qh CENTERtype != qh_ASvoronoi) {  // qh_clearcenters
            for (facet = qh facet_list; facet && facet->next; facet = facet->next) {
                if (qh CENTERtype == qh_ASvoronoi) {
                    if (facet->center) {
                        fn_1_2D4A70(facet->center, qh center_size);
                        facet->center = NULL;
                    }
                } else if (facet->center) {
                    fn_1_2D4A70(facet->center, qh normal_size);
                    facet->center = NULL;
                }
            }
            qh CENTERtype = qh_ASvoronoi;
        }
        vertexneighbors();
    }
    qh_ONLYgood = False;
    qh visit_id++;
    qh NEWfacets = True;
    qh degen_mergeset = fn_1_2E7AEC(qh TEMPsize);
    qh newvertex_list = qh vertex_tail;
    for (facet = qh facet_list; facet && (nextfacet = facet->next); facet = nextfacet) {
        if (facet->visible || facet->simplicial)
            continue;
        if (!new_facet_list)
            new_facet_list = facet;
        fn_1_2DC954(facet, &new_vertex_list);
    }
    for (facet = new_facet_list; facet && (nextfacet = facet->next); facet = nextfacet) {
        if (facet->visible)
            continue;
        if (facet->ridges) {
            if (fn_1_2E7D68(facet->ridges) > 0) {
                fn_1_2BB1B4(qh ferr, lbl_1_rodata_216F8, facet->id);
                fn_1_2ED2D0(qh_ERRqhull, facet, NULL);
            }
            fn_1_2E89E4(&facet->ridges);
        }
        if (facet->vertices->e[0] == facet->vertices->e[1]) {
            facetT *neighborA, *neighborB;
            qhstat stats[0x338 / 4].i++;
            neighborA = (facetT*)facet->neighbors->e[0];
            neighborB = (facetT*)facet->neighbors->e[1];
            triangulate_link(facet, neighborA, facet, neighborB);
            fn_1_2D4D94(facet, NULL);
        }
    }
    qh visible_list = qh facet_tail;
    while ((merge = (mergeT*)fn_1_2E9004(qh degen_mergeset))) {
        facetT* facetA = merge->facet1;
        facetT* facetB = merge->facet2;
        mergeType type = merge->type;

        fn_1_2D4A70(merge, sizeof(mergeT));
        if (type == MRGmirror) {  // qh_triangulate_mirror
            qhstat stats[0x334 / 4].i++;
            if (facetA->neighbors) {
                neighbor = (facetT*)facetA->neighbors->e[0];
                n = fn_1_2E7D68(facetA->neighbors);
                for (i = 0; i < n; neighbor = (facetT*)facetA->neighbors->e[++i]) {
                    facetT* other = (facetT*)facetB->neighbors->e[i];
                    if (neighbor != other)
                        triangulate_link(facetA, neighbor, facetB, other);
                }
            }
            fn_1_2D4D94(facetA, NULL);
            fn_1_2D4D94(facetB, NULL);
        }
    }
    fn_1_2E7638(&qh degen_mergeset);
    qh visible_list = NULL;
    qh newvertex_list = new_vertex_list;
    fn_1_2DA5C4();
    fn_1_2DD3D8(False, False);
    if (new_facet_list) {
        for (facet = new_facet_list; facet && facet->next; facet = facet->next) {
            if (!facet->tricoplanar || facet->visible || !facet->neighbors)
                continue;
            neighbor = (facetT*)facet->neighbors->e[0];
            n = fn_1_2E7D68(facet->neighbors);
            for (i = 0; i < n; neighbor = (facetT*)facet->neighbors->e[++i]) {
                if (i == 0) {
                    if (neighbor->tricoplanar)
                        otherfacet = neighbor->f.samecycle;
                    else
                        otherfacet = neighbor;
                } else if (otherfacet ==
                           (neighbor->tricoplanar ? neighbor->f.samecycle : neighbor)) {
                    qhstat stats[0x330 / 4].i++;
                    facet->degenerate = True;
                    break;
                }
            }
        }
    }
    owner = NULL;
    visible = NULL;
    for (facet = new_facet_list; facet && facet->next; facet = nextfacet) {
        nextfacet = facet->next;
        if (facet->visible) {
            if (facet->tricoplanar) {
                fn_1_2DBF9C(facet);
                qh num_visible--;
            } else {
                if (visible && !owner) {
                    fn_1_2DBF9C(visible);
                    qh num_visible--;
                }
                visible = facet;
                owner = NULL;
            }
        } else if (facet->tricoplanar) {
            if (facet->f.samecycle != visible) {
                fn_1_2BB1B4(qh ferr, lbl_1_rodata_21734, facet->id, visible ? (int)visible->id : -1);
                fn_1_2E5868(qh_ERRqhull, facet, visible);
            }
            if (owner)
                facet->f.samecycle = owner;
            else if (!facet->degenerate) {
                owner = facet;
                nextfacet = visible->next;
                facet->keepcentrum = True;
                facet->coplanarset = visible->coplanarset;
                facet->outsideset = visible->outsideset;
                visible->coplanarset = NULL;
                visible->outsideset = NULL;
                if (!QH_(boolT, 0x1CC)) {
                    visible->center = NULL;
                    visible->normal = NULL;
                }
                fn_1_2DBF9C(visible);
                qh num_visible--;
            }
        }
    }
    if (visible && !owner) {
        fn_1_2DBF9C(visible);
        qh num_visible--;
    }
    qh NEWfacets = False;
    qh_ONLYgood = onlygood;
    if (qh CHECKfrequently)
        fn_1_2E08E0(qh facet_list);
}

// qh_resetlists
extern "C" void fn_1_2DD3D8(boolT stats, boolT resetVisible) {
    vertexT* vertex;
    facetT *newfacet, *visible;
    int totnew = 0, totver = 0;

    if (stats) {
        FORALLvertex_(qh newvertex_list)
            totver++;
        FORALLnew_facets
            totnew++;
        zadd_(0x35C / 4, totver);
        zmax_(0x360 / 4, totver);
        zadd_(0x224 / 4, totnew);
        zmax_(0x228 / 4, totnew);
    }
    FORALLvertex_(qh newvertex_list)
        vertex->newlist = False;
    qh newvertex_list = NULL;
    FORALLnew_facets
        newfacet->newfacet = False;
    qh newfacet_list = NULL;
    if (resetVisible) {
        FORALLvisible_facets {
            visible->f.replace = NULL;
            visible->visible = False;
        }
        qh num_visible = 0;
    }
    qh visible_list = NULL;
    qh NEWfacets = False;
}

#define getid_(p) ((p) ? (int)(p)->id : -1)

// qh_printlists
extern "C" void fn_1_2DD56C(void) {
    facetT* facet;
    vertexT* vertex;
    int count = 0;

    fn_1_2BB1B4(qh ferr, lbl_1_rodata_2179C);
    for (facet = qh facet_list; facet && facet->next; facet = facet->next) {
        if (!(++count % 100))
            fn_1_2BB1B4(qh ferr, lbl_1_rodata_217B4);
        fn_1_2BB1B4(qh ferr, lbl_1_rodata_217BC, facet->id);
    }
    fn_1_2BB1B4(qh ferr, lbl_1_rodata_217C0, getid_(qh newfacet_list), getid_(qh visible_list),
                getid_(qh facet_next), getid_(qh newvertex_list));
    count = 0;
    for (vertex = qh vertex_list; vertex && vertex->next; vertex = vertex->next) {
        if (!(++count % 100))
            fn_1_2BB1B4(qh ferr, lbl_1_rodata_217B4);
        fn_1_2BB1B4(qh ferr, lbl_1_rodata_217BC, vertex->id);
    }
    fn_1_2BB1B4(qh ferr, lbl_1_rodata_21818);
}

// qh_printhashtable
extern "C" void fn_1_2DD768(void* fp) {
    facetT *facet, *neighbor;
    vertexT *vertex, **vertexp;
    int facet_i, facet_n, neighbor_i = 0, neighbor_n = 0;

    if (!qh_hash_table)
        return;
    facet = (facetT*)qh_hash_table->e[0];
    facet_n = fn_1_2E7D68(qh_hash_table);
    for (facet_i = 0; facet_i < facet_n; facet = (facetT*)qh_hash_table->e[++facet_i]) {
        if (!facet)
            continue;
        if (facet->neighbors) {
            neighbor = (facetT*)facet->neighbors->e[0];
            neighbor_n = fn_1_2E7D68(facet->neighbors);
            // 1 and 2 are qh_DUPLICATEridge and qh_MERGEridge
            for (neighbor_i = 0; neighbor_i < neighbor_n;
                 neighbor = (facetT*)facet->neighbors->e[++neighbor_i]) {
                if (!neighbor || neighbor == (facetT*)2 || neighbor == (facetT*)1)
                    break;
            }
        }
        if (neighbor_i == neighbor_n)
            continue;
        fn_1_2BB1B4(fp, lbl_1_rodata_2181C, facet_i, facet->id);
        FOREACHvertex_(facet->vertices)
            fn_1_2BB1B4(fp, lbl_1_rodata_2182C, vertex->id);
        fn_1_2BB1B4(fp, lbl_1_rodata_21834);
        if (facet->neighbors) {
            neighbor = (facetT*)facet->neighbors->e[0];
            neighbor_n = fn_1_2E7D68(facet->neighbors);
            for (neighbor_i = 0; neighbor_i < neighbor_n;
                 neighbor = (facetT*)facet->neighbors->e[++neighbor_i]) {
                int id;
                if (neighbor == (facetT*)2)
                    id = -3;
                else if (neighbor == (facetT*)1)
                    id = -2;
                else
                    id = getid_(neighbor);
                fn_1_2BB1B4(fp, lbl_1_rodata_217BC, id);
            }
        }
        fn_1_2BB1B4(fp, lbl_1_rodata_21818);
    }
}

// qh_prependfacet
extern "C" void fn_1_2DD95C(facetT* facet, facetT** facetlist) {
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

// qh_point_add; the set keeps its size + 1 in the slot after the last one
static inline void point_add(setT* set, pointT* point, void* elem) {
    int id, size;

    size = (int)set->e[set->maxsize];
    if (size)
        size--;
    else
        size = set->maxsize;
    if ((id = fn_1_2DA8F8(point)) < 0)
        fn_1_2BB1B4(qh ferr, lbl_1_rodata_21844, point);
    else if (id >= size) {
        fn_1_2BB1B4(qh ferr, lbl_1_rodata_21880, id, size);
        fn_1_2ED2D0(qh_ERRqhull, NULL, NULL);
    } else
        set->e[id] = elem;
}

// qh_pointvertex
extern "C" setT* fn_1_2DD9E8(void) {
    int numpoints = QH_(int, 0x200) + fn_1_2E7D68(qh other_points);
    setT* vertices = fn_1_2E7AEC(numpoints);
    vertexT* vertex;

    fn_1_2E6B58(vertices, 0, numpoints);
    FORALLvertices
        point_add(vertices, vertex->point, vertex);
    return vertices;
}

// qh_point_add
extern "C" void fn_1_2DDB08(setT* set, pointT* point, void* elem) {
    point_add(set, point, elem);
}

// qh_outcoplanar
extern "C" void fn_1_2DDBF4(void) {
    facetT* facet;
    pointT *point, **pointp;
    realT dist;

    for (facet = qh facet_list; facet && facet->next; facet = facet->next) {
        FOREACHsetelement_(pointT, facet->outsideset, point) {
            qh_num_outside--;
            if (qh_KEEPcoplanar || QH_(boolT, 0x1F4)) {
                fn_1_2BE5E0(point, facet, &dist);
                qhstat stats[0x288 / 4].i++;
                fn_1_2E48BC(point, facet, &dist);
            }
        }
        fn_1_2E89E4(&facet->outsideset);
    }
}

// qh_nextridge3d
extern "C" ridgeT* fn_1_2DDCC4(ridgeT* atridge, facetT* facet, vertexT** vertexp) {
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

// qh_newhashtable
extern "C" int fn_1_2DDD5C(int newsize) {
    int size = ((newsize + 1) * 2) | 1;

    for (;;) {
        if (size % 3 && size % 5)
            break;
        size += 2;
    }
    qh_hash_table = fn_1_2E84CC(size);
    fn_1_2E6B58(qh_hash_table, 0, size);
    return size;
}

// MSL __fpclassifyf and sqrtf as retail inlined them
static inline int fpclassify_f(float x) {
    switch ((*(int*)&x) & 0x7F800000) {
    case 0x7F800000: {
        if ((*(int*)&x) & 0x007FFFFF)
            return 1;
        else
            return 2;
        break;
    }
    case 0: {
        if ((*(int*)&x) & 0x007FFFFF)
            return 5;
        else
            return 3;
        break;
    }
    }
    return 4;
}

static inline float msl_sqrtf(float x) {
    if (x > 0.0f) {
        double guess = __frsqrte((double)x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        return (float)(x * guess);
    } else if (x < 0.0) {
        return *(float*)__float_nan;
    } else if (fpclassify_f(x) == 1) {
        return *(float*)__float_nan;
    }
    return x;
}

// qh_nearvertex
extern "C" vertexT* fn_1_2DDDFC(facetT* facet, pointT* point, realT* bestdistp) {
    realT bestdist = *(float*)__float_max, dist;
    vertexT *bestvertex = NULL, *vertex, **vertexp, *apex;
    coordT* center;
    facetT *neighbor, **neighborp;
    setT* vertices;
    int dim = qh hull_dim;

    if (QH_(boolT, 0x30))  // qh DELAUNAY
        dim--;
    if (facet->tricoplanar) {
        if (!qh VERTEXneighbors || !facet->center) {
            fn_1_2BB1B4(qh ferr, lbl_1_rodata_21954);
            fn_1_2ED2D0(qh_ERRqhull, NULL, NULL);
        }
        vertices = fn_1_2E7AEC(qh TEMPsize);
        apex = (vertexT*)facet->vertices->e[0];
        center = facet->center;
        FOREACHneighbor_(apex) {
            if (neighbor->center == center) {
                FOREACHvertex_(neighbor->vertices)
                    fn_1_2E99B4(&vertices, vertex);
            }
        }
    } else
        vertices = facet->vertices;
    FOREACHvertex_(vertices) {
        dist = fn_1_2C118C(vertex->point, point, -dim);
        if (dist < bestdist) {
            bestdist = dist;
            bestvertex = vertex;
        }
    }
    if (facet->tricoplanar)
        fn_1_2E7638(&vertices);
    *bestdistp = msl_sqrtf(bestdist);
    return bestvertex;
}

// qh_nearcoplanar
extern "C" void fn_1_2DE098(void) {
    facetT* facet;
    pointT *point, **pointp;
    int numpart;
    realT dist, innerplane;

    if (!qh_KEEPcoplanar && !qh_KEEPinside) {
        for (facet = qh facet_list; facet && facet->next; facet = facet->next) {
            if (facet->coplanarset)
                fn_1_2E89E4(&facet->coplanarset);
        }
    } else if (!qh_KEEPcoplanar || !qh_KEEPinside) {
        fn_1_2C1364(NULL, NULL, &innerplane);
        if (QH_(realT, 0xA80) < *(float*)__float_max * lbl_1_rodata_219D8)  // qh JOGGLEmax
            innerplane -= QH_(realT, 0xA80) * fn_80082268((double)qh hull_dim);
        numpart = 0;
        for (facet = qh facet_list; facet && facet->next; facet = facet->next) {
            if (facet->coplanarset) {
                FOREACHsetelement_(pointT, facet->coplanarset, point) {
                    numpart++;
                    fn_1_2BE5E0(point, facet, &dist);
                    if (dist < innerplane) {
                        if (!qh_KEEPinside)
                            SETref_(point) = NULL;
                    } else if (!qh_KEEPcoplanar)
                        SETref_(point) = NULL;
                }
                fn_1_2E924C(facet->coplanarset);
            }
        }
        zadd_(0x48 / 4, numpart);
    }
}
