// main_rel unit .text 0x2C8D4C-0x2CAB18
// qhull (public source): global.c initialisation and teardown, then the
// Voronoi, neighbor and Geomview print routines of io.c. The first function
// joins qh_initqhull_start, qh_initqhull_mem and qh_initqhull_buffers with the
// input transformations.

#include "rel/qhull.h"

typedef void FILE;

extern "C" {
void fn_1_236D24(void* p);
void* fn_1_236CD0(unsigned int size, int align);
void fn_1_2BB1B4(FILE* fp, const char* fmt, ...);
void fn_1_2BC47C(realT* normal, int dim, boolT toporient, realT* minnorm, boolT* ismin);
void fn_1_2BFFC8(void);
void fn_1_2C0094(coordT** row);
void fn_1_2C0364(coordT* buffer, int dim, coordT** row);
void fn_1_2C0830(void);
void fn_1_2C2ADC(int dim, coordT** row);
double fn_1_2C4BF0(const char* s, char** end);
void fn_1_2C4D6C(char* command);
void fn_1_2C5474(int a, int b, int c, int d);
void fn_1_2CF8FC(FILE* fp, int format, const char* string, facetT* facet);
setT* fn_1_2D22C4(facetT* facetlist, setT* facets, boolT printall, boolT* islower, int* numcenters);
setT* fn_1_2D2A2C(facetT* facetlist, setT* facets, boolT printall);
pointT* fn_1_2D3334(vertexT* vertex, vertexT* vertexA, setT* centers, realT* offset);
void fn_1_2D3CDC(facetT* facetlist, setT* facets, boolT printall, int* numfacets, int* numsimplicial,
                 int* totneighbors, int* numridges, int* numcoplanars, int* numtricoplanars);
void fn_1_2D4040(void);  // qh_compare_facetvisit
void fn_1_2D45D8(int size);
void fn_1_2D46C4(void);
void fn_1_2D484C(int tracelevel, int alignment, int numsizes, int bufsize, int bufinit);
void fn_1_2D4A70(void* object, int size);
void* fn_1_2D4B38(int size);
int fn_1_2DA8F8(pointT* point);
void fn_1_2DBF9C(facetT* facet);
void fn_1_2DC700(void);
void fn_1_2DDB08(setT* set, pointT* point, void* elem);
void fn_1_2E0500(vertexT* vertex);
void fn_1_2E0828(int type);
void fn_1_2E6B58(setT* set, int idx, int size);
void fn_1_2E6D44(setT* set, int size);
setT* fn_1_2E7190(void);
void fn_1_2E7510(void);
void fn_1_2E7638(setT** set);
setT* fn_1_2E7AEC(int setsize);
int fn_1_2E7D68(setT* set);
setT* fn_1_2E84CC(int size);
int fn_1_2E894C(setT* set, void* elem);
void fn_1_2E8984(setT** setp);
void fn_1_2E89E4(setT** setp);
void* fn_1_2E9004(setT* set);
void* fn_1_2E9074(setT* set, void* oldelem);
void fn_1_2E99B4(setT** setp, void* newelem);
void fn_1_2EA998(void);
void fn_1_2ED2C4(void);
void fn_1_2ED2D0(int code, void* facet, void* ridge);
void fn_8007B464(void* base, int count, int size, void (*compare)(void));
void* memset(void*, int, unsigned long);

extern const char lbl_1_rodata_1F36C[];
extern const char lbl_1_rodata_1F3F4[];
extern const char lbl_1_rodata_1F424[];
extern const char lbl_1_rodata_1F480[];
extern const char lbl_1_rodata_1F48C[];
extern const char lbl_1_rodata_1F490[];
extern const char lbl_1_rodata_1F494[];
extern const char lbl_1_rodata_1F4A0[];
extern const char lbl_1_rodata_1F4A8[];
extern const char lbl_1_rodata_1F4EC[];
extern const double lbl_1_rodata_1F4F8;
extern const char lbl_1_rodata_1F500[];
extern const double lbl_1_rodata_1F518;
extern const char lbl_1_rodata_1F520[];
extern const char lbl_1_rodata_1F52C[];
extern const char lbl_1_rodata_1F57C[];
extern const char lbl_1_rodata_1F580[];
extern const char lbl_1_rodata_1F590[];
extern const char lbl_1_rodata_1F5B0[];
extern const char lbl_1_rodata_1F5B4[];
extern const char lbl_1_rodata_1F5B8[];
extern const char lbl_1_rodata_1F5C0[];
extern const char lbl_1_rodata_1F94C[];
extern const char lbl_1_rodata_1F954[];
extern const char lbl_1_rodata_1F9C8[];
extern const char lbl_1_rodata_1F9D8[];
extern const char lbl_1_rodata_1F9E8[];

void fn_1_2C9220(boolT allmem);
void fn_1_2C9574(void);
void fn_1_2CA674(FILE* fp, pointT* point, coordT* normal, pointT* center, realT radius, realT* color);
}

