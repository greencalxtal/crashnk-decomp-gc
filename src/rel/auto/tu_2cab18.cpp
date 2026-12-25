// main_rel unit .text 0x2CAB18-0x2CCDBC
// qhull (public source, io.c): qh_printpoints_out, qh_printhyperplaneintersection,
// qh_printfacets, qh_printridges and qh_printfacetheader.

#include "rel/qhull.h"

typedef void FILE;
typedef void (*printvridgeT)(FILE* fp, vertexT* vertex, vertexT* vertexA, setT* centers);

// qh_PRINT of this version (no qh_PRINTmaple-era entry before qh_PRINToff as in 2003.1)
enum {
    qh_PRINTnone = 0,
    qh_PRINTaverage = 2,
    qh_PRINTcentrums = 4,
    qh_PRINTfacets = 5,
    qh_PRINTgeom = 7,
    qh_PRINTinner = 9,
    qh_PRINTouter = 12,
    qh_PRINToff = 16,
    qh_PRINToptions = 17,
    qh_PRINTpointintersect = 18,
    qh_PRINTpoints = 20,
    qh_PRINTqhull = 21,
    qh_PRINTsize = 22,
    qh_PRINTsummary = 23,
    qh_PRINTvertices = 25,
    qh_PRINTvneighbors = 26,
    qh_PRINTextremes = 27
};

enum { qh_RIDGEall = 0, qh_RIDGEinner, qh_RIDGEouter };

#define qh_DUPLICATEridge ((facetT*)1)
#define qh_MERGEridge ((facetT*)2)
#define FOREACHfacet_(facets) FOREACHsetelement_(facetT, facets, facet)

