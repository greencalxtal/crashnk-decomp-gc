// main_rel unit .text 0x2BFD3C-0x2C1F68: qhull (transferred from public
// qhull 2003.1, geom.c/geom2.c, REALfloat 1): qh_scalelast, qh_scaleinput,
// qh_rotateinput, qh_randommatrix, qh_randomfactor, qh_srand, qh_rand,
// qh_projectpoints, qh_projectinput, qh_printpoints, qh_printmatrix,
// qh_pointdist, qh_outerinner, qh_orientoutside, qh_maxsimplex.

#include "rel/qhull.h"

extern "C" {
extern float __float_max[];
extern float __float_nan[];
extern int lbl_1_data_38C00; // qh_rand_seed

extern char lbl_1_rodata_1CA20[];
extern char lbl_1_rodata_1CA9C[];
extern char lbl_1_rodata_1CAA0[];
extern char lbl_1_rodata_1CAA8[];
extern char lbl_1_rodata_1CBE4[];
extern char lbl_1_rodata_1CC70[];
extern char lbl_1_rodata_1CDC4[];
extern char lbl_1_rodata_1CDF8[];
extern char lbl_1_rodata_1CDFC[];
extern char lbl_1_rodata_1CE20[];
extern char lbl_1_rodata_1CE48[];
extern char lbl_1_rodata_1CE9C[];
extern char lbl_1_rodata_1CEF4[];
extern char lbl_1_rodata_1CF2C[];
extern char lbl_1_rodata_1CF90[];
extern char lbl_1_rodata_1CFB0[];
extern char lbl_1_rodata_1CFCC[];
extern char lbl_1_rodata_1D030[];
extern char lbl_1_rodata_1D08C[];
extern char lbl_1_rodata_1D0D0[];

void* fn_1_236CD0(unsigned size, int align);                  // malloc
void fn_1_236D24(void* p);                               // free
void fn_1_2396A0(void* dst, void* src, int size);        // memcpy
void fn_1_2396C0(void* dst, int c, unsigned size);            // memset
void fn_1_2BB1B4(void* ferr, const char* fmt, ...);      // fprintf
void fn_1_2BD388(realT** rows, int dim, int ncols, boolT* sign, boolT* nearzero); // qh_gausselim
void fn_1_2BE5E0(pointT* point, facetT* facet, realT* dist); // qh_distplane
void fn_1_2BF95C(pointT* points, int numpoints, int dim, realT* newlows, realT* newhighs);
void fn_1_2D4A70(void* object, int size);                // qh_memfree
void* fn_1_2D4B38(int size);                             // qh_memalloc
int fn_1_2DA8F8(pointT* point);                          // qh_pointid
void fn_1_2E4294(const char* msg);                       // qh_precision
void fn_1_2E6CD8(setT** setp, void* elem);               // qh_setunique
int fn_1_2E7D68(setT* set);                              // qh_setsize
int fn_1_2E894C(setT* set, void* elem);                  // qh_setin
void fn_1_2E99B4(setT** setp, void* elem);               // qh_setappend
void fn_1_2ED2D0(int exitcode, facetT* facet, ridgeT* ridge); // qh_errexit
double fn_80082268(double x);                            // sqrt

void fn_1_2BFD3C(coordT* points, int numpoints, int dim, coordT low, coordT high, coordT newhigh);
void fn_1_2C05BC(signed char* project, int n, realT* points, int numpoints, int dim,
                 realT* newpoints, int newdim);
}

#define REALmax (__float_max[0])

// qh_divzero
static inline realT divzero(realT numer, realT denom, realT mindenom1, boolT* zerodiv) {
    realT temp, numerx, denomx;

    if (numer < mindenom1 && numer > -mindenom1) {
        numerx = numer < 0.0f ? -numer : numer;
        denomx = denom < 0.0f ? -denom : denom;
        if (numerx < denomx) {
            *zerodiv = False;
            return numer / denom;
        }
        *zerodiv = True;
        return 0.0f;
    }
    temp = denom / numer;
    if (temp > mindenom1 || temp < -mindenom1) {
        *zerodiv = False;
        return numer / denom;
    }
    *zerodiv = True;
    return 0.0f;
}

