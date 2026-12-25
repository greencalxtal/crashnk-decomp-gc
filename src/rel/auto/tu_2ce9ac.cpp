// main_rel unit .text 0x2CE9AC-0x2D13C0
// qhull (public source, io.c): printfacet, the extreme point and Geomview
// ridge/centrum/center printers, printbegin and printend. Retail has no Maple
// format, so the qh_PRINT values from qh_PRINTmaple on are one lower.

#include "rel/qhull.h"

typedef void FILE;

#define qh_AScentrum 2
#define qh_ORIENTclock 0
#define qh_INFINITE -10.101
#define qh_MINradius 0.02
#define REALmax 3.40282347e38f

enum {
    qh_PRINTnone = 0,
    qh_PRINTarea = 1,
    qh_PRINTcoplanars = 3,
    qh_PRINTcentrums = 4,
    qh_PRINTfacets = 5,
    qh_PRINTfacets_xridge = 6,
    qh_PRINTgeom = 7,
    qh_PRINTids = 8,
    qh_PRINTinner = 9,
    qh_PRINTneighbors = 10,
    qh_PRINTnormals = 11,
    qh_PRINTouter = 12,
    qh_PRINTincidences = 13,
    qh_PRINTmathematica = 14,
    qh_PRINTmerges = 15,
    qh_PRINToff = 16,
    qh_PRINTpointintersect = 18,
    qh_PRINTpointnearest = 19,
    qh_PRINTpoints = 20,
    qh_PRINTtriangles = 24,
    qh_PRINTvertices = 25
};

#define FOREACHfacet_(facets) FOREACHsetelement_(facetT, facets, facet)
#define FOREACHpoint_(points) FOREACHsetelement_(pointT, points, point)
#define FORALLfacet_(facetlist) \
    for (facet = (facetlist); facet && facet->next; facet = facet->next)
#define maximize_(maxval, val) { if ((maxval) < (val)) (maxval) = (val); }
#define minimize_(minval, val) { if ((minval) > (val)) (minval) = (val); }