extern "C" {
void fn_1_2BB1AC(const char* string, FILE* fp);
void fn_1_2BB1B4(FILE* fp, const char* fmt, ...);
void* fn_1_2BD100(setT* vertices);
float fn_1_2BD21C(coordT* a, coordT* b);
void fn_1_2BE5E0(pointT* point, facetT* facet, realT* dist);
void fn_1_2C0FD0(FILE* fp, const char* string, setT* points);
void fn_1_2C1364(facetT* facet, realT* outerplane, realT* innerplane);
boolT fn_1_2C29D4(coordT* normal, realT* angle);
float fn_1_2C3B08(int* zerodiv, float numer, float denom, float mindenom1);
void fn_1_2C9948(FILE* fp, vertexT* vertex, vertexT* vertexA, setT* centers);
void fn_1_2C9A24(FILE* fp, vertexT* vertex, vertexT* vertexA, setT* centers);
void fn_1_2C9B18(FILE* fp, int format, facetT* facetlist, setT* facets, boolT printall);
void fn_1_2CA188(FILE* fp, facetT* facetlist, setT* facets, boolT printall);
void fn_1_2CE9FC(FILE* fp, facetT* facetlist, setT* facets, boolT printall);
void fn_1_2CEB64(FILE* fp, facetT* facetlist, setT* facets, boolT printall);
void fn_1_2CF0AC(FILE* fp, int format, facetT* facetlist, setT* facets, boolT printall);
void fn_1_2CF8FC(FILE* fp, int format, const char* string, facetT* facet);
void fn_1_2CFAEC(FILE* fp, int format, facetT* facetlist, setT* facets, boolT printall);
void fn_1_2D13C0(FILE* fp, int format, facetT* facet, boolT printall);
setT* fn_1_2D22C4(facetT* facetlist, setT* facets, boolT printall, boolT* islower, int* numcenters);
setT* fn_1_2D2A2C(facetT* facetlist, setT* facets, boolT printall);
int fn_1_2D2D44(FILE* fp, printvridgeT printvridge, vertexT* atvertex, boolT visitall, int innerouter,
                boolT inorder);
void fn_1_2D3CDC(facetT* facetlist, setT* facets, boolT printall, int* numfacets, int* numsimplicial,
                 int* totneighbors, int* numridges, int* numcoplanars, int* numtricoplanars);
void fn_1_2D4A70(void* object, int size);
int fn_1_2DA8F8(pointT* point);
ridgeT* fn_1_2DDCC4(ridgeT* atridge, facetT* facet, vertexT** vertexp);
void fn_1_2E6B58(setT* set, int idx, int size);
void fn_1_2E7638(setT** set);
setT* fn_1_2E7AEC(int setsize);
int fn_1_2E7D68(setT* set);
void* fn_1_2E85C8(setT* set);
void fn_1_2ED2D0(int exitcode, facetT* facet, ridgeT* ridge);

extern char lbl_1_data_38BA8[];  // qh_version
extern const char lbl_1_rodata_1F490[];
extern const char lbl_1_rodata_1F4A0[];
extern const char lbl_1_rodata_1F5B4[];
extern const char lbl_1_rodata_1F5C4[];
extern const char lbl_1_rodata_1F62C[];
extern const char lbl_1_rodata_1F634[];
extern const char lbl_1_rodata_1F968[];
extern const char lbl_1_rodata_1F974[];
extern const char lbl_1_rodata_1F97C[];
extern const char lbl_1_rodata_1F988[];
extern const char lbl_1_rodata_1F9A0[];
extern const char lbl_1_rodata_1FA00[];
extern const char lbl_1_rodata_1FA1C[];
extern const char lbl_1_rodata_1FA24[];
extern const char lbl_1_rodata_1FA28[];
extern const char lbl_1_rodata_1FA30[];
extern const char lbl_1_rodata_1FA38[];
extern const char lbl_1_rodata_1FA44[];
extern const char lbl_1_rodata_1FA58[];
extern const char lbl_1_rodata_1FA64[];
extern const char lbl_1_rodata_1FA88[];
extern const char lbl_1_rodata_1FAA0[];
extern const char lbl_1_rodata_1FABC[];
extern const char lbl_1_rodata_1FAD4[];
extern const char lbl_1_rodata_1FAE4[];
extern const char lbl_1_rodata_1FAFC[];
extern const char lbl_1_rodata_1FB24[];
extern const char lbl_1_rodata_1FB8C[];
extern const char lbl_1_rodata_1FB94[];
extern const char lbl_1_rodata_1FBB8[];
extern const char lbl_1_rodata_1FBC4[];
extern const char lbl_1_rodata_1FBCC[];
extern const char lbl_1_rodata_1FBF0[];
extern const char lbl_1_rodata_1FC00[];
extern const char lbl_1_rodata_1FC24[];
extern const char lbl_1_rodata_1FC2C[];
extern const char lbl_1_rodata_1FC3C[];
extern const char lbl_1_rodata_1FC50[];
extern const char lbl_1_rodata_1FC60[];
extern const char lbl_1_rodata_1FC74[];
extern const char lbl_1_rodata_1FC80[];
extern const char lbl_1_rodata_1FC88[];
extern const char lbl_1_rodata_1FC98[];
extern const char lbl_1_rodata_1FCA0[];
extern const char lbl_1_rodata_1FCA8[];
extern const char lbl_1_rodata_1FCB4[];
extern const char lbl_1_rodata_1FCC4[];
extern const char lbl_1_rodata_1FCD4[];
extern const char lbl_1_rodata_1FCE0[];
extern const char lbl_1_rodata_1FCE8[];
extern const char lbl_1_rodata_1FCF0[];
extern const char lbl_1_rodata_1FCF8[];
extern const char lbl_1_rodata_1FD04[];
extern const char lbl_1_rodata_1FD14[];
extern const char lbl_1_rodata_1FD24[];
extern const char lbl_1_rodata_1FD30[];
extern const char lbl_1_rodata_1FD40[];
extern const char lbl_1_rodata_1FD50[];
extern const char lbl_1_rodata_1FD5C[];
extern const char lbl_1_rodata_1FD68[];
extern const char lbl_1_rodata_1FD78[];
extern const char lbl_1_rodata_1FD84[];
extern const char lbl_1_rodata_1FD90[];
extern const char lbl_1_rodata_1FDA4[];
extern const char lbl_1_rodata_1FDBC[];
extern const char lbl_1_rodata_1FDE8[];
extern const char lbl_1_rodata_1FE18[];
extern const char lbl_1_rodata_1FE34[];
extern const char lbl_1_rodata_1FE48[];
extern const char lbl_1_rodata_1FE58[];
extern const char lbl_1_rodata_1FE70[];
extern const char lbl_1_rodata_1FE80[];
extern const char lbl_1_rodata_1FE9C[];
extern const char lbl_1_rodata_1FEC0[];
extern const char lbl_1_rodata_1FEC8[];
extern const char lbl_1_rodata_1FEDC[];
extern const char lbl_1_rodata_1FEFC[];
extern const char lbl_1_rodata_1FF08[];
extern const char lbl_1_rodata_1FF28[];
extern const char lbl_1_rodata_1FF4C[];
extern const char lbl_1_rodata_1FF60[];
extern const char lbl_1_rodata_1FF80[];
extern const char lbl_1_rodata_1FFA0[];
extern const char lbl_1_rodata_1FFB0[];
extern const char lbl_1_rodata_1FFCC[];
extern const char lbl_1_rodata_1FFD4[];

void fn_1_2CAB18(FILE* fp, facetT* facetlist, setT* facets, boolT printall);
}