#define REALmax 3.40282347e38f

#define FOREACHfacet_(facets) FOREACHsetelement_(facetT, facets, facet)
#define FORALLfacet_(facetlist) \
    for (facet = (facetlist); facet && facet->next; facet = facet->next)

extern "C" void fn_1_2C8D4C(int a, int b, int c, int d)
{
    int i, k;

    fn_1_2C5474(a, b, c, d);
    if (qhmem.LASTsize == 0) {
        fn_1_2D484C(qh IStracing, 4, 18, 0x10000, 0x20000);
        fn_1_2D45D8(sizeof(vertexT));
        if (qh MERGING) {
            fn_1_2D45D8(sizeof(ridgeT));
            fn_1_2D45D8(sizeof(mergeT));
        }
        fn_1_2D45D8(sizeof(facetT));
        i = 8 + (qh hull_dim - 1) * 4;
        fn_1_2D45D8(i);
        fn_1_2D45D8(qh normal_size);
        fn_1_2D45D8(i + 4);
        fn_1_2ED2C4();
        fn_1_2D46C4();
    }
    qh TEMPsize = (qhmem.LASTsize - 8u) / 4;
    if (qh TEMPsize <= 0 || qh TEMPsize > qhmem.LASTsize)
        qh TEMPsize = 8;
    qh other_points = fn_1_2E84CC(qh TEMPsize);
    qh del_vertices = fn_1_2E84CC(qh TEMPsize);
    qh coplanarset = fn_1_2E84CC(qh TEMPsize);
    qh NEARzero = (realT*)fn_1_2D4B38(qh hull_dim * sizeof(realT));
    qh lower_threshold = (realT*)fn_1_2D4B38((qh input_dim + 1) * sizeof(realT));
    qh upper_threshold = (realT*)fn_1_2D4B38((qh input_dim + 1) * sizeof(realT));
    qh lower_bound = (realT*)fn_1_2D4B38((qh input_dim + 1) * sizeof(realT));
    qh upper_bound = (realT*)fn_1_2D4B38((qh input_dim + 1) * sizeof(realT));
    for (k = qh input_dim + 1; k--;) {
        qh lower_threshold[k] = -REALmax;
        qh upper_threshold[k] = REALmax;
        qh lower_bound[k] = -REALmax;
        qh upper_bound[k] = REALmax;
    }
    qh gm_matrix = (coordT*)fn_1_2D4B38((qh hull_dim + 1) * qh hull_dim * sizeof(coordT));
    qh gm_row = (coordT**)fn_1_2D4B38((qh hull_dim + 1) * sizeof(coordT*));
    fn_1_2C4D6C(qh qhull_command);
    if (qh PROJECTinput || (qh DELAUNAY && qh PROJECTdelaunay))
        fn_1_2C0830();
    if (qh SCALEinput)
        fn_1_2BFFC8();
    if (qh ROTATErandom >= 0) {
        fn_1_2C0364(qh gm_matrix, qh hull_dim, qh gm_row);
        if (qh DELAUNAY) {
            int lastk = qh hull_dim - 1;
            for (k = 0; k < lastk; k++) {
                qh gm_row[k][lastk] = 0.0f;
                qh gm_row[lastk][k] = 0.0f;
            }
            qh gm_row[lastk][lastk] = 1.0f;
        }
        fn_1_2C2ADC(qh hull_dim, qh gm_row);
        fn_1_2C0094(qh gm_row);
    }
}