extern "C" {
void fn_1_2BB1AC(const char* s, FILE* fp);  // fputs
void fn_1_2BB1B4(FILE* fp, const char* fmt, ...);  // fprintf
pointT* fn_1_2BC2F8(pointT* point, facetT* facet, realT dist);
void fn_1_2BC47C(realT* normal, int dim, boolT toporient, realT* minnorm, boolT* ismin);
pointT* fn_1_2BCE6C(facetT* facet);
void fn_1_2BE5E0(pointT* point, facetT* facet, realT* dist);
boolT fn_1_2C29D4(coordT* normal, realT* angle);
coordT* fn_1_2C3334(setT* vertices);
void fn_1_2C4A90(int dim, const realT* a, const realT* b, realT* out);
void fn_1_2CA5C0(FILE* fp, pointT* point, coordT* normal, pointT* center, realT radius);
void fn_1_2CA674(FILE* fp, pointT* point, coordT* normal, pointT* center, realT radius, realT* color);
void fn_1_2CBD30(FILE* fp, facetT* facet);  // qh_printfacetridges
void fn_1_2CC304(FILE* fp, facetT* facet);  // qh_printfacetheader
void fn_1_2CE9AC(FILE* fp, facetT* facet);
void fn_1_2CE9FC(FILE* fp, facetT* facetlist, setT* facets, boolT printall);
void fn_1_2CEB64(FILE* fp, facetT* facetlist, setT* facets, boolT printall);
void fn_1_2CED44(FILE* fp, facetT* facet, int* nump, boolT printall);
void fn_1_2CF0AC(FILE* fp, int format, facetT* facetlist, setT* facets, boolT printall);
void fn_1_2CF2B4(FILE* fp, facetT* facet, realT radius);
void fn_1_2CF8FC(FILE* fp, int format, const char* string, facetT* facet);
setT* fn_1_2D2A2C(facetT* facetlist, setT* facets, boolT printall);
void fn_1_2D3CDC(facetT* facetlist, setT* facets, boolT printall, int* numfacets, int* numsimplicial,
                 int* totneighbors, int* numridges, int* numcoplanars, int* numtricoplanars);
void fn_1_2D4A70(void* object, int size);  // qh_memfree
int fn_1_2DA8F8(pointT* point);            // qh_pointid
void fn_1_2DC700(void);                    // qh_vertexneighbors
void fn_1_2E0828(int type);                // qh_clearcenters
void fn_1_2E5868(int exitcode, facetT* facet, facetT* otherfacet);  // qh_errexit2
void fn_1_2E7638(setT** set);              // qh_settempfree
int fn_1_2E7D68(setT* set);                // qh_setsize
void fn_1_2ED2D0(int exitcode, facetT* facet, ridgeT* ridge);  // qh_errexit
double fn_80082268(double x);              // sqrt

extern const realT lbl_1_rodata_1F318[3];  // green
extern const char lbl_1_rodata_1F490[];
extern const char lbl_1_rodata_1F4A0[];
extern const char lbl_1_rodata_1F5B0[];
extern const char lbl_1_rodata_1F5B4[];
extern const char lbl_1_rodata_1F5D0[];
extern const char lbl_1_rodata_1F5E0[];
extern const char lbl_1_rodata_1F5F0[];
extern const char lbl_1_rodata_1F5F8[];
extern const char lbl_1_rodata_1F604[];
extern const char lbl_1_rodata_1F614[];
extern const char lbl_1_rodata_1F624[];
extern const char lbl_1_rodata_1F62C[];
extern const char lbl_1_rodata_1F660[];
extern const char lbl_1_rodata_1F920[];
extern const char lbl_1_rodata_1F94C[];
extern const char lbl_1_rodata_1F954[];
extern const char lbl_1_rodata_1F95C[];
extern const char lbl_1_rodata_1F960[];
extern const char lbl_1_rodata_1FA00[];
extern const char lbl_1_rodata_1FA1C[];
extern const char lbl_1_rodata_1FA24[];
extern const char lbl_1_rodata_1FA28[];
extern const char lbl_1_rodata_200B8[];
extern const char lbl_1_rodata_20148[];
extern const char lbl_1_rodata_201A4[];
extern const char lbl_1_rodata_201D0[];
extern const char lbl_1_rodata_20200[];
extern const char lbl_1_rodata_20224[];
extern const char lbl_1_rodata_20280[];
extern const char lbl_1_rodata_202AC[];
extern const char lbl_1_rodata_2035C[];
extern const char lbl_1_rodata_20388[];
extern const char lbl_1_rodata_203A0[];
extern const char lbl_1_rodata_203A8[];
extern const char lbl_1_rodata_203AC[];
extern const char lbl_1_rodata_203C4[];
extern const char lbl_1_rodata_20410[];
extern const char lbl_1_rodata_20464[];
extern const char lbl_1_rodata_204A0[];
extern const char lbl_1_rodata_204D4[];
extern const char lbl_1_rodata_20500[];
extern const char lbl_1_rodata_20538[];
extern const char lbl_1_rodata_20548[];
extern const char lbl_1_rodata_20558[];
extern const char lbl_1_rodata_20568[];
extern const char lbl_1_rodata_20580[];
extern const char lbl_1_rodata_20594[];
extern const char lbl_1_rodata_205B0[];
extern const char lbl_1_rodata_205C8[];
extern const char lbl_1_rodata_20610[];
extern const char lbl_1_rodata_20630[];
extern const char lbl_1_rodata_20668[];
extern const char lbl_1_rodata_2066C[];
extern const char lbl_1_rodata_2067C[];
}

static inline boolT qh_skipfacet(facetT* facet) {
    facetT *neighbor, **neighborp;

    if (qh PRINTneighbors) {
        if (facet->good)
            return !qh PRINTgood;
        FOREACHneighbor_(facet) {
            if (neighbor->good)
                return False;
        }
        return True;
    } else if (qh PRINTgood) {
        return !facet->good;
    } else if (!facet->normal) {
        return True;
    }
    return !fn_1_2C29D4(facet->normal, NULL);
}

static inline void qh_projectdim3(pointT* source, pointT* destination) {
    int i, k;

    for (i = 0, k = 0; i < qh hull_dim; i++) {
        if (qh hull_dim == 4) {
            if (i != qh DROPdim)
                destination[k++] = source[i];
        } else if (i == qh DROPdim) {
            destination[k++] = 0;
        } else {
            destination[k++] = source[i];
        }
    }
    while (k < 3)
        destination[k++] = 0.0f;
}

static inline void qh_printpoint(FILE* fp, pointT* point) {
    int k;
    realT r;

    if (!point)
        return;
    for (k = qh hull_dim; k--;) {
        r = *point++;
        fn_1_2BB1B4(fp, lbl_1_rodata_1F4A0, r);
    }
    fn_1_2BB1B4(fp, lbl_1_rodata_1F490);
}