// qh_rand
static inline int qhrand(void) {
    int seed = lbl_1_data_38C00;
    int hi = seed / 127773;
    int lo = seed % 127773;
    int test = 16807 * lo - 2836 * hi;

    if (test > 0)
        seed = test;
    else
        seed = test + 2147483647;
    lbl_1_data_38C00 = seed;
    return seed;
}

// qh_copypoints
static inline pointT* copypoints(coordT* points, int numpoints, int dimension) {
    int size = numpoints * dimension * sizeof(coordT);
    pointT* newpoints = (pointT*)fn_1_236CD0(size, 0x12);

    if (!newpoints) {
        fn_1_2BB1B4(qh ferr, lbl_1_rodata_1CDC4, numpoints);
        fn_1_2ED2D0(4, NULL, NULL);
    }
    fn_1_2396A0(newpoints, points, size);
    return newpoints;
}

// qh_printmatrix
static inline void printmatrix(void* fp, const char* string, realT** rows, int numrow,
                               int numcol) {
    realT* rowp;
    realT r;
    int i, k;

    fn_1_2BB1B4(fp, lbl_1_rodata_1CDF8, string);
    for (i = 0; i < numrow; i++) {
        rowp = rows[i];
        for (k = 0; k < numcol; k++) {
            r = *rowp++;
            fn_1_2BB1B4(fp, lbl_1_rodata_1CE20, r);
        }
        fn_1_2BB1B4(fp, lbl_1_rodata_1CAA8);
    }
}

// MSL sqrtf as retail inlined it
static inline int msl_fpclassifyf(float x) {
    switch ((*(int*)&x) & 0x7f800000) {
    case 0x7f800000:
        if ((*(int*)&x) & 0x007fffff)
            return 1;
        return 2;
    case 0:
        if ((*(int*)&x) & 0x007fffff)
            return 5;
        return 3;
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
        return __float_nan[0];
    } else if (msl_fpclassifyf(x) == 1) {
        return __float_nan[0];
    }
    return x;
}

// qh_determinant
static inline realT determinant(realT** rows, int dim, boolT* nearzero) {
    realT det = 0.0f;
    boolT sign = False;
    int i;

    *nearzero = False;
    if (dim < 2) {
        fn_1_2BB1B4(qh ferr, lbl_1_rodata_1CA20);
        fn_1_2ED2D0(qh_ERRqhull, NULL, NULL);
    } else if (dim == 2) {
        det = rows[0][0] * rows[1][1] - rows[0][1] * rows[1][0];
        if ((det < 0.0f ? -det : det) < qh NEARzero[1])
            *nearzero = True;
    } else if (dim == 3) {
        det = rows[0][0] * (rows[1][1] * rows[2][2] - rows[1][2] * rows[2][1])
              - rows[1][0] * (rows[0][1] * rows[2][2] - rows[0][2] * rows[2][1])
              + rows[2][0] * (rows[0][1] * rows[1][2] - rows[0][2] * rows[1][1]);
        if ((det < 0.0f ? -det : det) < qh NEARzero[2])
            *nearzero = True;
    } else {
        fn_1_2BD388(rows, dim, dim, &sign, nearzero);
        det = 1.0f;
        for (i = dim; i--;)
            det *= rows[i][i];
        if (sign)
            det = -det;
    }
    return det;
}