// qh_freeqhull
extern "C" void fn_1_2C91C4(boolT allmem)
{
    qh NOerrexit = True;
    fn_1_2C9220(allmem);
    fn_1_2C9574();
    fn_1_2EA998();
    memset(&lbl_1_bss_673E0, 0, sizeof(qhT));
    qh NOerrexit = True;
}

// qh_freebuild
extern "C" void fn_1_2C9220(boolT allmem)
{
    facetT* facet;
    vertexT* vertex;
    ridgeT *ridge, **ridgep;
    mergeT *merge, **mergep;

    if (qh del_vertices)
        fn_1_2E6D44(qh del_vertices, 0);
    if (allmem) {
        fn_1_2E0828(0);
        while ((vertex = qh vertex_list)) {
            if (vertex->next)
                fn_1_2E0500(vertex);
            else {
                fn_1_2D4A70(vertex, sizeof(vertexT));
                qh newvertex_list = qh vertex_list = NULL;
            }
        }
    } else if (qh VERTEXneighbors) {
        FORALLvertices
            fn_1_2E8984(&vertex->neighbors);
    }
    qh VERTEXneighbors = False;
    qh GOODclosest = NULL;
    if (allmem) {
        FORALLfacet_(qh facet_list) {
            FOREACHridge_(facet->ridges)
                ridge->seen = False;
        }
        FORALLfacet_(qh facet_list) {
            if (facet->visible) {
                FOREACHridge_(facet->ridges) {
                    if (!otherfacet_(ridge, facet)->visible)
                        ridge->seen = True;
                }
            }
        }
        while ((facet = qh facet_list)) {
            FOREACHridge_(facet->ridges) {
                if (ridge->seen) {
                    fn_1_2E89E4(&ridge->vertices);
                    fn_1_2D4A70(ridge, sizeof(ridgeT));
                } else
                    ridge->seen = True;
            }
            fn_1_2E89E4(&facet->outsideset);
            fn_1_2E89E4(&facet->coplanarset);
            fn_1_2E89E4(&facet->neighbors);
            fn_1_2E89E4(&facet->ridges);
            fn_1_2E89E4(&facet->vertices);
            if (facet->next)
                fn_1_2DBF9C(facet);
            else {
                fn_1_2D4A70(facet, sizeof(facetT));
                qh visible_list = qh newfacet_list = qh facet_list = NULL;
            }
        }
    } else {
        FORALLfacet_(qh facet_list) {
            fn_1_2E8984(&facet->outsideset);
            fn_1_2E8984(&facet->coplanarset);
            if (!facet->simplicial) {
                fn_1_2E8984(&facet->neighbors);
                fn_1_2E8984(&facet->ridges);
                fn_1_2E8984(&facet->vertices);
            }
        }
    }
    fn_1_2E89E4(&qh hash_table);
    fn_1_2D4A70(qh interior_point, qh normal_size);
    qh interior_point = NULL;
    FOREACHsetelement_(mergeT, qh facet_mergeset, merge)
        fn_1_2D4A70(merge, sizeof(mergeT));
    qh facet_mergeset = NULL;
    qh degen_mergeset = NULL;
    fn_1_2E7510();
}

