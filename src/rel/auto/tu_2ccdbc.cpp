// main_rel unit .text 0x2CCDBC-0x2CE9AC
// qhull (public source): the Geomview and Maple print routines of io.c for
// 2-d, 3-d and 4-d facets.

#include "rel/qhull.h"

typedef void FILE;

struct Color {
    realT v[3];
};

extern "C" {
double fn_80082268(double x);  // sqrt
void fn_1_2BB1B4(FILE* fp, const char* fmt, ...);
pointT* fn_1_2BC2F8(pointT* point, facetT* facet, realT dist);       // qh_projectpoint
void fn_1_2BE5E0(pointT* point, facetT* facet, realT* dist);         // qh_distplane
void fn_1_2C1364(facetT* facet, realT* outerplane, realT* innerplane);  // qh_outerinner
void fn_1_2CAFFC(FILE* fp, facetT* facet1, facetT* facet2, setT* vertices, realT* color);
void fn_1_2D4A70(void* object, int size);  // qh_memfree
int fn_1_2DA8F8(pointT* point);            // qh_pointid
setT* fn_1_2E030C(facetT* facet);          // qh_facet3vertex
void fn_1_2E7638(setT** set);              // qh_settempfree
setT* fn_1_2E7AEC(int setsize);            // qh_settemp
int fn_1_2E7D68(setT* set);                // qh_setsize
setT* fn_1_2E8110(setT* set, int size, int nth, int prepend);  // qh_setnew_delnthsorted
void fn_1_2E89E4(setT** setp);             // qh_setfree
void fn_1_2E99B4(setT** setp, void* elem);  // qh_setappend

extern const Color lbl_1_rodata_1F324;  // black
extern const Color lbl_1_rodata_1F330;  // green
extern const Color lbl_1_rodata_1F33C;  // black
extern const Color lbl_1_rodata_1F348;  // green
extern const float lbl_1_rodata_1F468;  // 0.0
extern const double lbl_1_rodata_1F470;  // 1.0
extern const char lbl_1_rodata_1F490[];
extern const double lbl_1_rodata_1F4F8;  // 0.0
extern const char lbl_1_rodata_1F94C[];
extern const char lbl_1_rodata_1F954[];
extern const double lbl_1_rodata_1F9C0;  // 1e-3
extern const char lbl_1_rodata_1F9C8[];
extern const char lbl_1_rodata_1F9D8[];
extern const char lbl_1_rodata_1F9E8[];
extern const char lbl_1_rodata_1FAE4[];
extern const float lbl_1_rodata_1FB20;
extern const char lbl_1_rodata_1FFDC[];
extern const char lbl_1_rodata_1FFE0[];
extern const char lbl_1_rodata_20004[];
extern const char lbl_1_rodata_20020[];
extern const char lbl_1_rodata_2003C[];
extern const char lbl_1_rodata_20050[];
extern const char lbl_1_rodata_20068[];
extern const char lbl_1_rodata_2006C[];
extern const char lbl_1_rodata_20078[];
extern const char lbl_1_rodata_20094[];
extern const double lbl_1_rodata_20098;  // qh_GEOMepsilon
extern const float lbl_1_rodata_200A0;   // 2.0
extern const char lbl_1_rodata_200A4[];
extern const char lbl_1_rodata_200B8[];
extern const char lbl_1_rodata_200BC[];
extern const char lbl_1_rodata_20108[];
extern const char lbl_1_rodata_20120[];
extern int __float_max[];
}

#define fprintf fn_1_2BB1B4
#define REALmax (*(const float*)__float_max)

// qhT fields not named in qhull.h
#define QH_(type, off) (*(type*)((char*)&lbl_1_bss_673E0 + (off)))
#define DOintersections QH_(boolT, 0x34)
#define PRINTcoplanar QH_(boolT, 0xB4)
#define PRINTinner QH_(boolT, 0xC4)
#define PRINTnoplanes QH_(boolT, 0xCC)
#define PRINTouter QH_(boolT, 0xD4)
#define PRINTridges QH_(boolT, 0x14C)
#define PRINTspheres QH_(boolT, 0x150)
#define PRINTtransparent QH_(boolT, 0x15C)
#define PRINTradius QH_(realT, 0xAA8)
#define printoutvar QH_(int, 0xAB0)