// qh_detsimplex
static inline realT detsimplex(pointT* apex, setT* points, int dim, boolT* nearzero) {
    pointT *coorda, *coordp, *point, **pointp;
    coordT* gmcoord;
    coordT** rows;
    int k, i = 0;

    zinc_(Zdetsimplex);
    gmcoord = qh gm_matrix;
    rows = qh gm_row;
    FOREACHsetelement_(pointT, points, point) {
        if (i == dim)
            break;
        rows[i++] = gmcoord;
        coordp = point;
        coorda = apex;
        for (k = dim; k--;)
            *(gmcoord++) = *coordp++ - *coorda++;
    }
    if (i < dim) {
        fn_1_2BB1B4(qh ferr, lbl_1_rodata_1D08C, i, dim);
        fn_1_2ED2D0(qh_ERRqhull, NULL, NULL);
    }
    return determinant(rows, dim, nearzero);
}

// qh_scalelast
extern "C" void fn_1_2BFD3C(coordT* points, int numpoints, int dim, coordT low, coordT high,
                            coordT newhigh) {
    realT scale, shift;
    coordT* coord;
    int i;
    boolT nearzero = False;

    qh last_low = low;
    qh last_high = high;
    qh last_newhigh = newhigh;
    scale = divzero(newhigh, high - low, qh MINdenom_1, &nearzero);
    if (nearzero) {
        if (qh DELAUNAY)
            fn_1_2BB1B4(qh ferr, lbl_1_rodata_1CBE4);
        else
            fn_1_2BB1B4(qh ferr, lbl_1_rodata_1CC70, newhigh, low, high, high - low);
        fn_1_2ED2D0(1, NULL, NULL);
    }
    shift = -low * newhigh / (high - low);
    coord = points + dim - 1;
    for (i = numpoints; i--; coord += dim)
        *coord = *coord * scale + shift;
}

// qh_scaleinput
extern "C" void fn_1_2BFFC8(void) {
    if (!qh POINTSmalloc) {
        qh first_point = copypoints(qh first_point, qh num_points, qh hull_dim);
        qh POINTSmalloc = True;
    }
    fn_1_2BF95C(qh first_point, qh num_points, qh hull_dim, qh lower_bound, qh upper_bound);
}

// qh_rotateinput (qh_rotatepoints inlined)
extern "C" void fn_1_2C0094(realT** row) {
    realT *points, *point, *rowi, *coord = NULL, sum, *newval;
    int i, j, k, numpoints, dim;

    if (!qh POINTSmalloc) {
        qh first_point = copypoints(qh first_point, qh num_points, qh hull_dim);
        qh POINTSmalloc = True;
    }
    points = qh first_point;
    numpoints = qh num_points;
    dim = qh hull_dim;
    if (qh IStracing >= 1)
        printmatrix(qh ferr, lbl_1_rodata_1CDFC, row, dim, dim);
    for (point = points, j = numpoints; j--; point += dim) {
        newval = row[dim];
        for (i = 0; i < dim; i++) {
            rowi = row[i];
            coord = point;
            for (sum = 0.0f, k = dim; k--;)
                sum += *rowi++ * *coord++;
            *(newval++) = sum;
        }
        for (k = dim; k--;)
            *(--coord) = *(--newval);
    }
}

// qh_randommatrix
extern "C" void fn_1_2C0364(realT* buffer, int dim, realT** rows) {
    int i, k;
    realT **rowi, *coord, realr;

    coord = buffer;
    rowi = rows;
    for (i = 0; i < dim; i++) {
        *(rowi++) = coord;
        for (k = 0; k < dim; k++) {
            realr = qhrand();
            *(coord++) = 2.0 * realr / 2147483648.0 - 1.0;
        }
    }
    *rowi = coord;
}

// qh_randomfactor
extern "C" realT fn_1_2C0464(void) {
    realT randr = qhrand();

    return randr * qh RANDOMa + qh RANDOMb;
}

// qh_srand
extern "C" void fn_1_2C050C(int seed) {
    if (seed < 1)
        lbl_1_data_38C00 = 1;
    else if (seed >= 2147483647)
        lbl_1_data_38C00 = 2147483646;
    else
        lbl_1_data_38C00 = seed;
}