static inline void qh_printpoint3(FILE* fp, pointT* point) {
    int k;
    realT p[4];

    qh_projectdim3(point, p);
    for (k = 0; k < 3; k++)
        fn_1_2BB1B4(fp, lbl_1_rodata_1F94C, p[k]);
    fn_1_2BB1B4(fp, lbl_1_rodata_1F954, fn_1_2DA8F8(point));
}

static inline void qh_printvertex(FILE* fp, vertexT* vertex) {
    pointT* point;
    int k, count = 0;
    facetT *neighbor, **neighborp;
    realT r;

    if (!vertex) {
        fn_1_2BB1B4(fp, lbl_1_rodata_1F5D0);
        return;
    }
    fn_1_2BB1B4(fp, lbl_1_rodata_1F5E0, fn_1_2DA8F8(vertex->point), vertex->id);
    point = vertex->point;
    if (point) {
        for (k = qh hull_dim; k--;) {
            r = *point++;
            fn_1_2BB1B4(fp, lbl_1_rodata_1F5F0, r);
        }
    }
    if (vertex->deleted)
        fn_1_2BB1B4(fp, lbl_1_rodata_1F5F8);
    if (vertex->delridge)
        fn_1_2BB1B4(fp, lbl_1_rodata_1F604);
    fn_1_2BB1B4(fp, lbl_1_rodata_1F490);
    if (vertex->neighbors) {
        fn_1_2BB1B4(fp, lbl_1_rodata_1F614);
        FOREACHneighbor_(vertex) {
            if (++count % 100 == 0)
                fn_1_2BB1B4(fp, lbl_1_rodata_1F624);
            fn_1_2BB1B4(fp, lbl_1_rodata_1F62C, neighbor->id);
        }
        fn_1_2BB1B4(fp, lbl_1_rodata_1F490);
    }
}

static inline void qh_printvertexlist(FILE* fp, const char* string, facetT* facetlist,
                                      setT* facets, boolT printall) {
    vertexT *vertex, **vertexp;
    setT* vertices;

    vertices = fn_1_2D2A2C(facetlist, facets, printall);
    fn_1_2BB1AC(string, fp);
    FOREACHvertex_(vertices)
        qh_printvertex(fp, vertex);
    fn_1_2E7638(&vertices);
}

static inline void qh_printspheres(FILE* fp, setT* vertices, realT radius) {
    vertexT *vertex, **vertexp;

    qh printoutnum++;
    fn_1_2BB1B4(fp, lbl_1_rodata_1F660);
    FOREACHvertex_(vertices) {
        fn_1_2BB1B4(fp, lbl_1_rodata_1F920, radius, vertex->id, radius, radius);
        qh_printpoint3(fp, vertex->point);
        fn_1_2BB1B4(fp, lbl_1_rodata_1F95C);
    }
    fn_1_2BB1B4(fp, lbl_1_rodata_1F960);
}

extern "C" void fn_1_2CE9AC(FILE* fp, facetT* facet) {
    fn_1_2CC304(fp, facet);
    if (facet->ridges)
        fn_1_2CBD30(fp, facet);
}

extern "C" void fn_1_2CE9FC(FILE* fp, facetT* facetlist, setT* facets, boolT printall) {
    setT* vertices;
    vertexT *vertex, **vertexp;
    boolT upperseen, lowerseen;
    facetT *neighbor, **neighborp;
    int numpoints = 0;

    vertices = fn_1_2D2A2C(facetlist, facets, printall);
    fn_1_2DC700();
    FOREACHvertex_(vertices) {
        upperseen = lowerseen = False;
        FOREACHneighbor_(vertex) {
            if (neighbor->upperdelaunay)
                upperseen = True;
            else
                lowerseen = True;
        }
        if (upperseen && lowerseen) {
            vertex->seen = True;
            numpoints++;
        } else {
            vertex->seen = False;
        }
    }
    fn_1_2BB1B4(fp, lbl_1_rodata_1F5B4, numpoints);
    FOREACHvertex_(vertices) {
        if (vertex->seen)
            fn_1_2BB1B4(fp, lbl_1_rodata_1F5B4, fn_1_2DA8F8(vertex->point));
    }
    fn_1_2E7638(&vertices);
}

