// main_rel unit .text 0x2D13C0-0x2D30DC
//
// qhull (public source, qhull.org): io.c (qh_printafacet, qh_markvoronoi,
// qh_markkeep, qh_facetvertices, qh_eachvoronoi). qhT fields that
// include/rel/qhull.h does not name are read by offset. This retail build has
// no qh_PRINTmaple, so the print formats after "outer" are one lower.

#include "rel/qhull.h"

typedef void (*printvridgeT)(void* fp, vertexT* vertex, vertexT* vertexA, setT* centers,
                             boolT unbounded);

extern "C" {
extern const float lbl_1_rodata_1F468;   // 0.0f
extern const double lbl_1_rodata_1F470;  // 1.0
extern const char lbl_1_rodata_1F48C[];  // " %d"
extern const char lbl_1_rodata_1F490[];  // "\n"
extern const char lbl_1_rodata_1F4A0[];  // "%6.8g "
extern const double lbl_1_rodata_1F518;  // qh_INFINITE
extern const char lbl_1_rodata_1F57C[];  // "%d"
extern const char lbl_1_rodata_1F5B4[];  // "%d\n"
extern const char lbl_1_rodata_1F5C0[];  // "0\n"
extern const char lbl_1_rodata_1FA24[];  // "1 "
extern const float lbl_1_rodata_1FA40;   // 1.0f
extern const float lbl_1_rodata_1FB20;   // 0.5f
extern const char lbl_1_rodata_1FFDC[];  // "%d "
extern const char lbl_1_rodata_200D8[];  // ","
extern const char lbl_1_rodata_200DC[];  // Mathematica "Line[...]"
extern const double lbl_1_rodata_20190;  // 0.5
extern const double lbl_1_rodata_20198;  // -1.0
extern const float lbl_1_rodata_201A0;   // -1.0f
extern const char lbl_1_rodata_206CC[];
extern const char lbl_1_rodata_206E8[];
extern const char lbl_1_rodata_20734[];
extern int __float_max[];

void fn_1_2BB1B4(void* fp, const char* fmt, ...);                      // fprintf
float* fn_1_2BC2F8(float* point, facetT* facet, float dist);                 // qh_projectpoint
void fn_1_2BC47C(float* normal, int dim, int toporient, float* minnorm, int* ismin);  // qh_normalize2
void fn_1_2BE5E0(pointT* point, facetT* facet, realT* dist);           // qh_distplane
void fn_1_2C1364(facetT* facet, realT* outerplane, realT* innerplane);  // qh_outerinner
boolT fn_1_2C29D4(coordT* normal, realT* angle);                       // qh_inthresholds
float fn_1_2C3B08(int* zerodiv, float numer, float denom, float mindenom1);    // qh_divzero
void fn_1_2CBD30(void* fp, facetT* facet);                             // qh_printfacetridges
void fn_1_2CC304(void* fp, facetT* facet);                             // qh_printfacetheader
void fn_1_2CCDBC(void* fp, facetT* facet, realT* color);               // qh_printfacet4geom_simplicial
void fn_1_2CCFE0(void* fp, facetT* facet, realT* color);               // qh_printfacet4geom_nonsimplicial
void fn_1_2CD224(void* fp, facetT* facet, int notfirst);               // qh_printfacet3math
void fn_1_2CD3C8(void* fp, facetT* facet, realT* color);               // qh_printfacet3geom_simplicial
void fn_1_2CDD50(void* fp, facetT* facet, realT* color);               // qh_printfacet3geom_nonsimplicial
void fn_1_2CE510(void* fp, facetT* facet, realT* color);               // qh_printfacet2geom
void fn_1_2CF8FC(void* fp, int format, const char* string, facetT* facet);  // qh_printcenter
setT* fn_1_2D30DC(vertexT* atvertex, vertexT* vertex);                 // qh_detvridge3
int fn_1_2D4040(const void* p1, const void* p2);                       // qh_compare_facetvisit
int fn_1_2D4078(const void* p1, const void* p2);                       // qh_compare_facetmerge
int fn_1_2D4098(const void* p1, const void* p2);                       // qh_compare_facetarea
void fn_1_2D4A70(void* object, int size);                              // qh_memfree
void* fn_1_2D4B38(int size);                                           // qh_memalloc
int fn_1_2DA8F8(pointT* point);                                        // qh_pointid
void fn_1_2DC700(void);                                                // qh_vertexneighbors
setT* fn_1_2DD9E8(void);                                               // qh_pointvertex
vertexT* fn_1_2DDDFC(facetT* facet, pointT* point, realT* bestdistp);  // qh_nearvertex
setT* fn_1_2E030C(facetT* facet);                                      // qh_facet3vertex
void fn_1_2E0828(int type);                                            // qh_clearcenters
int fn_1_2E6CD8(setT** setp, void* elem);                              // qh_setunique
void fn_1_2E6D44(setT* set, int size);                                 // qh_settruncate
void fn_1_2E7638(setT** set);                                          // qh_settempfree
setT* fn_1_2E7AEC(int setsize);                                        // qh_settemp
int fn_1_2E7D68(setT* set);                                            // qh_setsize
void fn_1_2E99B4(setT** setp, void* elem);                             // qh_setappend
void fn_1_2ED2D0(int exitcode, facetT* facet, ridgeT* ridge);          // qh_errexit
void fn_8007B464(void* base, int count, int size,
                 int (*compare)(const void*, const void*));            // qsort
}