// qh_rand
extern "C" int fn_1_2C0550(void) {
    return qhrand();
}

// qh_projectpoints
extern "C" void fn_1_2C05BC(signed char* project, int n, realT* points, int numpoints, int dim,
                            realT* newpoints, int newdim) {
    int testdim = dim, oldk = 0, newk = 0, i, j = 0, k;
    realT *newp, *oldp;

    for (k = 0; k < n; k++)
        testdim += project[k];
    if (testdim != newdim) {
        fn_1_2BB1B4(qh ferr, lbl_1_rodata_1CE48, newdim, testdim);
        fn_1_2ED2D0(qh_ERRqhull, NULL, NULL);
    }
    for (j = 0; j < n; j++) {
        if (project[j] == -1)
            oldk++;
        else {
            newp = newpoints + newk++;
            if (project[j] == +1) {
                if (oldk >= dim)
                    continue;
                oldp = points + oldk;
            } else
                oldp = points + oldk++;
            for (i = numpoints; i--;) {
                *newp = *oldp;
                newp += newdim;
                oldp += dim;
            }
        }
        if (oldk >= dim)
            break;
    }
}

// qh_projectinput (qh_setdelaunay inlined)
extern "C" void fn_1_2C0830(void) {
    int k, i;
    int newdim = qh input_dim, newnum = qh num_points;
    signed char* project;
    int size = (qh input_dim + 1) * sizeof(*project);
    pointT *newpoints, *coord, *infinity;
    realT paraboloid, maxboloid = 0.0f;

    project = (signed char*)fn_1_2D4B38(size);
    fn_1_2396C0(project, 0, size);
    for (k = 0; k < qh input_dim; k++) {
        if (qh lower_bound[k] == 0.0f && qh upper_bound[k] == 0.0f) {
            project[k] = -1;
            newdim--;
        }
    }
    if (qh DELAUNAY) {
        project[k] = 1;
        newdim++;
        if (qh ATinfinity)
            newnum++;
    }
    if (newdim != qh hull_dim) {
        fn_1_2BB1B4(qh ferr, lbl_1_rodata_1CE9C, newdim, qh hull_dim);
        fn_1_2ED2D0(qh_ERRqhull, NULL, NULL);
    }
    newpoints = (pointT*)fn_1_236CD0(newnum * newdim * sizeof(coordT), 0x12);
    if (!newpoints) {
        fn_1_2BB1B4(qh ferr, lbl_1_rodata_1CEF4, qh num_points);
        fn_1_2ED2D0(4, NULL, NULL);
    }
    fn_1_2C05BC(project, qh input_dim + 1, qh first_point, qh num_points, qh input_dim,
                newpoints, newdim);
    fn_1_2C05BC(project, qh input_dim + 1, qh lower_bound, 1, qh input_dim + 1,
                qh lower_bound, newdim + 1);
    fn_1_2C05BC(project, qh input_dim + 1, qh upper_bound, 1, qh input_dim + 1,
                qh upper_bound, newdim + 1);
    if (qh HALFspace) {
        if (!qh feasible_point) {
            fn_1_2BB1B4(qh ferr, lbl_1_rodata_1CF2C);
            fn_1_2ED2D0(qh_ERRqhull, NULL, NULL);
        }
        fn_1_2C05BC(project, qh input_dim, qh feasible_point, 1, qh input_dim,
                    qh feasible_point, newdim);
    }
    fn_1_2D4A70(project, (qh input_dim + 1) * sizeof(*project));
    if (qh POINTSmalloc)
        fn_1_236D24(qh first_point);
    qh first_point = newpoints;
    qh POINTSmalloc = True;
    if (qh DELAUNAY && qh ATinfinity) {
        coord = qh first_point;
        infinity = qh first_point + qh hull_dim * qh num_points;
        for (k = qh hull_dim - 1; k--;)
            infinity[k] = 0.0f;
        for (i = qh num_points; i--;) {
            paraboloid = 0.0f;
            // retail counts k down here (public 2003.1 counts up)
            for (k = qh hull_dim - 1; k--;) {
                paraboloid += *coord * *coord;
                infinity[k] += *coord;
                coord++;
            }
            *(coord++) = paraboloid;
            if (maxboloid < paraboloid)
                maxboloid = paraboloid;
        }
        for (k = qh hull_dim - 1; k--;)
            *(coord++) /= qh num_points;
        *(coord++) = maxboloid * 1.1;
        qh num_points++;
    } else if (qh DELAUNAY) {
        coordT* coordp = qh first_point;
        coordT c;
        int dim = qh hull_dim, count = qh num_points;
        pointT* points = qh first_point;

        for (i = 0; i < count; i++) {
            c = *coordp++;
            paraboloid = c * c;
            for (k = dim - 2; k--;) {
                c = *coordp++;
                paraboloid += c * c;
            }
            *coordp++ = paraboloid;
        }
        if (qh last_low < REALmax * 0.5f)
            fn_1_2BFD3C(points, count, dim, qh last_low, qh last_high, qh last_newhigh);
    }
}