extern "C" void fn_1_2CEB64(FILE* fp, facetT* facetlist, setT* facets, boolT printall) {
    int numfacets, numridges, totneighbors, numcoplanars, numsimplicial, numtricoplanars;
    setT* vertices;
    facetT *facet, *startfacet, *nextfacet;
    vertexT *vertexA, *vertexB;

    fn_1_2D3CDC(facetlist, facets, printall, &numfacets, &numsimplicial, &totneighbors,
                &numridges, &numcoplanars, &numtricoplanars);
    vertices = fn_1_2D2A2C(facetlist, facets, printall);
    fn_1_2BB1B4(fp, lbl_1_rodata_1F5B4, fn_1_2E7D68(vertices));
    fn_1_2E7638(&vertices);
    if (!numfacets)
        return;
    facet = startfacet = facetlist ? facetlist : SETfirstt_(facets, facetT);
    qh vertex_visit++;
    qh visit_id++;
    do {
        if (facet->toporient ^ qh_ORIENTclock) {
            vertexA = SETfirstt_(facet->vertices, vertexT);
            vertexB = (vertexT*)facet->vertices->e[1];
            nextfacet = SETfirstt_(facet->neighbors, facetT);
        } else {
            vertexA = (vertexT*)facet->vertices->e[1];
            vertexB = SETfirstt_(facet->vertices, vertexT);
            nextfacet = (facetT*)facet->neighbors->e[1];
        }
        if (facet->visitid == qh visit_id) {
            fn_1_2BB1B4(qh ferr, lbl_1_rodata_20148, facet->id, nextfacet->id);
            fn_1_2E5868(qh_ERRqhull, facet, nextfacet);
        }
        if (facet->visitid) {
            if (vertexA->visitid != qh vertex_visit) {
                vertexA->visitid = qh vertex_visit;
                fn_1_2BB1B4(fp, lbl_1_rodata_1F5B4, fn_1_2DA8F8(vertexA->point));
            }
            if (vertexB->visitid != qh vertex_visit) {
                vertexB->visitid = qh vertex_visit;
                fn_1_2BB1B4(fp, lbl_1_rodata_1F5B4, fn_1_2DA8F8(vertexB->point));
            }
        }
        facet->visitid = qh visit_id;
        facet = nextfacet;
    } while (facet && facet != startfacet);
}

extern "C" void fn_1_2CED44(FILE* fp, facetT* facet, int* nump, boolT printall) {
    realT color[3];
    int i, num = *nump;
    facetT *neighbor, **neighborp;
    ridgeT *ridge, **ridgep;

    if (!printall && qh_skipfacet(facet))
        return;
    if (qh PRINTnoplanes || (facet->visible && qh NEWfacets))
        return;
    if (!facet->normal)
        return;
    if (fp) {
        for (i = 0; i < 3; i++) {
            color[i] = (facet->normal[i] + 1.0) / 2.0;
            maximize_(color[i], -1.0);
            minimize_(color[i], +1.0);
        }
    }
    facet->visitid = qh visit_id;
    if (facet->simplicial) {
        FOREACHneighbor_(facet) {
            if (neighbor->visitid != qh visit_id) {
                if (fp)
                    fn_1_2BB1B4(fp, lbl_1_rodata_201A4, 3 * num, 3 * num + 1, 3 * num + 2,
                                color[0], color[1], color[2], facet->id, neighbor->id);
                num++;
            }
        }
    } else {
        FOREACHridge_(facet->ridges) {
            neighbor = otherfacet_(ridge, facet);
            if (neighbor->visitid != qh visit_id) {
                if (fp)
                    fn_1_2BB1B4(fp, lbl_1_rodata_201D0, 3 * num, 3 * num + 1, 3 * num + 2,
                                color[0], color[1], color[2], ridge->id, facet->id, neighbor->id);
                num++;
            }
        }
    }
    *nump = num;
}

extern "C" void fn_1_2CF0AC(FILE* fp, int format, facetT* facetlist, setT* facets, boolT printall) {
    int num;
    facetT *facet, **facetp;

    if (!qh printoutnum)
        fn_1_2BB1B4(qh ferr, lbl_1_rodata_20200);
    switch (format) {
    case qh_PRINTgeom:
        if (qh hull_dim == 4 && qh DROPdim < 0 && !qh PRINTnoplanes) {
            qh visit_id++;
            num = 0;
            FORALLfacet_(facetlist)
                fn_1_2CED44(fp, facet, &num, printall);
            FOREACHfacet_(facets)
                fn_1_2CED44(fp, facet, &num, printall);
            if (num != qh ridgeoutnum || qh printoutvar != qh ridgeoutnum) {
                fn_1_2BB1B4(qh ferr, lbl_1_rodata_20224, qh ridgeoutnum, qh printoutvar, num);
                fn_1_2ED2D0(qh_ERRqhull, NULL, NULL);
            }
        } else {
            fn_1_2BB1B4(fp, lbl_1_rodata_1F5B0);
        }
        break;
    case qh_PRINTinner:
    case qh_PRINTnormals:
    case qh_PRINTouter:
        if (qh CDDoutput)
            fn_1_2BB1B4(fp, lbl_1_rodata_1FA28);
        break;
    case qh_PRINTmathematica:
        fn_1_2BB1B4(fp, lbl_1_rodata_1F5B0);
        break;
    case qh_PRINTpoints:
        if (qh CDDoutput)
            fn_1_2BB1B4(fp, lbl_1_rodata_1FA28);
        break;
    }
}