// qh_freebuffers
extern "C" void fn_1_2C9574(void)
{
    fn_1_2D4A70(qh NEARzero, qh hull_dim * sizeof(realT));
    fn_1_2D4A70(qh lower_threshold, (qh input_dim + 1) * sizeof(realT));
    fn_1_2D4A70(qh upper_threshold, (qh input_dim + 1) * sizeof(realT));
    fn_1_2D4A70(qh lower_bound, (qh input_dim + 1) * sizeof(realT));
    fn_1_2D4A70(qh upper_bound, (qh input_dim + 1) * sizeof(realT));
    fn_1_2D4A70(qh gm_matrix, (qh hull_dim + 1) * qh hull_dim * sizeof(coordT));
    fn_1_2D4A70(qh gm_row, (qh hull_dim + 1) * sizeof(coordT*));
    qh NEARzero = qh lower_threshold = qh upper_threshold = NULL;
    qh lower_bound = qh upper_bound = NULL;
    qh gm_matrix = NULL;
    qh gm_row = NULL;
    fn_1_2E89E4(&qh other_points);
    fn_1_2E89E4(&qh del_vertices);
    fn_1_2E89E4(&qh coplanarset);
    if (qh line)
        fn_1_236D24(qh line);
    if (qh half_space)
        fn_1_236D24(qh half_space);
    if (qh temp_malloc)
        fn_1_236D24(qh temp_malloc);
    if (qh feasible_point)
        fn_1_236D24(qh feasible_point);
    if (qh feasible_string)
        fn_1_236D24(qh feasible_string);
    qh line = qh feasible_string = NULL;
    qh half_space = qh feasible_point = qh temp_malloc = NULL;
    if (qh first_point && qh POINTSmalloc) {
        fn_1_236D24(qh first_point);
        qh first_point = NULL;
    }
    if (qh input_points && qh input_malloc) {
        fn_1_236D24(qh input_points);
        qh input_points = NULL;
    }
}

// qh_appendprint
extern "C" void fn_1_2C9794(int format)
{
    int i;
#define printout ((int*)&qh PRINTout0)

    for (i = 0; i < 28; i++) {
        if (printout[i] == format && format != 21)
            break;
        if (!printout[i]) {
            printout[i] = format;
            break;
        }
    }
#undef printout
}

// qh_setfeasible
extern "C" void fn_1_2C97EC(int dim)
{
    int tokcount = 0;
    char* s;
    coordT *coords, value;

    if (!(s = qh feasible_string)) {
        fn_1_2BB1B4(qh ferr, lbl_1_rodata_1F36C);
        fn_1_2ED2D0(1, NULL, NULL);
    }
    if (!(qh feasible_point = (pointT*)fn_1_236CD0(dim * sizeof(coordT), 0x12))) {
        fn_1_2BB1B4(qh ferr, lbl_1_rodata_1F3F4);
        fn_1_2ED2D0(4, NULL, NULL);
    }
    coords = qh feasible_point;
    while (*s) {
        value = fn_1_2C4BF0(s, &s);
        if (++tokcount > dim) {
            fn_1_2BB1B4(qh ferr, lbl_1_rodata_1F424, qh feasible_string, dim);
            break;
        }
        *(coords++) = value;
        if (*s)
            s++;
    }
    while (++tokcount <= dim)
        *(coords++) = 0.0f;
}

// qh_printvridge
extern "C" void fn_1_2C9948(FILE* fp, vertexT* vertex, vertexT* vertexA, setT* centers)
{
    facetT *facet, **facetp;

    fn_1_2BB1B4(fp, lbl_1_rodata_1F480, fn_1_2E7D68(centers) + 2, fn_1_2DA8F8(vertex->point),
                fn_1_2DA8F8(vertexA->point));
    FOREACHfacet_(centers)
        fn_1_2BB1B4(fp, lbl_1_rodata_1F48C, facet->visitid);
    fn_1_2BB1B4(fp, lbl_1_rodata_1F490);
}