// qh_printpoints
extern "C" void fn_1_2C0FD0(void* fp, const char* string, setT* points) {
    pointT *point, **pointp;

    if (string) {
        fn_1_2BB1B4(fp, lbl_1_rodata_1CA9C, string);
        FOREACHsetelement_(pointT, points, point)
            fn_1_2BB1B4(fp, lbl_1_rodata_1CAA0, fn_1_2DA8F8(point));
        fn_1_2BB1B4(fp, lbl_1_rodata_1CAA8);
    } else {
        FOREACHsetelement_(pointT, points, point)
            fn_1_2BB1B4(fp, lbl_1_rodata_1CF90, fn_1_2DA8F8(point));
        fn_1_2BB1B4(fp, lbl_1_rodata_1CAA8);
    }
}

// qh_printmatrix
extern "C" void fn_1_2C10D4(void* fp, const char* string, realT** rows, int numrow, int numcol) {
    printmatrix(fp, string, rows, numrow, numcol);
}

// qh_pointdist
extern "C" coordT fn_1_2C118C(pointT* point1, pointT* point2, int dim) {
    coordT dist, diff;
    int k;

    dist = 0.0f;
    for (k = (dim > 0 ? dim : -dim); k--;) {
        diff = *point1++ - *point2++;
        dist += diff * diff;
    }
    if (dim > 0)
        return msl_sqrtf(dist);
    return dist;
}

// qh_outerinner
extern "C" void fn_1_2C1364(facetT* facet, realT* outerplane, realT* innerplane) {
    realT dist, mindist;
    vertexT *vertex, **vertexp;

    if (outerplane) {
        if (!facet || !qh maxoutdone) {
            dist = qh max_outside;
            if (dist < qh DISTround)
                dist = qh DISTround;
            *outerplane = dist + qh DISTround;
        } else {
            *outerplane = facet->maxoutside + qh DISTround;
        }
        if (qh JOGGLEmax < REALmax * 0.5f)
            *outerplane += qh JOGGLEmax * fn_80082268(qh hull_dim);
    }
    if (innerplane) {
        if (facet) {
            mindist = REALmax;
            FOREACHvertex_(facet->vertices) {
                zinc_(Zdistio);
                fn_1_2BE5E0(vertex->point, facet, &dist);
                if (mindist > dist)
                    mindist = dist;
            }
            *innerplane = mindist - qh DISTround;
        } else
            *innerplane = qh min_vertex - qh DISTround;
        if (qh JOGGLEmax < REALmax * 0.5f)
            *innerplane -= qh JOGGLEmax * fn_80082268(qh hull_dim);
    }
}