extern "C" void fn_1_2CF2B4(FILE* fp, facetT* facet, realT radius) {
    pointT *centrum, *projpt;
    boolT tempcentrum = False;
    realT xaxis[4], yaxis[4], normal[4], dist;
    realT green[3];
    vertexT* apex;
    int k;

    green[0] = lbl_1_rodata_1F318[0];
    green[1] = lbl_1_rodata_1F318[1];
    green[2] = lbl_1_rodata_1F318[2];
    if (qh CENTERtype == qh_AScentrum) {
        if (!facet->center)
            facet->center = fn_1_2BCE6C(facet);
        centrum = facet->center;
    } else {
        centrum = fn_1_2BCE6C(facet);
        tempcentrum = True;
    }
    fn_1_2BB1B4(fp, lbl_1_rodata_20280);
    if (qh firstcentrum) {
        qh firstcentrum = False;
        fn_1_2BB1B4(fp, lbl_1_rodata_202AC, facet->id);
    } else {
        fn_1_2BB1B4(fp, lbl_1_rodata_2035C, facet->id);
    }
    apex = SETfirstt_(facet->vertices, vertexT);
    fn_1_2BE5E0(apex->point, facet, &dist);
    projpt = fn_1_2BC2F8(apex->point, facet, dist);
    for (k = qh hull_dim; k--;) {
        xaxis[k] = projpt[k] - centrum[k];
        normal[k] = facet->normal[k];
    }
    if (qh hull_dim == 2) {
        xaxis[2] = 0;
        normal[2] = 0;
    } else if (qh hull_dim == 4) {
        qh_projectdim3(xaxis, xaxis);
        qh_projectdim3(normal, normal);
        fn_1_2BC47C(normal, qh PRINTdim, True, NULL, NULL);
    }
    fn_1_2C4A90(3, xaxis, normal, yaxis);
    fn_1_2BB1B4(fp, lbl_1_rodata_20388, xaxis[0], xaxis[1], xaxis[2]);
    fn_1_2BB1B4(fp, lbl_1_rodata_20388, yaxis[0], yaxis[1], yaxis[2]);
    fn_1_2BB1B4(fp, lbl_1_rodata_20388, normal[0], normal[1], normal[2]);
    qh_printpoint3(fp, centrum);
    fn_1_2BB1B4(fp, lbl_1_rodata_203A0);
    fn_1_2D4A70(projpt, qh normal_size);
    fn_1_2CA674(fp, centrum, facet->normal, NULL, radius, green);
    if (tempcentrum)
        fn_1_2D4A70(centrum, qh normal_size);
}

extern "C" void fn_1_2CF8FC(FILE* fp, int format, const char* string, facetT* facet) {
    int k, num;

    if (qh CENTERtype != qh_ASvoronoi && qh CENTERtype != qh_AScentrum)
        return;
    if (string)
        fn_1_2BB1B4(fp, string, facet->id);
    if (qh CENTERtype == qh_ASvoronoi) {
        num = qh hull_dim - 1;
        if (!facet->normal || !facet->upperdelaunay || !qh ATinfinity) {
            if (!facet->center)
                facet->center = fn_1_2C3334(facet->vertices);
            for (k = 0; k < num; k++)
                fn_1_2BB1B4(fp, lbl_1_rodata_1F4A0, facet->center[k]);
        } else {
            for (k = 0; k < num; k++)
                fn_1_2BB1B4(fp, lbl_1_rodata_1F4A0, qh_INFINITE);
        }
    } else {
        num = qh hull_dim;
        if (format == qh_PRINTtriangles && qh DELAUNAY)
            num--;
        if (!facet->center)
            facet->center = fn_1_2BCE6C(facet);
        for (k = 0; k < num; k++)
            fn_1_2BB1B4(fp, lbl_1_rodata_1F4A0, facet->center[k]);
    }
    if (format == qh_PRINTgeom && num == 2)
        fn_1_2BB1B4(fp, lbl_1_rodata_203A8);
    else
        fn_1_2BB1B4(fp, lbl_1_rodata_1F490);
}