// qh_printvnorm
extern "C" void fn_1_2C9A24(FILE* fp, vertexT* vertex, vertexT* vertexA, setT* centers)
{
    pointT* normal;
    realT offset;
    int k;

    normal = fn_1_2D3334(vertex, vertexA, centers, &offset);
    fn_1_2BB1B4(fp, lbl_1_rodata_1F494, qh hull_dim + 2, fn_1_2DA8F8(vertex->point),
                fn_1_2DA8F8(vertexA->point));
    for (k = 0; k < qh hull_dim - 1; k++)
        fn_1_2BB1B4(fp, lbl_1_rodata_1F4A0, normal[k]);
    fn_1_2BB1B4(fp, lbl_1_rodata_1F4A0, offset);
    fn_1_2BB1B4(fp, lbl_1_rodata_1F490);
}

// qh_order_vertexneighbors, inlined in both callers
static inline void order_vertexneighbors(vertexT* vertex)
{
    setT* newset;
    facetT *facet, *neighbor, **neighborp;

    newset = fn_1_2E7AEC(fn_1_2E7D68(vertex->neighbors));
    facet = (facetT*)fn_1_2E9004(vertex->neighbors);
    fn_1_2E99B4(&newset, facet);
    while (fn_1_2E7D68(vertex->neighbors)) {
        FOREACHsetelement_(facetT, vertex->neighbors, neighbor) {
            if (fn_1_2E894C(facet->neighbors, neighbor)) {
                fn_1_2E9074(vertex->neighbors, neighbor);
                fn_1_2E99B4(&newset, neighbor);
                facet = neighbor;
                break;
            }
        }
        if (!neighbor) {
            fn_1_2BB1B4(qh ferr, lbl_1_rodata_1F52C, vertex->id, facet->id);
            fn_1_2ED2D0(5, facet, NULL);
        }
    }
    fn_1_2E89E4(&vertex->neighbors);
    fn_1_2E7190();
    vertex->neighbors = newset;
}