#define QH_(type, offset) (*(type*)((char*)&lbl_1_bss_673E0 + (offset)))
#define qh_CDDoutput QH_(boolT, 0x20)
#define qh_KEEParea QH_(int, 0x5C)
#define qh_KEEPmerge QH_(int, 0x68)
#define qh_KEEPminArea QH_(realT, 0x6C)
#define qh_PRINTdim QH_(int, 0xB8)
#define qh_PRINTgood QH_(boolT, 0xC0)
#define qh_PRINTneighbors QH_(boolT, 0xC8)
#define qh_printoutvar QH_(int, 0xAB0)
#define qh_printoutnum QH_(int, 0xAB4)

#define qh_REALmax (*(realT*)__float_max)

#define FORALLfacet_(facetlist) \
    if (facetlist)              \
        for (facet = (facetlist); facet && facet->next; facet = facet->next)

#define FOREACHvertexreverse12_(vertices)                                          \
    if (((vertex = NULL), vertices))                                               \
        for (vertexp = SETelemaddr_(vertices, 1, vertexT); (vertex = *vertexp) != NULL; \
             vertexp = (vertexp == SETelemaddr_(vertices, 0, vertexT)              \
                            ? SETelemaddr_(vertices, 2, vertexT)                   \
                            : (vertexp == SETelemaddr_(vertices, 1, vertexT)       \
                                   ? SETelemaddr_(vertices, 0, vertexT)            \
                                   : vertexp + 1)))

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

static inline void qh_projectdim3(coordT* source, coordT* destination) {
    int i = 0, k;

    for (k = 0; k < qh hull_dim; k++) {
        if (qh hull_dim == 4) {
            if (k != qh DROPdim)
                destination[i++] = source[k];
        } else if (k == qh DROPdim)
            destination[i++] = lbl_1_rodata_1F468;
        else
            destination[i++] = source[k];
    }
    while (i < 3)
        destination[i++] = lbl_1_rodata_1F468;
}

static inline void qh_printpointid(void* fp, int dim, pointT* point) {
    int k;

    if (!point)
        return;
    for (k = dim; k--;)
        fn_1_2BB1B4(fp, lbl_1_rodata_1F4A0, *point++);
    fn_1_2BB1B4(fp, lbl_1_rodata_1F490);
}