extern "C" void fn_1_2CFAEC(FILE* fp, int format, facetT* facetlist, setT* facets, boolT printall) {
    int numfacets, numsimplicial, numridges, totneighbors, numcoplanars, numtricoplanars;
    int i, num;
    facetT *facet, **facetp;
    vertexT *vertex, **vertexp;
    setT* vertices;
    pointT *point, **pointp, *pointtemp;

    qh printoutnum = 0;
    fn_1_2D3CDC(facetlist, facets, printall, &numfacets, &numsimplicial, &totneighbors,
                &numridges, &numcoplanars, &numtricoplanars);
    switch (format) {
    case qh_PRINTnone:
        break;
    case qh_PRINTarea:
        fn_1_2BB1B4(fp, lbl_1_rodata_1F5B4, numfacets);
        break;
    case qh_PRINTcoplanars:
        fn_1_2BB1B4(fp, lbl_1_rodata_1F5B4, numfacets);
        break;
    case qh_PRINTcentrums:
        if (qh CENTERtype == 0)
            fn_1_2E0828(qh_AScentrum);
        fn_1_2BB1B4(fp, lbl_1_rodata_1FA1C, qh hull_dim, numfacets);
        break;
    case qh_PRINTfacets:
    case qh_PRINTfacets_xridge:
        if (facetlist)
            qh_printvertexlist(fp, lbl_1_rodata_203AC, facetlist, facets, printall);
        break;
    case qh_PRINTgeom:
        if (qh hull_dim > 4)
            goto LABELnoformat;
        if (qh VORONOI && qh hull_dim > 3)
            goto LABELnoformat;
        if (qh hull_dim == 2 && (qh PRINTridges || qh DOintersections))
            fn_1_2BB1B4(qh ferr, lbl_1_rodata_203C4);
        if (qh hull_dim == 4 && (qh PRINTinner || qh PRINTouter ||
                                 (qh PRINTdim == 4 && qh PRINTcentrums)))
            fn_1_2BB1B4(qh ferr, lbl_1_rodata_20410);
        if (qh PRINTdim == 4 && qh PRINTspheres)
            fn_1_2BB1B4(qh ferr, lbl_1_rodata_20464);
        if (qh PRINTdim == 4 && qh DOintersections && qh PRINTnoplanes)
            fn_1_2BB1B4(qh ferr, lbl_1_rodata_204A0);
        if (qh PRINTdim == 2) {
            fn_1_2BB1B4(fp, lbl_1_rodata_204D4, qh rbox_command, qh qhull_command);
        } else if (qh PRINTdim == 3) {
            fn_1_2BB1B4(fp, lbl_1_rodata_20500, qh rbox_command, qh qhull_command);
        } else if (qh PRINTdim == 4) {
            qh visit_id++;
            num = 0;
            FORALLfacet_(facetlist)
                fn_1_2CED44(NULL, facet, &num, printall);
            FOREACHfacet_(facets)
                fn_1_2CED44(NULL, facet, &num, printall);
            qh ridgeoutnum = num;
            qh printoutvar = 0;
            fn_1_2BB1B4(fp, lbl_1_rodata_20538, qh rbox_command, qh qhull_command);
        }
        if (qh PRINTdots) {
            qh printoutnum++;
            num = qh num_points + fn_1_2E7D68(qh other_points);
            if (qh DELAUNAY && qh ATinfinity)
                num--;
            if (qh PRINTdim == 4)
                fn_1_2BB1B4(fp, lbl_1_rodata_20548, num, num);
            else
                fn_1_2BB1B4(fp, lbl_1_rodata_20558, num, num);
            for (i = num; i--;) {
                if (i % 20 == 0)
                    fn_1_2BB1B4(fp, lbl_1_rodata_1F490);
                fn_1_2BB1B4(fp, lbl_1_rodata_1FA24);
            }
            fn_1_2BB1B4(fp, lbl_1_rodata_20568);
            for (i = num - 1; i--;) {
                if (i % 20 == 0)
                    fn_1_2BB1B4(fp, lbl_1_rodata_1F490);
                fn_1_2BB1B4(fp, lbl_1_rodata_200B8);
            }
            fn_1_2BB1B4(fp, lbl_1_rodata_20580);
            for (point = qh first_point, pointtemp = qh first_point + qh hull_dim * qh num_points;
                 point < pointtemp; point += qh hull_dim) {
                if (!qh DELAUNAY || !qh ATinfinity || fn_1_2DA8F8(point) != qh num_points - 1) {
                    if (qh PRINTdim == 4) {
                        fn_1_2DA8F8(point);
                        qh_printpoint(fp, point);
                    } else {
                        qh_printpoint3(fp, point);
                    }
                }
            }
            FOREACHpoint_(qh other_points) {
                if (qh PRINTdim == 4) {
                    fn_1_2DA8F8(point);
                    qh_printpoint(fp, point);
                } else {
                    qh_printpoint3(fp, point);
                }
            }
            fn_1_2BB1B4(fp, lbl_1_rodata_20594);
        }
        if (qh PRINTdim == 4 && !qh PRINTnoplanes)
            fn_1_2BB1B4(fp, lbl_1_rodata_205B0, 3 * qh ridgeoutnum, qh ridgeoutnum);
        qh PRINTcradius = 2 * qh DISTround;
        if (qh PREmerge) {
            maximize_(qh PRINTcradius, qh premerge_centrum + qh DISTround);
        } else if (qh POSTmerge) {
            maximize_(qh PRINTcradius, qh postmerge_centrum + qh DISTround);
        }
        qh PRINTradius = qh PRINTcradius;
        if (qh PRINTspheres + qh PRINTcoplanar)
            maximize_(qh PRINTradius, qh MAXabs_coord * qh_MINradius);
        if (qh premerge_cos < REALmax / 2) {
            maximize_(qh PRINTradius, (1 - qh premerge_cos) * qh MAXabs_coord);
        } else if (!qh PREmerge && qh POSTmerge && qh postmerge_cos < REALmax / 2) {
            maximize_(qh PRINTradius, (1 - qh postmerge_cos) * qh MAXabs_coord);
        }
        maximize_(qh PRINTradius, qh MINvisible);
        if (qh JOGGLEmax < REALmax / 2)
            qh PRINTradius += qh JOGGLEmax * fn_80082268(qh hull_dim);
        if (qh PRINTdim != 4 &&
            (qh PRINTcoplanar || qh PRINTspheres || qh PRINTcentrums)) {
            vertices = fn_1_2D2A2C(facetlist, facets, printall);
            if (qh PRINTspheres && qh PRINTdim <= 3)
                qh_printspheres(fp, vertices, qh PRINTradius);
            if (qh PRINTcoplanar || qh PRINTcentrums) {
                qh firstcentrum = True;
                if (qh PRINTcoplanar && !qh PRINTspheres) {
                    FOREACHvertex_(vertices)
                        fn_1_2CA5C0(fp, vertex->point, NULL, qh interior_point, qh PRINTradius);
                }
                FORALLfacet_(facetlist) {
                    if (!printall && qh_skipfacet(facet))
                        continue;
                    if (!facet->normal)
                        continue;
                    if (qh PRINTcentrums && qh PRINTdim <= 3)
                        fn_1_2CF2B4(fp, facet, qh PRINTcradius);
                    if (!qh PRINTcoplanar)
                        continue;
                    FOREACHpoint_(facet->coplanarset)
                        fn_1_2CA5C0(fp, point, facet->normal, NULL, qh PRINTradius);
                    FOREACHpoint_(facet->outsideset)
                        fn_1_2CA5C0(fp, point, facet->normal, NULL, qh PRINTradius);
                }
                FOREACHfacet_(facets) {
                    if (!printall && qh_skipfacet(facet))
                        continue;
                    if (!facet->normal)
                        continue;
                    if (qh PRINTcentrums && qh PRINTdim <= 3)
                        fn_1_2CF2B4(fp, facet, qh PRINTcradius);
                    if (!qh PRINTcoplanar)
                        continue;
                    FOREACHpoint_(facet->coplanarset)
                        fn_1_2CA5C0(fp, point, facet->normal, NULL, qh PRINTradius);
                    FOREACHpoint_(facet->outsideset)
                        fn_1_2CA5C0(fp, point, facet->normal, NULL, qh PRINTradius);
                }
            }
            fn_1_2E7638(&vertices);
        }
        qh visit_id++;
        break;
    case qh_PRINTids:
        fn_1_2BB1B4(fp, lbl_1_rodata_1F5B4, numfacets);
        break;
    case qh_PRINTincidences:
        if (qh VORONOI && qh PRINTprecision)
            fn_1_2BB1B4(qh ferr, lbl_1_rodata_205C8);
        qh printoutvar = qh vertex_id;
        if (qh hull_dim <= 3)
            fn_1_2BB1B4(fp, lbl_1_rodata_1F5B4, numfacets);
        else
            fn_1_2BB1B4(fp, lbl_1_rodata_1F5B4, numsimplicial + numridges);
        break;
    case qh_PRINTinner:
    case qh_PRINTnormals:
    case qh_PRINTouter:
        if (qh CDDoutput)
            fn_1_2BB1B4(fp, lbl_1_rodata_20610, qh rbox_command, qh qhull_command, numfacets,
                        qh hull_dim + 1);
        else
            fn_1_2BB1B4(fp, lbl_1_rodata_1FA1C, qh hull_dim + 1, numfacets);
        break;
    case qh_PRINTmathematica:
        if (qh hull_dim > 3)
            goto LABELnoformat;
        if (qh VORONOI)
            fn_1_2BB1B4(qh ferr, lbl_1_rodata_20630);
        fn_1_2BB1B4(fp, lbl_1_rodata_20668);
        qh printoutvar = 0;
        break;
    case qh_PRINTmerges:
        fn_1_2BB1B4(fp, lbl_1_rodata_1F5B4, numfacets);
        break;
    case qh_PRINTpointintersect:
        fn_1_2BB1B4(fp, lbl_1_rodata_1FA1C, qh hull_dim, numfacets);
        break;
    case qh_PRINTneighbors:
        fn_1_2BB1B4(fp, lbl_1_rodata_1F5B4, numfacets);
        break;
    case qh_PRINToff:
    case qh_PRINTtriangles:
        if (qh VORONOI)
            goto LABELnoformat;
        num = qh hull_dim;
        if (format == qh_PRINToff || qh hull_dim == 2) {
            fn_1_2BB1B4(fp, lbl_1_rodata_2066C, num,
                        qh num_points + fn_1_2E7D68(qh other_points), numfacets, totneighbors / 2);
        } else {
            qh printoutvar = qh num_points + fn_1_2E7D68(qh other_points);
            if (qh DELAUNAY)
                num--;
            fn_1_2BB1B4(fp, lbl_1_rodata_2066C, num, qh printoutvar + numfacets - numsimplicial,
                        numsimplicial + numridges, totneighbors / 2);
        }
        for (point = qh first_point, pointtemp = qh first_point + qh hull_dim * qh num_points;
             point < pointtemp; point += qh hull_dim) {
            pointT* coord = point;
            realT r;
            int k;

            if (!coord)
                continue;
            for (k = num; k--;) {
                r = *coord++;
                fn_1_2BB1B4(qh fout, lbl_1_rodata_1F4A0, r);
            }
            fn_1_2BB1B4(qh fout, lbl_1_rodata_1F490);
        }
        FOREACHpoint_(qh other_points) {
            pointT* coord = point;
            realT r;
            int k;

            for (k = num; k--;) {
                r = *coord++;
                fn_1_2BB1B4(qh fout, lbl_1_rodata_1F4A0, r);
            }
            fn_1_2BB1B4(qh fout, lbl_1_rodata_1F490);
        }
        if (format == qh_PRINTtriangles && qh hull_dim > 2) {
            FORALLfacet_(qh facet_list) {
                if (!facet->simplicial && facet->visitid)
                    fn_1_2CF8FC(qh fout, format, NULL, facet);
            }
        }
        break;
    case qh_PRINTpointnearest:
        fn_1_2BB1B4(fp, lbl_1_rodata_1F5B4, numcoplanars);
        break;
    case qh_PRINTpoints:
        if (!qh VORONOI)
            goto LABELnoformat;
        if (qh CDDoutput)
            fn_1_2BB1B4(fp, lbl_1_rodata_1FA00, qh rbox_command, qh qhull_command, numfacets,
                        qh hull_dim);
        else
            fn_1_2BB1B4(fp, lbl_1_rodata_1FA1C, qh hull_dim - 1, numfacets);
        break;
    case qh_PRINTvertices:
        fn_1_2BB1B4(fp, lbl_1_rodata_1F5B4, numfacets);
        break;
    default:
    LABELnoformat:
        fn_1_2BB1B4(qh ferr, lbl_1_rodata_2067C, qh hull_dim);
        fn_1_2ED2D0(qh_ERRqhull, NULL, NULL);
    }
}