// qh_skipfacet
static inline boolT skipfacet(facetT* facet)
{
    facetT *neighbor, **neighborp;

    if (qh PRINTneighbors) {
        if (facet->good)
            return !qh PRINTgood;
        FOREACHneighbor_(facet) {
            if (neighbor->good)
                return False;
        }
        return True;
    } else if (qh PRINTgood)
        return !facet->good;
    else if (!facet->normal)
        return True;
    return !fn_1_2C29D4(facet->normal, NULL);
}

// qh_printpointid without a string
static inline void printpoint(FILE* fp, pointT* point)
{
    int k;
    realT r;

    fn_1_2DA8F8(point);
    if (!point)
        return;
    for (k = qh hull_dim; k--;) {
        r = *point++;
        fn_1_2BB1B4(fp, lbl_1_rodata_1F4A0, r);
    }
    fn_1_2BB1B4(fp, lbl_1_rodata_1F490);
}

// qh_printpoint
static inline void printpoint_str(FILE* fp, const char* string, pointT* point)
{
    int id = fn_1_2DA8F8(point);
    int k;
    realT r;

    if (!point)
        return;
    fn_1_2BB1AC(string, fp);
    if (id != -1)
        fn_1_2BB1B4(fp, lbl_1_rodata_1FA30, id);
    for (k = qh hull_dim; k--;) {
        r = *point++;
        fn_1_2BB1B4(fp, lbl_1_rodata_1FA38, r);
    }
    fn_1_2BB1B4(fp, lbl_1_rodata_1F490);
}

// qh_printvertices
static inline void printvertices(FILE* fp, const char* string, setT* vertices)
{
    vertexT *vertex, **vertexp;

    fn_1_2BB1AC(string, fp);
    FOREACHvertex_(vertices)
        fn_1_2BB1B4(fp, lbl_1_rodata_1F5C4, fn_1_2DA8F8(vertex->point), vertex->id);
    fn_1_2BB1B4(fp, lbl_1_rodata_1F490);
}

// qh_printridge
static inline void printridge(FILE* fp, ridgeT* ridge)
{
    fn_1_2BB1B4(fp, lbl_1_rodata_1F968, ridge->id);
    if (ridge->tested)
        fn_1_2BB1B4(fp, lbl_1_rodata_1F974);
    if (ridge->nonconvex)
        fn_1_2BB1B4(fp, lbl_1_rodata_1F97C);
    fn_1_2BB1B4(fp, lbl_1_rodata_1F490);
    printvertices(fp, lbl_1_rodata_1F988, ridge->vertices);
    if (ridge->top && ridge->bottom)
        fn_1_2BB1B4(fp, lbl_1_rodata_1F9A0, ridge->top->id, ridge->bottom->id);
}