// qh_printafacet
extern "C" void fn_1_2D13C0(void* fp, int format, facetT* facet, boolT printall) {
    realT color[4], offset, dist, outerplane, innerplane;
    boolT zerodiv;
    coordT *point, *normp, *coordp, **pointp, *feasiblep;
    int k;
    vertexT *vertex, **vertexp;
    facetT *neighbor, **neighborp;
    ridgeT *ridge, **ridgep;
    setT* vertices;

    if (!printall && qh_skipfacet(facet))
        return;
    if (facet->visible && qh NEWfacets && format != 5)
        return;
    qh_printoutnum++;
    switch (format) {
    case 1:  // area
        if (facet->isarea) {
            fn_1_2BB1B4(fp, lbl_1_rodata_1F4A0, facet->f.area);
            fn_1_2BB1B4(fp, lbl_1_rodata_1F490);
        } else
            fn_1_2BB1B4(fp, lbl_1_rodata_1F5C0);
        break;
    case 3:  // coplanars
        fn_1_2BB1B4(fp, lbl_1_rodata_1F57C, fn_1_2E7D68(facet->coplanarset));
        FOREACHsetelement_(coordT, facet->coplanarset, point)
            fn_1_2BB1B4(fp, lbl_1_rodata_1F48C, fn_1_2DA8F8(point));
        fn_1_2BB1B4(fp, lbl_1_rodata_1F490);
        break;
    case 4:  // centrums
        fn_1_2CF8FC(fp, format, NULL, facet);
        break;
    case 5:  // facets
        fn_1_2CC304(fp, facet);
        if (facet->ridges)
            fn_1_2CBD30(fp, facet);
        break;
    case 6:  // facets_xridge
        fn_1_2CC304(fp, facet);
        break;
    case 7:  // geom
        if (!facet->normal)
            break;
        for (k = qh hull_dim; k--;) {
            color[k] = (facet->normal[k] + lbl_1_rodata_1F470) * lbl_1_rodata_20190;
            if (color[k] < lbl_1_rodata_20198)
                color[k] = lbl_1_rodata_201A0;
            if (color[k] > lbl_1_rodata_1F470)
                color[k] = lbl_1_rodata_1FA40;
        }
        qh_projectdim3(color, color);
        if (qh_PRINTdim != qh hull_dim)
            fn_1_2BC47C(color, 3, True, NULL, NULL);
        if (qh hull_dim <= 2)
            fn_1_2CE510(fp, facet, color);
        else if (qh hull_dim == 3) {
            if (facet->simplicial)
                fn_1_2CD3C8(fp, facet, color);
            else
                fn_1_2CDD50(fp, facet, color);
        } else {
            if (facet->simplicial)
                fn_1_2CCDBC(fp, facet, color);
            else
                fn_1_2CCFE0(fp, facet, color);
        }
        break;
    case 8:  // ids
        fn_1_2BB1B4(fp, lbl_1_rodata_1F5B4, facet->id);
        break;
    case 13:  // incidences
    case 16:  // off
    case 24:  // triangles
        if (qh hull_dim == 3 && format != 24) {  // qh_printfacet3vertex
            vertices = fn_1_2E030C(facet);
            if (format == 16)
                fn_1_2BB1B4(fp, lbl_1_rodata_1FFDC, fn_1_2E7D68(vertices));
            FOREACHvertex_(vertices)
                fn_1_2BB1B4(fp, lbl_1_rodata_1FFDC, fn_1_2DA8F8(vertex->point));
            fn_1_2BB1B4(fp, lbl_1_rodata_1F490);
            fn_1_2E7638(&vertices);
        } else if (facet->simplicial || qh hull_dim == 2 || format == 16) {
            // qh_printfacetNvertex_simplicial
            if (format == 16 || format == 24)
                fn_1_2BB1B4(fp, lbl_1_rodata_1FFDC, fn_1_2E7D68(facet->vertices));
            if (facet->toporient || (qh hull_dim > 2 && !facet->simplicial)) {
                FOREACHvertex_(facet->vertices)
                    fn_1_2BB1B4(fp, lbl_1_rodata_1FFDC, fn_1_2DA8F8(vertex->point));
            } else {
                FOREACHvertexreverse12_(facet->vertices)
                    fn_1_2BB1B4(fp, lbl_1_rodata_1FFDC, fn_1_2DA8F8(vertex->point));
            }
            fn_1_2BB1B4(fp, lbl_1_rodata_1F490);
        } else {  // qh_printfacetNvertex_nonsimplicial
            int id = qh_printoutvar++;
            if (facet->visible && qh NEWfacets)
                break;
            FOREACHridge_(facet->ridges) {
                if (format == 24)
                    fn_1_2BB1B4(fp, lbl_1_rodata_1FFDC, qh hull_dim);
                fn_1_2BB1B4(fp, lbl_1_rodata_1FFDC, id);
                if (ridge->top == facet) {
                    FOREACHvertex_(ridge->vertices)
                        fn_1_2BB1B4(fp, lbl_1_rodata_1FFDC, fn_1_2DA8F8(vertex->point));
                } else {
                    FOREACHvertexreverse12_(ridge->vertices)
                        fn_1_2BB1B4(fp, lbl_1_rodata_1FFDC, fn_1_2DA8F8(vertex->point));
                }
                fn_1_2BB1B4(fp, lbl_1_rodata_1F490);
            }
        }
        break;
    case 9:  // inner
        fn_1_2C1364(facet, NULL, &innerplane);
        offset = facet->offset - innerplane;
        goto LABELprintnorm;
    case 15:  // merges
        fn_1_2BB1B4(fp, lbl_1_rodata_1F5B4, facet->nummerge);
        break;
    case 11:  // normals
        offset = facet->offset;
        goto LABELprintnorm;
    case 12:  // outer
        fn_1_2C1364(facet, &outerplane, NULL);
        offset = facet->offset - outerplane;
    LABELprintnorm:
        if (!facet->normal) {
            fn_1_2BB1B4(fp, lbl_1_rodata_206CC, facet->id);
            break;
        }
        if (qh_CDDoutput)
            fn_1_2BB1B4(fp, lbl_1_rodata_1F4A0, -offset);
        // retail does not negate the normal for CDD output, unlike upstream
        for (k = 0; k < qh hull_dim; k++)
            fn_1_2BB1B4(fp, lbl_1_rodata_1F4A0, facet->normal[k]);
        if (!qh_CDDoutput)
            fn_1_2BB1B4(fp, lbl_1_rodata_1F4A0, offset);
        fn_1_2BB1B4(fp, lbl_1_rodata_1F490);
        break;
    case 14:  // mathematica
        if (qh hull_dim == 2) {  // qh_printfacet2math, qh_facet2point
            int notfirst = qh_printoutvar++;
            vertexT *vertex0, *vertex1;
            pointT *point0, *point1;

            if (facet->toporient) {
                vertex0 = (vertexT*)facet->vertices->e[0];
                vertex1 = (vertexT*)facet->vertices->e[1];
            } else {
                vertex1 = (vertexT*)facet->vertices->e[0];
                vertex0 = (vertexT*)facet->vertices->e[1];
            }
            zadd_(Zdistio, 2);
            fn_1_2BE5E0(vertex0->point, facet, &dist);
            point0 = fn_1_2BC2F8(vertex0->point, facet, dist);
            fn_1_2BE5E0(vertex1->point, facet, &dist);
            point1 = fn_1_2BC2F8(vertex1->point, facet, dist);
            if (notfirst)
                fn_1_2BB1B4(fp, lbl_1_rodata_200D8);
            fn_1_2BB1B4(fp, lbl_1_rodata_200DC, point0[0], point0[1], point1[0], point1[1]);
            fn_1_2D4A70(point1, qh normal_size);
            fn_1_2D4A70(point0, qh normal_size);
        } else
            fn_1_2CD224(fp, facet, qh_printoutvar++);
        break;
    case 10:  // neighbors
        fn_1_2BB1B4(fp, lbl_1_rodata_1F57C, fn_1_2E7D68(facet->neighbors));
        FOREACHneighbor_(facet)
            fn_1_2BB1B4(fp, lbl_1_rodata_1F48C,
                        neighbor->visitid ? neighbor->visitid - 1 : -neighbor->id);
        fn_1_2BB1B4(fp, lbl_1_rodata_1F490);
        break;
    case 18:  // pointintersect
        if (!qh feasible_point) {
            fn_1_2BB1B4(fp, lbl_1_rodata_206E8);
            fn_1_2ED2D0(1, NULL, NULL);
        }
        if (facet->offset > lbl_1_rodata_1F468)
            goto LABELprintinfinite;
        point = coordp = (coordT*)fn_1_2D4B38(qh normal_size);
        normp = facet->normal;
        feasiblep = qh feasible_point;
        if (facet->offset < -qh MINdenom) {
            for (k = qh hull_dim; k--;)
                *(coordp++) = (*(normp++) / -facet->offset) + *(feasiblep++);
        } else {
            for (k = qh hull_dim; k--;) {
                *(coordp++) =
                    fn_1_2C3B08((int*)&zerodiv, *(normp++), facet->offset, qh MINdenom_1) + *(feasiblep++);
                if (zerodiv) {
                    fn_1_2D4A70(point, qh normal_size);
                    goto LABELprintinfinite;
                }
            }
        }
        fn_1_2DA8F8(point);  // qh_printpoint; the id is unused without a label
        qh_printpointid(fp, qh hull_dim, point);
        fn_1_2D4A70(point, qh normal_size);
        break;
    LABELprintinfinite:
        for (k = qh hull_dim; k--;)
            fn_1_2BB1B4(fp, lbl_1_rodata_1F4A0, lbl_1_rodata_1F518);
        fn_1_2BB1B4(fp, lbl_1_rodata_1F490);
        break;
    case 19:  // pointnearest
        FOREACHsetelement_(coordT, facet->coplanarset, point) {
            int id, id2;
            vertex = fn_1_2DDDFC(facet, point, &dist);
            id = fn_1_2DA8F8(vertex->point);
            id2 = fn_1_2DA8F8(point);
            fn_1_2BB1B4(fp, lbl_1_rodata_20734, id, id2, facet->id, dist);
        }
        break;
    case 20:  // points
        if (qh_CDDoutput)
            fn_1_2BB1B4(fp, lbl_1_rodata_1FA24);
        fn_1_2CF8FC(fp, format, NULL, facet);
        break;
    case 25:  // vertices
        fn_1_2BB1B4(fp, lbl_1_rodata_1F57C, fn_1_2E7D68(facet->vertices));
        FOREACHvertex_(facet->vertices)
            fn_1_2BB1B4(fp, lbl_1_rodata_1F48C, fn_1_2DA8F8(vertex->point));
        fn_1_2BB1B4(fp, lbl_1_rodata_1F490);
        break;
    }
}