// qh_printvoronoi
extern "C" void fn_1_2C9B18(FILE* fp, int format, facetT* facetlist, setT* facets, boolT printall)
{
    int k, i, n, numcenters, numvertices = 0, numneighbors, numinf, vid = 1;
    facetT *facet, **facetp, *neighbor, **neighborp;
    setT* vertices;
    vertexT* vertex;
    boolT islower;
    unsigned int numfacets = qh num_facets;

    vertices = fn_1_2D22C4(facetlist, facets, printall, &islower, &numcenters);
    if (vertices) {
        n = fn_1_2E7D68(vertices);
        for (i = 0; i < n; i++) {
            if ((vertex = (vertexT*)vertices->e[i])) {
                numvertices++;
                numneighbors = numinf = 0;
                FOREACHsetelement_(facetT, vertex->neighbors, neighbor) {
                    if (neighbor->visitid == 0)
                        numinf = 1;
                    else if (neighbor->visitid < numfacets)
                        numneighbors++;
                }
                if (numinf && !numneighbors) {
                    vertices->e[i] = NULL;
                    numvertices--;
                }
            }
        }
    }
    if (format == 7)
        fn_1_2BB1B4(fp, lbl_1_rodata_1F4A8, numcenters, numvertices);
    else
        fn_1_2BB1B4(fp, lbl_1_rodata_1F4EC, qh hull_dim - 1, numcenters, fn_1_2E7D68(vertices));
    if (format == 7) {
        for (k = qh hull_dim - 1; k--;)
            fn_1_2BB1B4(fp, lbl_1_rodata_1F4A0, lbl_1_rodata_1F4F8);
        fn_1_2BB1B4(fp, lbl_1_rodata_1F500);
    } else {
        for (k = qh hull_dim - 1; k--;)
            fn_1_2BB1B4(fp, lbl_1_rodata_1F4A0, lbl_1_rodata_1F518);
        fn_1_2BB1B4(fp, lbl_1_rodata_1F490);
    }
    FORALLfacet_(facetlist) {
        if (facet->visitid && facet->visitid < numfacets) {
            if (format == 7)
                fn_1_2BB1B4(fp, lbl_1_rodata_1F520, vid++, facet->id);
            fn_1_2CF8FC(fp, format, NULL, facet);
        }
    }
    FOREACHfacet_(facets) {
        if (facet->visitid && facet->visitid < numfacets) {
            if (format == 7)
                fn_1_2BB1B4(fp, lbl_1_rodata_1F520, vid++, facet->id);
            fn_1_2CF8FC(fp, format, NULL, facet);
        }
    }
    if (vertices) {
        n = fn_1_2E7D68(vertices);
        for (i = 0; i < n; i++) {
            vertex = (vertexT*)vertices->e[i];
            numneighbors = 0;
            numinf = 0;
            if (vertex) {
                if (qh hull_dim == 3)
                    order_vertexneighbors(vertex);
                else if (qh hull_dim >= 4)
                    fn_8007B464(&vertex->neighbors->e[0], fn_1_2E7D68(vertex->neighbors),
                                sizeof(facetT*), fn_1_2D4040);
                FOREACHsetelement_(facetT, vertex->neighbors, neighbor) {
                    if (neighbor->visitid == 0)
                        numinf = 1;
                    else if (neighbor->visitid < numfacets)
                        numneighbors++;
                }
            }
            if (format == 7) {
                if (vertex) {
                    fn_1_2BB1B4(fp, lbl_1_rodata_1F57C, numneighbors);
                    FOREACHsetelement_(facetT, vertex->neighbors, neighbor) {
                        if (neighbor->visitid && neighbor->visitid < numfacets)
                            fn_1_2BB1B4(fp, lbl_1_rodata_1F48C, neighbor->visitid);
                    }
                    fn_1_2BB1B4(fp, lbl_1_rodata_1F580, i, vertex->id);
                } else
                    fn_1_2BB1B4(fp, lbl_1_rodata_1F590, i);
            } else {
                if (numinf)
                    numneighbors++;
                fn_1_2BB1B4(fp, lbl_1_rodata_1F57C, numneighbors);
                if (vertex) {
                    FOREACHsetelement_(facetT, vertex->neighbors, neighbor) {
                        if (neighbor->visitid == 0) {
                            if (numinf) {
                                numinf = 0;
                                fn_1_2BB1B4(fp, lbl_1_rodata_1F48C, neighbor->visitid);
                            }
                        } else if (neighbor->visitid < numfacets)
                            fn_1_2BB1B4(fp, lbl_1_rodata_1F48C, neighbor->visitid);
                    }
                }
                fn_1_2BB1B4(fp, lbl_1_rodata_1F490);
            }
        }
    }
    if (format == 7)
        fn_1_2BB1B4(fp, lbl_1_rodata_1F5B0);
    fn_1_2E7638(&vertices);
}