// qh_printpoints_out
extern "C" void fn_1_2CAB18(FILE* fp, facetT* facetlist, setT* facets, boolT printall)
{
    int allpoints = qh num_points + fn_1_2E7D68(qh other_points);
    int numpoints = 0, point_i, point_n;
    setT *vertices, *points;
    facetT *facet, **facetp;
    pointT *point, **pointp;
    vertexT *vertex, **vertexp;
    int id;

    points = fn_1_2E7AEC(allpoints);
    fn_1_2E6B58(points, 0, allpoints);
    vertices = fn_1_2D2A2C(facetlist, facets, printall);
    FOREACHvertex_(vertices) {
        id = fn_1_2DA8F8(vertex->point);
        if (id >= 0)
            points->e[id] = vertex->point;
    }
    if (qh KEEPinside || qh KEEPcoplanar || qh KEEPnearinside) {
        if (facetlist) {
            for (facet = facetlist; facet && facet->next; facet = facet->next) {
                if (!printall && skipfacet(facet))
                    continue;
                FOREACHsetelement_(pointT, facet->coplanarset, point) {
                    id = fn_1_2DA8F8(point);
                    if (id >= 0)
                        points->e[id] = point;
                }
            }
        }
        FOREACHfacet_(facets) {
            if (!printall && skipfacet(facet))
                continue;
            FOREACHsetelement_(pointT, facet->coplanarset, point) {
                id = fn_1_2DA8F8(point);
                if (id >= 0)
                    points->e[id] = point;
            }
        }
    }
    fn_1_2E7638(&vertices);
    if (points) {
        for (point = (pointT*)points->e[0], point_i = 0, point_n = fn_1_2E7D68(points); point_i < point_n;
             point = (pointT*)points->e[++point_i]) {
            if (point)
                numpoints++;
        }
    }
    if (qh CDDoutput)
        fn_1_2BB1B4(fp, lbl_1_rodata_1FA00, qh rbox_command, qh qhull_command, numpoints, qh hull_dim + 1);
    else
        fn_1_2BB1B4(fp, lbl_1_rodata_1FA1C, qh hull_dim, numpoints);
    if (points) {
        for (point = (pointT*)points->e[0], point_i = 0, point_n = fn_1_2E7D68(points); point_i < point_n;
             point = (pointT*)points->e[++point_i]) {
            if (point) {
                if (qh CDDoutput)
                    fn_1_2BB1B4(fp, lbl_1_rodata_1FA24);
                printpoint(fp, point);
            }
        }
    }
    if (qh CDDoutput)
        fn_1_2BB1B4(fp, lbl_1_rodata_1FA28);
    fn_1_2E7638(&points);
}

// qh_projectdim3
static inline void projectdim3(pointT* source, pointT* destination)
{
    int i, k;

    for (i = 0, k = 0; k < qh hull_dim; k++) {
        if (qh hull_dim == 4) {
            if (k != qh DROPdim)
                destination[i++] = source[k];
        } else if (k == qh DROPdim)
            destination[i++] = 0.0f;
        else
            destination[i++] = source[k];
    }
    while (i < 3)
        destination[i++] = 0.0f;
}

// qh_printhyperplaneintersection
extern "C" void fn_1_2CAFFC(FILE* fp, facetT* facet1, facetT* facet2, setT* vertices, realT* color)
{
    realT costheta, denominator, dist1, dist2, s, t, mindenom, p[4];
    vertexT *vertex, **vertexp;
    int i, k;
    int nearzero1, nearzero2;

    costheta = fn_1_2BD21C(facet1->normal, facet2->normal);
    denominator = 1 - costheta * costheta;
    i = fn_1_2E7D68(vertices);
    if (qh hull_dim == 3)
        fn_1_2BB1B4(fp, lbl_1_rodata_1FA44, i, i);
    else if (qh hull_dim == 4 && qh DROPdim >= 0)
        fn_1_2BB1B4(fp, lbl_1_rodata_1FA58);
    else
        qh printoutvar++;
    fn_1_2BB1B4(fp, lbl_1_rodata_1FA64, facet1->id, facet2->id);
    mindenom = 1 / (10.0 * qh MAXabs_coord);
    FOREACHvertex_(vertices) {
        zadd_(Zdistio, 2);
        fn_1_2BE5E0(vertex->point, facet1, &dist1);
        fn_1_2BE5E0(vertex->point, facet2, &dist2);
        s = fn_1_2C3B08(&nearzero1, -dist1 + costheta * dist2, denominator, mindenom);
        t = fn_1_2C3B08(&nearzero2, -dist2 + costheta * dist1, denominator, mindenom);
        if (nearzero1 || nearzero2)
            s = t = 0.0f;
        for (k = qh hull_dim; k--;)
            p[k] = vertex->point[k] + facet1->normal[k] * s + facet2->normal[k] * t;
        if (qh PRINTdim <= 3) {
            projectdim3(p, p);
            fn_1_2BB1B4(fp, lbl_1_rodata_1FA88, p[0], p[1], p[2]);
        } else
            fn_1_2BB1B4(fp, lbl_1_rodata_1FAA0, p[0], p[1], p[2], p[3]);
        if (nearzero1 + nearzero2)
            fn_1_2BB1B4(fp, lbl_1_rodata_1FABC, fn_1_2DA8F8(vertex->point));
        else
            fn_1_2BB1B4(fp, lbl_1_rodata_1FAD4, fn_1_2DA8F8(vertex->point));
    }
    if (qh hull_dim == 3)
        fn_1_2BB1B4(fp, lbl_1_rodata_1FAE4, color[0], color[1], color[2]);
    else if (qh hull_dim == 4 && qh DROPdim >= 0)
        fn_1_2BB1B4(fp, lbl_1_rodata_1FAFC, color[0], color[1], color[2]);
}