// qh_markvoronoi
extern "C" setT* fn_1_2D22C4(facetT* facetlist, setT* facets, boolT printall, boolT* islowerp,
                             int* numcentersp) {
    int numcenters = 0;
    facetT *facet, **facetp;
    setT* vertices;
    boolT islower = False;

    qh_printoutnum++;
    fn_1_2E0828(qh_ASvoronoi);
    fn_1_2DC700();
    vertices = fn_1_2DD9E8();
    if (qh ATinfinity)
        vertices->e[qh num_points - 1] = NULL;
    qh visit_id++;
    if (qh visit_id < (unsigned)qh num_facets)
        qh visit_id = qh num_facets;
    FORALLfacet_(facetlist) {
        if (printall || !qh_skipfacet(facet)) {
            if (!facet->upperdelaunay) {
                islower = True;
                break;
            }
        }
    }
    FOREACHsetelement_(facetT, facets, facet) {
        if (printall || !qh_skipfacet(facet)) {
            if (!facet->upperdelaunay) {
                islower = True;
                break;
            }
        }
    }
    for (facet = qh facet_list; facet && facet->next; facet = facet->next) {
        if (facet->normal && (facet->upperdelaunay == islower))
            facet->visitid = 0;
        else
            facet->visitid = qh visit_id;
        facet->seen = False;
        facet->seen2 = True;
    }
    numcenters++;  // qh_INFINITE
    FORALLfacet_(facetlist) {
        if (printall || !qh_skipfacet(facet))
            facet->visitid = numcenters++;
    }
    FOREACHsetelement_(facetT, facets, facet) {
        if (printall || !qh_skipfacet(facet))
            facet->visitid = numcenters++;
    }
    *islowerp = islower;
    *numcentersp = numcenters;
    return vertices;
}