static inline void geomplanes(facetT* facet, realT* outerplane, realT* innerplane)
{
    realT radius;

    if (qh MERGING || qh JOGGLEmax < REALmax * lbl_1_rodata_1FB20) {
        fn_1_2C1364(facet, outerplane, innerplane);
        radius = PRINTradius;
        if (qh JOGGLEmax < REALmax * lbl_1_rodata_1FB20)
            radius -= qh JOGGLEmax * fn_80082268(qh hull_dim);
        *outerplane += radius;
        *innerplane -= radius;
        if (PRINTcoplanar || PRINTspheres) {
            *outerplane += lbl_1_rodata_20098 * qh MAXabs_coord;
            *innerplane -= lbl_1_rodata_20098 * qh MAXabs_coord;
        }
    } else
        *innerplane = *outerplane = lbl_1_rodata_1F468;
}

#define PRINT_OUTER() (PRINTouter || (!PRINTnoplanes && !PRINTinner))
#define PRINT_INNER(outerplane, innerplane)                                             \
    (PRINTinner || (!PRINTnoplanes && !PRINTouter &&                                    \
                    (outerplane) - (innerplane) >                                       \
                        lbl_1_rodata_200A0 * qh MAXabs_coord * lbl_1_rodata_20098))

static inline void projectdim3(pointT* source, pointT* destination)
{
    int i, k;

    for (i = k = 0; k < qh hull_dim; k++) {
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

static inline void printline3geom(FILE* fp, pointT* pointA, pointT* pointB, realT* color)
{
    int k;
    realT pA[4], pB[4];

    projectdim3(pointA, pA);
    projectdim3(pointB, pB);
    if (__fabs(pA[0] - pB[0]) > lbl_1_rodata_1F9C0 || __fabs(pA[1] - pB[1]) > lbl_1_rodata_1F9C0 ||
        __fabs(pA[2] - pB[2]) > lbl_1_rodata_1F9C0) {
        fprintf(fp, lbl_1_rodata_1F9C8);
        for (k = 0; k < 3; k++)
            fprintf(fp, lbl_1_rodata_1F94C, pB[k]);
        fprintf(fp, lbl_1_rodata_1F954, fn_1_2DA8F8(pointB));
    } else
        fprintf(fp, lbl_1_rodata_1F9D8);
    for (k = 0; k < 3; k++)
        fprintf(fp, lbl_1_rodata_1F94C, pA[k]);
    fprintf(fp, lbl_1_rodata_1F954, fn_1_2DA8F8(pointA));
    fprintf(fp, lbl_1_rodata_1F9E8, color[0], color[1], color[2]);
}

extern "C" void fn_1_2CDB44(FILE* fp, setT* points, facetT* facet, realT offset, realT* color);

// qh_printfacet4geom_simplicial
extern "C" void fn_1_2CCDBC(FILE* fp, facetT* facet, realT* color)
{
    setT* vertices;
    facetT *neighbor, **neighborp;
    vertexT *vertex, **vertexp;
    int k;

    facet->visitid = qh visit_id;
    if (PRINTnoplanes || (facet->visible && qh NEWfacets))
        return;
    FOREACHneighbor_(facet) {
        if (neighbor->visitid == qh visit_id)
            continue;
        if (PRINTtransparent && !neighbor->good)
            continue;
        vertices = fn_1_2E8110(facet->vertices, qh hull_dim, SETindex_(facet->neighbors, neighbor), 0);
        if (DOintersections)
            fn_1_2CAFFC(fp, facet, neighbor, vertices, color);
        else {
            if (qh DROPdim >= 0)
                fprintf(fp, lbl_1_rodata_1FFE0, facet->id, neighbor->id);
            else {
                printoutvar++;
                fprintf(fp, lbl_1_rodata_20004, facet->id, neighbor->id);
            }
            FOREACHvertex_(vertices) {
                for (k = 0; k < qh hull_dim; k++) {
                    if (k != qh DROPdim)
                        fprintf(fp, lbl_1_rodata_1F94C, vertex->point[k]);
                }
                fprintf(fp, lbl_1_rodata_1F490);
            }
            if (qh DROPdim >= 0)
                fprintf(fp, lbl_1_rodata_20020, color[0], color[1], color[2]);
        }
        fn_1_2E89E4(&vertices);
    }
}

// qh_printfacet4geom_nonsimplicial
extern "C" void fn_1_2CCFE0(FILE* fp, facetT* facet, realT* color)
{
    facetT* neighbor;
    ridgeT *ridge, **ridgep;
    vertexT *vertex, **vertexp;
    pointT* point;
    int k;
    realT dist;

    facet->visitid = qh visit_id;
    if (PRINTnoplanes || (facet->visible && qh NEWfacets))
        return;
    FOREACHridge_(facet->ridges) {
        neighbor = otherfacet_(ridge, facet);
        if (neighbor->visitid == qh visit_id)
            continue;
        if (PRINTtransparent && !neighbor->good)
            continue;
        if (DOintersections)
            fn_1_2CAFFC(fp, facet, neighbor, ridge->vertices, color);
        else {
            if (qh DROPdim >= 0)
                fprintf(fp, lbl_1_rodata_2003C, facet->id);
            else {
                printoutvar++;
                fprintf(fp, lbl_1_rodata_20050, ridge->id, facet->id, neighbor->id);
            }
            FOREACHvertex_(ridge->vertices) {
                zinc_(Zdistio);
                fn_1_2BE5E0(vertex->point, facet, &dist);
                point = fn_1_2BC2F8(vertex->point, facet, dist);
                for (k = 0; k < qh hull_dim; k++) {
                    if (k != qh DROPdim)
                        fprintf(fp, lbl_1_rodata_1F94C, point[k]);
                }
                fprintf(fp, lbl_1_rodata_1F490);
                fn_1_2D4A70(point, qh normal_size);
            }
            if (qh DROPdim >= 0)
                fprintf(fp, lbl_1_rodata_20020, color[0], color[1], color[2]);
        }
    }
}

// qh_printfacet3math
extern "C" void fn_1_2CD224(FILE* fp, facetT* facet, int notfirst)
{
    vertexT *vertex, **vertexp;
    setT *points, *vertices;
    pointT *point, **pointp, *projpt;
    boolT firstpoint = True;
    realT dist;

    if (notfirst)
        fprintf(fp, lbl_1_rodata_20068);
    vertices = fn_1_2E030C(facet);
    points = fn_1_2E7AEC(fn_1_2E7D68(vertices));
    FOREACHvertex_(vertices) {
        zinc_(Zdistio);
        fn_1_2BE5E0(vertex->point, facet, &dist);
        projpt = fn_1_2BC2F8(vertex->point, facet, dist);
        fn_1_2E99B4(&points, projpt);
    }
    fprintf(fp, lbl_1_rodata_2006C);
    FOREACHsetelement_(pointT, points, point) {
        if (firstpoint)
            firstpoint = False;
        else
            fprintf(fp, lbl_1_rodata_20068);
        fprintf(fp, lbl_1_rodata_20078, point[0], point[1], point[2]);
    }
    FOREACHsetelement_(pointT, points, point)
        fn_1_2D4A70(point, qh normal_size);
    fn_1_2E7638(&points);
    fn_1_2E7638(&vertices);
    fprintf(fp, lbl_1_rodata_20094);
}

// qh_printfacet3geom_simplicial
extern "C" void fn_1_2CD3C8(FILE* fp, facetT* facet, realT* color)
{
    setT *points, *vertices;
    vertexT *vertex, **vertexp, *vertexA, *vertexB;
    facetT *neighbor, **neighborp;
    realT outerplane, innerplane;
    Color black = lbl_1_rodata_1F33C, green = lbl_1_rodata_1F348;
    int k;

    geomplanes(facet, &outerplane, &innerplane);
    vertices = fn_1_2E030C(facet);
    points = fn_1_2E7AEC(qh TEMPsize);
    FOREACHvertex_(vertices)
        fn_1_2E99B4(&points, vertex->point);
    if (PRINT_OUTER())
        fn_1_2CDB44(fp, points, facet, outerplane, color);
    if (PRINT_INNER(outerplane, innerplane)) {
        for (k = 3; k--;)
            color[k] = lbl_1_rodata_1F470 - color[k];
        fn_1_2CDB44(fp, points, facet, innerplane, color);
    }
    fn_1_2E7638(&points);
    fn_1_2E7638(&vertices);
    if ((DOintersections || PRINTridges) && (!facet->visible || !qh NEWfacets)) {
        facet->visitid = qh visit_id;
        FOREACHneighbor_(facet) {
            if (neighbor->visitid != qh visit_id) {
                vertices = fn_1_2E8110(facet->vertices, qh hull_dim,
                                       SETindex_(facet->neighbors, neighbor), 0);
                if (DOintersections)
                    fn_1_2CAFFC(fp, facet, neighbor, vertices, black.v);
                if (PRINTridges) {
                    vertexA = SETfirstt_(vertices, vertexT);
                    vertexB = (vertexT*)vertices->e[1];
                    printline3geom(fp, vertexA->point, vertexB->point, green.v);
                }
                fn_1_2E89E4(&vertices);
            }
        }
    }
}

// qh_printfacet3geom_points
extern "C" void fn_1_2CDB44(FILE* fp, setT* points, facetT* facet, realT offset, realT* color)
{
    int k, n = fn_1_2E7D68(points), i;
    pointT *point, **pointp;
    setT* printpoints;

    fprintf(fp, lbl_1_rodata_200A4, n, facet->id);
    if (lbl_1_rodata_1F4F8 != offset) {
        printpoints = fn_1_2E7AEC(n);
        FOREACHsetelement_(pointT, points, point)
            fn_1_2E99B4(&printpoints, fn_1_2BC2F8(point, facet, -offset));
    } else
        printpoints = points;
    FOREACHsetelement_(pointT, printpoints, point) {
        for (k = 0; k < qh hull_dim; k++) {
            if (k == qh DROPdim)
                fprintf(fp, lbl_1_rodata_200B8);
            else
                fprintf(fp, lbl_1_rodata_1F94C, point[k]);
        }
        if (printpoints != points)
            fn_1_2D4A70(point, qh normal_size);
        fprintf(fp, lbl_1_rodata_1F490);
    }
    if (printpoints != points)
        fn_1_2E7638(&printpoints);
    fprintf(fp, lbl_1_rodata_1FFDC, n);
    for (i = 0; i < n; i++)
        fprintf(fp, lbl_1_rodata_1FFDC, i);
    fprintf(fp, lbl_1_rodata_200BC, color[0], color[1], color[2]);
}

// qh_printfacet3geom_nonsimplicial
extern "C" void fn_1_2CDD50(FILE* fp, facetT* facet, realT* color)
{
    ridgeT *ridge, **ridgep;
    setT *projectedpoints, *vertices;
    vertexT *vertex, **vertexp, *vertexA, *vertexB;
    pointT *point, **pointp;
    facetT* neighbor;
    realT dist, outerplane, innerplane;
    int k;
    Color black = lbl_1_rodata_1F324, green = lbl_1_rodata_1F330;

    geomplanes(facet, &outerplane, &innerplane);
    vertices = fn_1_2E030C(facet);
    projectedpoints = fn_1_2E7AEC(fn_1_2E7D68(vertices));
    FOREACHvertex_(vertices) {
        zinc_(Zdistio);
        fn_1_2BE5E0(vertex->point, facet, &dist);
        fn_1_2E99B4(&projectedpoints, fn_1_2BC2F8(vertex->point, facet, dist));
    }
    if (PRINT_OUTER())
        fn_1_2CDB44(fp, projectedpoints, facet, outerplane, color);
    if (PRINT_INNER(outerplane, innerplane)) {
        for (k = 3; k--;)
            color[k] = lbl_1_rodata_1F470 - color[k];
        fn_1_2CDB44(fp, projectedpoints, facet, innerplane, color);
    }
    FOREACHsetelement_(pointT, projectedpoints, point)
        fn_1_2D4A70(point, qh normal_size);
    fn_1_2E7638(&projectedpoints);
    fn_1_2E7638(&vertices);
    if ((DOintersections || PRINTridges) && (!facet->visible || !qh NEWfacets)) {
        facet->visitid = qh visit_id;
        FOREACHridge_(facet->ridges) {
            neighbor = otherfacet_(ridge, facet);
            if (neighbor->visitid != qh visit_id) {
                if (DOintersections)
                    fn_1_2CAFFC(fp, facet, neighbor, ridge->vertices, black.v);
                if (PRINTridges) {
                    vertexA = SETfirstt_(ridge->vertices, vertexT);
                    vertexB = (vertexT*)ridge->vertices->e[1];
                    printline3geom(fp, vertexA->point, vertexB->point, green.v);
                }
            }
        }
    }
}

// qh_printfacet2geom_points
static inline void printfacet2geom_points(FILE* fp, pointT* point1, pointT* point2, facetT* facet,
                                          realT offset, realT* color)
{
    pointT *p1 = point1, *p2 = point2;

    fprintf(fp, lbl_1_rodata_20108, facet->id);
    if (lbl_1_rodata_1F4F8 != offset) {
        p1 = fn_1_2BC2F8(p1, facet, -offset);
        p2 = fn_1_2BC2F8(p2, facet, -offset);
    }
    fprintf(fp, lbl_1_rodata_20120, p1[0], p1[1], lbl_1_rodata_1F4F8, p2[0], p2[1], lbl_1_rodata_1F4F8);
    if (lbl_1_rodata_1F4F8 != offset) {
        fn_1_2D4A70(p1, qh normal_size);
        fn_1_2D4A70(p2, qh normal_size);
    }
    fprintf(fp, lbl_1_rodata_1FAE4, color[0], color[1], color[2]);
}

// qh_printfacet2geom
extern "C" void fn_1_2CE510(FILE* fp, facetT* facet, realT* color)
{
    vertexT *vertex1, *vertex0;
    pointT *point0, *point1;
    realT innerplane, outerplane, dist;
    int k;

    // qh_facet2point
    if (facet->toporient) {
        vertex0 = SETfirstt_(facet->vertices, vertexT);
        vertex1 = (vertexT*)facet->vertices->e[1];
    } else {
        vertex1 = SETfirstt_(facet->vertices, vertexT);
        vertex0 = (vertexT*)facet->vertices->e[1];
    }
    zadd_(Zdistio, 2);
    fn_1_2BE5E0(vertex0->point, facet, &dist);
    point0 = fn_1_2BC2F8(vertex0->point, facet, dist);
    fn_1_2BE5E0(vertex1->point, facet, &dist);
    point1 = fn_1_2BC2F8(vertex1->point, facet, dist);

    geomplanes(facet, &outerplane, &innerplane);
    if (PRINT_OUTER())
        printfacet2geom_points(fp, point0, point1, facet, outerplane, color);
    if (PRINT_INNER(outerplane, innerplane)) {
        for (k = 3; k--;)
            color[k] = lbl_1_rodata_1F470 - color[k];
        printfacet2geom_points(fp, point0, point1, facet, innerplane, color);
    }
    fn_1_2D4A70(point1, qh normal_size);
    fn_1_2D4A70(point0, qh normal_size);
}