// qh_printvdiagram2
static inline int printvdiagram2(FILE* fp, printvridgeT printvridge, setT* vertices, int innerouter, boolT inorder)
{
    int totcount = 0;
    int vertex_i, vertex_n;
    vertexT* vertex;

    FORALLvertices
        vertex->seen = False;
    if (vertices) {
        for (vertex = (vertexT*)vertices->e[0], vertex_i = 0, vertex_n = fn_1_2E7D68(vertices); vertex_i < vertex_n;
             vertex = (vertexT*)vertices->e[++vertex_i]) {
            if (vertex) {
                if (qh GOODvertex > 0 && fn_1_2DA8F8(vertex->point) + 1 != qh GOODvertex)
                    continue;
                totcount += fn_1_2D2D44(fp, printvridge, vertex, False, innerouter, inorder);
            }
        }
    }
    return totcount;
}

// qh_printfacets
extern "C" void fn_1_2CB48C(FILE* fp, int format, facetT* facetlist, setT* facets, boolT printall)
{
    int numfacets, numsimplicial, numridges, totneighbors, numcoplanars, numtricoplanars;
    facetT *facet, **facetp;
    setT* vertices;
    coordT* center;
    realT outerplane, innerplane;

    qh old_randomdist = qh RANDOMdist;
    qh RANDOMdist = False;
    if (qh CDDoutput && (format == qh_PRINTcentrums || format == qh_PRINTpointintersect || format == qh_PRINToff))
        fn_1_2BB1B4(qh ferr, lbl_1_rodata_1FB24);
    if (format == qh_PRINTnone)
        ;
    else if (format == qh_PRINTaverage) {
        vertices = fn_1_2D2A2C(facetlist, facets, printall);
        center = (coordT*)fn_1_2BD100(vertices);
        fn_1_2BB1B4(fp, lbl_1_rodata_1FB8C, qh hull_dim);
        if (center) {
            coordT* point = center;
            realT r;
            int k;

            for (k = qh hull_dim; k--;) {
                r = *point++;
                fn_1_2BB1B4(fp, lbl_1_rodata_1F4A0, r);
            }
            fn_1_2BB1B4(fp, lbl_1_rodata_1F490);
        }
        fn_1_2D4A70(center, qh normal_size);
        fn_1_2E7638(&vertices);
    } else if (format == qh_PRINTextremes) {
        if (qh DELAUNAY)
            fn_1_2CE9FC(fp, facetlist, facets, printall);
        else if (qh hull_dim == 2)
            fn_1_2CEB64(fp, facetlist, facets, printall);
        else {
            // qh_printextremes
            setT* points;
            pointT* point;
            vertexT *vertex, **vertexp;
            int id;
            int numpoints = 0, point_i, point_n;
            int allpoints = qh num_points + fn_1_2E7D68(qh other_points);

            points = fn_1_2E7AEC(allpoints);
            fn_1_2E6B58(points, 0, allpoints);
            vertices = fn_1_2D2A2C(facetlist, facets, printall);
            FOREACHvertex_(vertices) {
                id = fn_1_2DA8F8(vertex->point);
                if (id >= 0) {
                    points->e[id] = vertex->point;
                    numpoints++;
                }
            }
            fn_1_2E7638(&vertices);
            fn_1_2BB1B4(fp, lbl_1_rodata_1F5B4, numpoints);
            if (points) {
                for (point = (pointT*)points->e[0], point_i = 0, point_n = fn_1_2E7D68(points); point_i < point_n;
                     point = (pointT*)points->e[++point_i]) {
                    if (point)
                        fn_1_2BB1B4(fp, lbl_1_rodata_1F5B4, point_i);
                }
            }
            fn_1_2E7638(&points);
        }
    } else if (format == qh_PRINToptions)
        fn_1_2BB1B4(fp, lbl_1_rodata_1FB94, lbl_1_data_38BA8, qh qhull_options);
    else if (format == qh_PRINTpoints && !qh VORONOI)
        fn_1_2CAB18(fp, facetlist, facets, printall);
    else if (format == qh_PRINTqhull)
        fn_1_2BB1B4(fp, lbl_1_rodata_1FBB8, qh rbox_command, qh qhull_command);
    else if (format == qh_PRINTsize) {
        fn_1_2BB1B4(fp, lbl_1_rodata_1FBC4);
        fn_1_2BB1B4(fp, lbl_1_rodata_1F4A0, qh totarea);
        fn_1_2BB1B4(fp, lbl_1_rodata_1F4A0, qh totvol);
        fn_1_2BB1B4(fp, lbl_1_rodata_1F490);
    } else if (format == qh_PRINTsummary) {
        fn_1_2D3CDC(facetlist, facets, printall, &numfacets, &numsimplicial, &totneighbors, &numridges,
                    &numcoplanars, &numtricoplanars);
        vertices = fn_1_2D2A2C(facetlist, facets, printall);
        fn_1_2BB1B4(fp, lbl_1_rodata_1FBCC, qh hull_dim, qh num_points + fn_1_2E7D68(qh other_points),
                    qh num_vertices, qh num_facets - qh num_visible, fn_1_2E7D68(vertices), numfacets,
                    numcoplanars, numfacets - numsimplicial, zzval_(Zdelvertextot), numtricoplanars);
        fn_1_2E7638(&vertices);
        fn_1_2C1364(NULL, &outerplane, &innerplane);
        fn_1_2BB1B4(fp, lbl_1_rodata_1FBF0, outerplane, innerplane);
    } else if (format == qh_PRINTvneighbors)
        fn_1_2CA188(fp, facetlist, facets, printall);
    else if (qh VORONOI && format == qh_PRINToff)
        fn_1_2C9B18(fp, format, facetlist, facets, printall);
    else if (qh VORONOI && format == qh_PRINTgeom) {
        fn_1_2CFAEC(fp, format, facetlist, facets, printall);
        fn_1_2C9B18(fp, format, facetlist, facets, printall);
        fn_1_2CF0AC(fp, format, facetlist, facets, printall);
    } else if (qh VORONOI
               && (format == qh_PRINTvertices || format == qh_PRINTinner || format == qh_PRINTouter)) {
        // qh_printvdiagram
        int totcount, numcenters;
        boolT islower;
        int innerouter = qh_RIDGEall;
        printvridgeT printvridge = NULL;

        if (format == qh_PRINTvertices) {
            innerouter = qh_RIDGEall;
            printvridge = fn_1_2C9948;
        } else if (format == qh_PRINTinner) {
            innerouter = qh_RIDGEinner;
            printvridge = fn_1_2C9A24;
        } else if (format == qh_PRINTouter) {
            innerouter = qh_RIDGEouter;
            printvridge = fn_1_2C9A24;
        } else {
            fn_1_2BB1B4(qh ferr, lbl_1_rodata_1F634, format);
            fn_1_2ED2D0(1, NULL, NULL);
        }
        vertices = fn_1_2D22C4(facetlist, facets, printall, &islower, &numcenters);
        totcount = printvdiagram2(NULL, NULL, vertices, innerouter, False);
        fn_1_2BB1B4(fp, lbl_1_rodata_1F5B4, totcount);
        printvdiagram2(fp, printvridge, vertices, innerouter, True);
        fn_1_2E7638(&vertices);
    } else {
        fn_1_2CFAEC(fp, format, facetlist, facets, printall);
        if (facetlist) {
            for (facet = facetlist; facet && facet->next; facet = facet->next)
                fn_1_2D13C0(fp, format, facet, printall);
        }
        FOREACHfacet_(facets)
            fn_1_2D13C0(fp, format, facet, printall);
        fn_1_2CF0AC(fp, format, facetlist, facets, printall);
    }
    qh RANDOMdist = qh old_randomdist;
}