// qh_orientoutside
extern "C" boolT fn_1_2C157C(facetT* facet) {
    int k;
    realT dist;

    fn_1_2BE5E0(qh interior_point, facet, &dist);
    if (dist > 0.0f) {
        for (k = qh hull_dim; k--;)
            facet->normal[k] = -facet->normal[k];
        facet->offset = -facet->offset;
        return True;
    }
    return False;
}

// qh_maxsimplex
extern "C" void fn_1_2C1620(int dim, setT* maxpoints, pointT* points, int numpoints,
                            setT** simplex) {
    pointT *point, **pointp, *pointtemp, *maxpoint, *minx = NULL, *maxx = NULL;
    boolT nearzero, maxnearzero = False;
    int k, sizinit;
    realT maxdet = -REALmax, det, mincoord = REALmax, maxcoord = -REALmax;

    sizinit = fn_1_2E7D68(*simplex);
    if (sizinit < 2) {
        if (fn_1_2E7D68(maxpoints) >= 2) {
            FOREACHsetelement_(pointT, maxpoints, point) {
                if (maxcoord < point[0]) {
                    maxcoord = point[0];
                    maxx = point;
                }
                if (mincoord > point[0]) {
                    mincoord = point[0];
                    minx = point;
                }
            }
        } else {
            for (point = points, pointtemp = points + qh hull_dim * numpoints; point < pointtemp;
                 point += qh hull_dim) {
                if (point == qh GOODpointp)
                    continue;
                if (maxcoord < point[0]) {
                    maxcoord = point[0];
                    maxx = point;
                }
                if (mincoord > point[0]) {
                    mincoord = point[0];
                    minx = point;
                }
            }
        }
        fn_1_2E6CD8(simplex, minx);
        if (fn_1_2E7D68(*simplex) < 2)
            fn_1_2E6CD8(simplex, maxx);
        sizinit = fn_1_2E7D68(*simplex);
        if (sizinit < 2) {
            fn_1_2E4294(lbl_1_rodata_1CFB0);
            if (zzval_(Zsetplane) > qh hull_dim + 1) {
                fn_1_2BB1B4(qh ferr, lbl_1_rodata_1CFCC, fn_1_2E7D68(maxpoints) + numpoints);
                fn_1_2ED2D0(3, NULL, NULL);
            } else {
                fn_1_2BB1B4(qh ferr, lbl_1_rodata_1D030, qh hull_dim);
                fn_1_2ED2D0(1, NULL, NULL);
            }
        }
    }
    for (k = sizinit; k < dim + 1; k++) {
        maxpoint = NULL;
        maxdet = -REALmax;
        FOREACHsetelement_(pointT, maxpoints, point) {
            if (!fn_1_2E894C(*simplex, point)) {
                det = detsimplex(point, *simplex, k, &nearzero);
                if (det < 0.0f)
                    det = -det;
                if (det > maxdet) {
                    maxdet = det;
                    maxpoint = point;
                    maxnearzero = nearzero;
                }
            }
        }
        if (!maxpoint || maxnearzero) {
            zinc_(Zsearchpoints);
            for (point = points, pointtemp = points + qh hull_dim * numpoints; point < pointtemp;
                 point += qh hull_dim) {
                if (point == qh GOODpointp)
                    continue;
                if (!fn_1_2E894C(*simplex, point)) {
                    det = detsimplex(point, *simplex, k, &nearzero);
                    if (det < 0.0f)
                        det = -det;
                    if (det > maxdet) {
                        maxdet = det;
                        maxpoint = point;
                        maxnearzero = nearzero;
                    }
                }
            }
        }
        if (!maxpoint) {
            fn_1_2BB1B4(qh ferr, lbl_1_rodata_1D0D0);
            fn_1_2ED2D0(qh_ERRqhull, NULL, NULL);
        }
        fn_1_2E99B4(simplex, maxpoint);
    }
}