// qh_markkeep
extern "C" void fn_1_2D27D0(facetT* facetlist) {
    facetT *facet, **facetp;
    setT* facets = fn_1_2E7AEC(qh num_facets);
    int size, count;

    FORALLfacet_(facetlist) {
        if (!facet->visible && facet->good)
            fn_1_2E99B4(&facets, facet);
    }
    size = fn_1_2E7D68(facets);
    if (qh_KEEParea) {
        fn_8007B464(SETaddr_(facets, facetT), size, sizeof(facetT*), fn_1_2D4098);
        if ((count = size - qh_KEEParea) > 0) {
            FOREACHsetelement_(facetT, facets, facet) {
                facet->good = False;
                if (--count == 0)
                    break;
            }
        }
    }
    if (qh_KEEPmerge) {
        fn_8007B464(SETaddr_(facets, facetT), size, sizeof(facetT*), fn_1_2D4078);
        if ((count = size - qh_KEEPmerge) > 0) {
            FOREACHsetelement_(facetT, facets, facet) {
                facet->good = False;
                if (--count == 0)
                    break;
            }
        }
    }
    if (qh_KEEPminArea < qh_REALmax * lbl_1_rodata_1FB20) {
        FOREACHsetelement_(facetT, facets, facet) {
            if (!facet->isarea || facet->f.area < qh_KEEPminArea)
                facet->good = False;
        }
    }
    fn_1_2E7638(&facets);
    count = 0;
    FORALLfacet_(facetlist) {
        if (facet->good)
            count++;
    }
    qh num_good = count;
}