// qh_printridges
extern "C" void fn_1_2CBD30(FILE* fp, facetT* facet)
{
    facetT *neighbor, **neighborp;
    ridgeT *ridge, **ridgep;
    int numridges = 0;

    if (facet->visible && qh NEWfacets) {
        fn_1_2BB1B4(fp, lbl_1_rodata_1FC00);
        FOREACHridge_(facet->ridges)
            fn_1_2BB1B4(fp, lbl_1_rodata_1FC24, ridge->id);
        fn_1_2BB1B4(fp, lbl_1_rodata_1F490);
    } else {
        fn_1_2BB1B4(fp, lbl_1_rodata_1FC2C);
        FOREACHridge_(facet->ridges)
            ridge->seen = False;
        if (qh hull_dim == 3) {
            ridge = SETfirstt_(facet->ridges, ridgeT);
            while (ridge && !ridge->seen) {
                ridge->seen = True;
                printridge(fp, ridge);
                numridges++;
                ridge = fn_1_2DDCC4(ridge, facet, NULL);
            }
        } else {
            FOREACHneighbor_(facet) {
                FOREACHridge_(facet->ridges) {
                    if (otherfacet_(ridge, facet) == neighbor) {
                        ridge->seen = True;
                        printridge(fp, ridge);
                        numridges++;
                    }
                }
            }
        }
        if (numridges != fn_1_2E7D68(facet->ridges)) {
            fn_1_2BB1B4(fp, lbl_1_rodata_1FC3C);
            FOREACHridge_(facet->ridges)
                fn_1_2BB1B4(fp, lbl_1_rodata_1FC24, ridge->id);
            fn_1_2BB1B4(fp, lbl_1_rodata_1F490);
        }
        FOREACHridge_(facet->ridges) {
            if (!ridge->seen)
                printridge(fp, ridge);
        }
    }
}