// qh_printvneighbors
extern "C" void fn_1_2CA188(FILE* fp, facetT* facetlist, setT* facets, boolT printall)
{
    int numfacets, numsimplicial, numridges, totneighbors, numneighbors, numcoplanars, numtricoplanars;
    setT *vertices, *vertex_points, *coplanar_points;
    int numpoints = qh num_points + fn_1_2E7D68(qh other_points);
    vertexT *vertex, **vertexp;
    int i, n;
    facetT *facet, **facetp, *neighbor, **neighborp;
    pointT *point, **pointp;

    fn_1_2D3CDC(facetlist, facets, printall, &numfacets, &numsimplicial, &totneighbors, &numridges,
                &numcoplanars, &numtricoplanars);
    fn_1_2BB1B4(fp, lbl_1_rodata_1F5B4, numpoints);
    fn_1_2DC700();
    vertices = fn_1_2D2A2C(facetlist, facets, printall);
    vertex_points = fn_1_2E7AEC(numpoints);
    coplanar_points = fn_1_2E7AEC(numpoints);
    fn_1_2E6B58(vertex_points, 0, numpoints);
    fn_1_2E6B58(coplanar_points, 0, numpoints);
    FOREACHvertex_(vertices)
        fn_1_2DDB08(vertex_points, vertex->point, vertex);
    FORALLfacet_(facetlist) {
        FOREACHsetelement_(pointT, facet->coplanarset, point)
            fn_1_2DDB08(coplanar_points, point, facet);
    }
    FOREACHfacet_(facets) {
        FOREACHsetelement_(pointT, facet->coplanarset, point)
            fn_1_2DDB08(coplanar_points, point, facet);
    }
    if (vertex_points) {
        n = fn_1_2E7D68(vertex_points);
        for (i = 0; i < n; i++) {
            if ((vertex = (vertexT*)vertex_points->e[i])) {
                numneighbors = fn_1_2E7D68(vertex->neighbors);
                fn_1_2BB1B4(fp, lbl_1_rodata_1F57C, numneighbors);
                if (qh hull_dim == 3)
                    order_vertexneighbors(vertex);
                else if (qh hull_dim >= 4)
                    fn_8007B464(&vertex->neighbors->e[0], numneighbors, sizeof(facetT*), fn_1_2D4040);
                FOREACHsetelement_(facetT, vertex->neighbors, neighbor)
                    fn_1_2BB1B4(fp, lbl_1_rodata_1F48C,
                                neighbor->visitid ? neighbor->visitid - 1 : -neighbor->id);
                fn_1_2BB1B4(fp, lbl_1_rodata_1F490);
            } else if ((facet = (facetT*)coplanar_points->e[i]))
                fn_1_2BB1B4(fp, lbl_1_rodata_1F5B8,
                            facet->visitid ? facet->visitid - 1 : -facet->id);
            else
                fn_1_2BB1B4(fp, lbl_1_rodata_1F5C0);
        }
    }
    fn_1_2E7638(&coplanar_points);
    fn_1_2E7638(&vertex_points);
    fn_1_2E7638(&vertices);
}

// qh_printpointvect2
extern "C" void fn_1_2CA5C0(FILE* fp, pointT* point, coordT* normal, pointT* center, realT radius)
{
    realT red[3] = {1.0f, 0.0f, 0.0f}, yellow[3] = {1.0f, 1.0f, 0.0f};

    fn_1_2CA674(fp, point, normal, center, radius, red);
    fn_1_2CA674(fp, point, normal, center, -radius, yellow);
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

// qh_printline3geom
static inline void printline3geom(FILE* fp, pointT* pointA, pointT* pointB, realT* color)
{
    int k;
    realT pA[4], pB[4];

    projectdim3(pointA, pA);
    projectdim3(pointB, pB);
    if ((float)__fabs(pA[0] - pB[0]) > 1e-3 || (float)__fabs(pA[1] - pB[1]) > 1e-3 ||
        (float)__fabs(pA[2] - pB[2]) > 1e-3) {
        fn_1_2BB1B4(fp, lbl_1_rodata_1F9C8);
        for (k = 0; k < 3; k++)
            fn_1_2BB1B4(fp, lbl_1_rodata_1F94C, pB[k]);
        fn_1_2BB1B4(fp, lbl_1_rodata_1F954, fn_1_2DA8F8(pointB));
    } else
        fn_1_2BB1B4(fp, lbl_1_rodata_1F9D8);
    for (k = 0; k < 3; k++)
        fn_1_2BB1B4(fp, lbl_1_rodata_1F94C, pA[k]);
    fn_1_2BB1B4(fp, lbl_1_rodata_1F954, fn_1_2DA8F8(pointA));
    fn_1_2BB1B4(fp, lbl_1_rodata_1F9E8, color[0], color[1], color[2]);
}

// qh_printpointvect
extern "C" void fn_1_2CA674(FILE* fp, pointT* point, coordT* normal, pointT* center, realT radius,
                            realT* color)
{
    realT diff[4], pointA[4];
    int k;

    for (k = qh hull_dim; k--;) {
        if (center)
            diff[k] = point[k] - center[k];
        else if (normal)
            diff[k] = normal[k];
        else
            diff[k] = 0.0f;
    }
    if (center)
        fn_1_2BC47C(diff, qh hull_dim, True, NULL, NULL);
    for (k = qh hull_dim; k--;)
        pointA[k] = point[k] + diff[k] * radius;
    printline3geom(fp, point, pointA, color);
}