// qh_facetvertices
extern "C" setT* fn_1_2D2A2C(facetT* facetlist, setT* facets, boolT allfacets) {
    setT* vertices;
    facetT *facet, **facetp;
    vertexT *vertex, **vertexp;

    qh vertex_visit++;
    if (facetlist == qh facet_list && allfacets && !facets) {
        vertices = fn_1_2E7AEC(qh num_vertices);
        FORALLvertices {
            vertex->visitid = qh vertex_visit;
            fn_1_2E99B4(&vertices, vertex);
        }
    } else {
        vertices = fn_1_2E7AEC(qh TEMPsize);
        FORALLfacet_(facetlist) {
            if (!allfacets && qh_skipfacet(facet))
                continue;
            FOREACHvertex_(facet->vertices) {
                if (vertex->visitid != qh vertex_visit) {
                    vertex->visitid = qh vertex_visit;
                    fn_1_2E99B4(&vertices, vertex);
                }
            }
        }
    }
    FOREACHsetelement_(facetT, facets, facet) {
        if (!allfacets && qh_skipfacet(facet))
            continue;
        FOREACHvertex_(facet->vertices) {
            if (vertex->visitid != qh vertex_visit) {
                vertex->visitid = qh vertex_visit;
                fn_1_2E99B4(&vertices, vertex);
            }
        }
    }
    return vertices;
}

// qh_detvridge
static inline setT* qh_detvridge(vertexT* vertex) {
    setT* centers = fn_1_2E7AEC(qh TEMPsize);
    setT* tricenters = fn_1_2E7AEC(qh TEMPsize);
    facetT *neighbor, **neighborp;
    boolT firstinf = True;

    FOREACHneighbor_(vertex) {
        if (neighbor->seen) {
            if (neighbor->visitid) {
                if (!neighbor->tricoplanar || fn_1_2E6CD8(&tricenters, neighbor->center))
                    fn_1_2E99B4(&centers, neighbor);
            } else if (firstinf) {
                firstinf = False;
                fn_1_2E99B4(&centers, neighbor);
            }
        }
    }
    fn_8007B464(SETaddr_(centers, facetT), fn_1_2E7D68(centers), sizeof(facetT*), fn_1_2D4040);
    fn_1_2E7638(&tricenters);
    return centers;
}

// qh_eachvoronoi; innerouter: 0 all, 1 inner, 2 outer
extern "C" int fn_1_2D2D44(void* fp, printvridgeT printvridge, vertexT* atvertex, boolT visitall,
                           int innerouter, boolT inorder) {
    boolT unbounded;
    int count;
    facetT *neighbor, **neighborp, *neighborA, **neighborAp;
    setT* centers;
    setT* tricenters = fn_1_2E7AEC(qh TEMPsize);
    vertexT *vertex, **vertexp;
    boolT firstinf;
    unsigned int numfacets = (unsigned int)qh num_facets;
    int totridges = 0;

    qh vertex_visit++;
    atvertex->seen = True;
    if (visitall) {
        FORALLvertices
            vertex->seen = False;
    }
    FOREACHneighbor_(atvertex) {
        if (neighbor->visitid < numfacets)
            neighbor->seen = True;
    }
    FOREACHneighbor_(atvertex) {
        if (neighbor->seen) {
            FOREACHvertex_(neighbor->vertices) {
                if (vertex->visitid != qh vertex_visit && !vertex->seen) {
                    vertex->visitid = qh vertex_visit;
                    count = 0;
                    firstinf = True;
                    fn_1_2E6D44(tricenters, 0);
                    FOREACHsetelement_(facetT, vertex->neighbors, neighborA) {
                        if (neighborA->seen) {
                            if (neighborA->visitid) {
                                if (!neighborA->tricoplanar ||
                                    fn_1_2E6CD8(&tricenters, neighborA->center))
                                    count++;
                            } else if (firstinf) {
                                count++;
                                firstinf = False;
                            }
                        }
                    }
                    if (count >= qh hull_dim - 1) {
                        if (firstinf) {
                            if (innerouter == 2)
                                continue;
                            unbounded = False;
                        } else {
                            if (innerouter == 1)
                                continue;
                            unbounded = True;
                        }
                        totridges++;
                        if (printvridge) {
                            if (inorder && qh hull_dim == 3 + 1)
                                centers = fn_1_2D30DC(atvertex, vertex);
                            else
                                centers = qh_detvridge(vertex);
                            (*printvridge)(fp, atvertex, vertex, centers, unbounded);
                            fn_1_2E7638(&centers);
                        }
                    }
                }
            }
        }
    }
    FOREACHneighbor_(atvertex)
        neighbor->seen = False;
    fn_1_2E7638(&tricenters);
    return totridges;
}