// The outside and coplanar sets of qh_printfacetheader share their printing.
static inline void printpointset(FILE* fp, setT* set, const char* furthestfmt, const char* setname,
                                 const char* countfmt, pointT* furthest)
{
    pointT *point, **pointp;

    if (fn_1_2E7D68(set) < 6) {
        fn_1_2BB1B4(fp, furthestfmt, fn_1_2DA8F8(furthest));
        FOREACHsetelement_(pointT, set, point)
            printpoint_str(fp, lbl_1_rodata_1FEC0, point);
    } else if (fn_1_2E7D68(set) < 21) {
        fn_1_2C0FD0(fp, setname, set);
    } else {
        fn_1_2BB1B4(fp, countfmt, fn_1_2E7D68(set));
        printpoint_str(fp, lbl_1_rodata_1FEFC, furthest);
    }
}

// qh_printfacetheader
extern "C" void fn_1_2CC304(FILE* fp, facetT* facet)
{
    pointT* furthest;
    facetT *neighbor, **neighborp;
    realT dist;

    if (facet == qh_MERGEridge) {
        fn_1_2BB1B4(fp, lbl_1_rodata_1FC50);
        return;
    } else if (facet == qh_DUPLICATEridge) {
        fn_1_2BB1B4(fp, lbl_1_rodata_1FC60);
        return;
    } else if (!facet) {
        fn_1_2BB1B4(fp, lbl_1_rodata_1FC74);
        return;
    }
    qh old_randomdist = qh RANDOMdist;
    qh RANDOMdist = False;
    fn_1_2BB1B4(fp, lbl_1_rodata_1FC80, facet->id);
    fn_1_2BB1B4(fp, lbl_1_rodata_1FC88);
    if (facet->toporient)
        fn_1_2BB1B4(fp, lbl_1_rodata_1FC98);
    else
        fn_1_2BB1B4(fp, lbl_1_rodata_1FCA0);
    if (facet->simplicial)
        fn_1_2BB1B4(fp, lbl_1_rodata_1FCA8);
    if (facet->tricoplanar)
        fn_1_2BB1B4(fp, lbl_1_rodata_1FCB4);
    if (facet->upperdelaunay)
        fn_1_2BB1B4(fp, lbl_1_rodata_1FCC4);
    if (facet->visible)
        fn_1_2BB1B4(fp, lbl_1_rodata_1FCD4);
    if (facet->newfacet)
        fn_1_2BB1B4(fp, lbl_1_rodata_1FCE0);
    if (facet->tested)
        fn_1_2BB1B4(fp, lbl_1_rodata_1F974);
    if (!facet->good)
        fn_1_2BB1B4(fp, lbl_1_rodata_1FCE8);
    if (facet->seen)
        fn_1_2BB1B4(fp, lbl_1_rodata_1FCF0);
    if (facet->coplanar)
        fn_1_2BB1B4(fp, lbl_1_rodata_1FCF8);
    if (facet->mergehorizon)
        fn_1_2BB1B4(fp, lbl_1_rodata_1FD04);
    if (facet->keepcentrum)
        fn_1_2BB1B4(fp, lbl_1_rodata_1FD14);
    if (facet->dupridge)
        fn_1_2BB1B4(fp, lbl_1_rodata_1FD24);
    if (facet->mergeridge && !facet->mergeridge2)
        fn_1_2BB1B4(fp, lbl_1_rodata_1FD30);
    if (facet->mergeridge2)
        fn_1_2BB1B4(fp, lbl_1_rodata_1FD40);
    if (facet->newmerge)
        fn_1_2BB1B4(fp, lbl_1_rodata_1FD50);
    if (facet->flipped)
        fn_1_2BB1B4(fp, lbl_1_rodata_1FD5C);
    if (facet->notfurthest)
        fn_1_2BB1B4(fp, lbl_1_rodata_1FD68);
    if (facet->degenerate)
        fn_1_2BB1B4(fp, lbl_1_rodata_1FD78);
    if (facet->redundant)
        fn_1_2BB1B4(fp, lbl_1_rodata_1FD84);
    fn_1_2BB1B4(fp, lbl_1_rodata_1F490);
    if (facet->isarea)
        fn_1_2BB1B4(fp, lbl_1_rodata_1FD90, facet->f.area);
    else if (qh NEWfacets && facet->visible && facet->f.replace)
        fn_1_2BB1B4(fp, lbl_1_rodata_1FDA4, facet->f.replace->id);
    else if (facet->newfacet) {
        if (facet->f.samecycle && facet->f.samecycle != facet)
            fn_1_2BB1B4(fp, lbl_1_rodata_1FDBC, facet->f.samecycle->id);
    } else if (facet->tricoplanar) {
        if (facet->f.replace)  // f.triowner
            fn_1_2BB1B4(fp, lbl_1_rodata_1FDE8, facet->f.replace->id);
    } else if (facet->f.newcycle)
        fn_1_2BB1B4(fp, lbl_1_rodata_1FE18, facet->f.newcycle->id);
    if (facet->nummerge)
        fn_1_2BB1B4(fp, lbl_1_rodata_1FE34, facet->nummerge);
    {
        // qh_printpointid
        coordT* point = facet->normal;
        int k = qh hull_dim;
        realT r;

        if (point) {
            fn_1_2BB1AC(lbl_1_rodata_1FE48, fp);
            while (k--) {
                r = *point++;
                fn_1_2BB1B4(fp, lbl_1_rodata_1FA38, r);
            }
            fn_1_2BB1B4(fp, lbl_1_rodata_1F490);
        }
    }
    fn_1_2BB1B4(fp, lbl_1_rodata_1FE58, facet->offset);
    if (qh CENTERtype == qh_ASvoronoi || facet->center)
        fn_1_2CF8FC(fp, qh_PRINTfacets, lbl_1_rodata_1FE70, facet);
    if (facet->maxoutside > qh DISTround)
        fn_1_2BB1B4(fp, lbl_1_rodata_1FE80, facet->maxoutside);
    if (facet->outsideset && facet->outsideset->e[0]) {
        furthest = (pointT*)fn_1_2E85C8(facet->outsideset);
        printpointset(fp, facet->outsideset, lbl_1_rodata_1FE9C, lbl_1_rodata_1FEC8, lbl_1_rodata_1FEDC,
                      furthest);
        fn_1_2BB1B4(fp, lbl_1_rodata_1FF08, facet->furthestdist);
    }
    if (facet->coplanarset && facet->coplanarset->e[0]) {
        furthest = (pointT*)fn_1_2E85C8(facet->coplanarset);
        printpointset(fp, facet->coplanarset, lbl_1_rodata_1FF28, lbl_1_rodata_1FF4C, lbl_1_rodata_1FF60,
                      furthest);
        zinc_(Zdistio);
        fn_1_2BE5E0(furthest, facet, &dist);
        fn_1_2BB1B4(fp, lbl_1_rodata_1FF80, dist);
    }
    printvertices(fp, lbl_1_rodata_1FFA0, facet->vertices);
    fn_1_2BB1B4(fp, lbl_1_rodata_1FFB0);
    FOREACHneighbor_(facet) {
        if (neighbor == qh_MERGEridge)
            fn_1_2BB1B4(fp, lbl_1_rodata_1FFCC);
        else if (neighbor == qh_DUPLICATEridge)
            fn_1_2BB1B4(fp, lbl_1_rodata_1FFD4);
        else
            fn_1_2BB1B4(fp, lbl_1_rodata_1F62C, neighbor->id);
    }
    fn_1_2BB1B4(fp, lbl_1_rodata_1F490);
    qh RANDOMdist = qh old_randomdist;
}
