// main_rel unit .text 0x2C1F68-0x2C3B08
// qhull geom.c / geom2.c / global.c (public source, qhull.org), read against
// the retail code: maxmin, maxabsval, joggleinput, inthresholds, gram_schmidt,
// getarea, findgooddist, facetcenter, facetarea_simplex.

#include "fake_tgmath.h"
#include "rel/qhull.h"

extern "C" {
extern float __float_max;
extern float __float_min;
extern float __float_epsilon;
extern int lbl_1_data_38C00;  // qh_rand_seed

void* fn_1_236CD0(unsigned int size, int align);
void fn_1_2BB1B4(void* fp, const char* fmt, ...);
pointT* fn_1_2BCE6C(facetT* facet);
void fn_1_2BD388(coordT** rows, int dim, int ncols, boolT* sign, boolT* nearzero);
void fn_1_2BE5E0(pointT* point, facetT* facet, realT* dist);
pointT* fn_1_2BEA64(int dim, setT* points);
realT fn_1_2C489C(pointT* points, int numpoints, int dimension);
void fn_1_2C4C48(const char* option, int* ip, realT* fp);
void fn_1_2D4A70(void* object, int size);
void fn_1_2DA868(facetT* facet);
int fn_1_2DA8F8(pointT* point);
void fn_1_2DC684(facetT* facet);
void fn_1_2E7638(setT** set);
setT* fn_1_2E7AEC(int setsize);
int fn_1_2E7D68(setT* set);
void fn_1_2E99B4(setT** setp, void* elem);
void fn_1_2ED2D0(int exitcode, facetT* facet, ridgeT* ridge);

realT fn_1_2C33C0(int dim, pointT* apex, setT* vertices, vertexT* notvertex, boolT toporient,
                  coordT* normal, realT* offset);
}

#define REALmax __float_max
#define REALmin __float_min
#define REALepsilon __float_epsilon

#define fabs_(a) (((a) < 0) ? -(a) : (a))
#define fmax_(a, b) (((a) < (b)) ? (b) : (a))
#define maximize_(maxval, val) { if ((maxval) < (val)) (maxval) = (val); }
#define minimize_(minval, val) { if ((minval) > (val)) (minval) = (val); }
#define det2_(a1, a2, b1, b2) ((a1) * (b2) - (a2) * (b1))
#define det3_(a1, a2, a3, b1, b2, b3, c1, c2, c3) \
    ((a1) * det2_(b2, b3, c2, c3) - (b1) * det2_(a2, a3, c2, c3) + (c1) * det2_(a2, a3, b2, b3))

static inline int qh_rand(void) {
    int seed = lbl_1_data_38C00;
    int hi = seed / 127773;
    int lo = seed % 127773;
    int test = 16807 * lo - 2836 * hi;
    seed = (test > 0) ? test : test + 2147483647;
    lbl_1_data_38C00 = seed;
    return seed;
}

extern "C" realT fn_1_2C1F68(void) {
    return fmax_(qh max_outside, qh DISTround) + qh DISTround;
}

// qh_maxmin
extern "C" setT* fn_1_2C1F8C(pointT* points, int numpoints, int dimension) {
    int k;
    realT maxcoord, temp;
    pointT *minimum, *maximum, *point, *pointtemp;
    setT* set;

    qh max_outside = 0.0f;
    qh MAXabs_coord = 0.0f;
    qh MAXwidth = -REALmax;
    qh MAXsumcoord = 0.0f;
    qh min_vertex = 0.0f;
    qh WAScoplanar = False;
    if (qh ZEROcentrum)
        qh ZEROall_ok = True;
    if (!(REALmin < REALepsilon && REALmin < REALmax && REALmin > -REALmax && REALmax > 0.0 &&
          -REALmax < 0.0)) {
        fn_1_2BB1B4(qh ferr,
                    "qhull error: floating point constants in user.h are wrong\n"
                    "REALepsilon %g REALmin %g REALmax %g -REALmax %g\n",
                    REALepsilon, REALmin, REALmax, -REALmax);
        fn_1_2ED2D0(1, NULL, NULL);
    }
    set = fn_1_2E7AEC(2 * dimension);
    for (k = 0; k < dimension; k++) {
        if (points == qh GOODpointp)
            maximum = minimum = points + dimension;
        else
            maximum = minimum = points;
        for (point = points, pointtemp = points + qh hull_dim * numpoints; point < pointtemp;
             point += qh hull_dim) {
            if (point == qh GOODpointp)
                continue;
            if (maximum[k] < point[k])
                maximum = point;
            else if (minimum[k] > point[k])
                minimum = point;
        }
        if (k == dimension - 1) {
            qh MINlastcoord = minimum[k];
            qh MAXlastcoord = maximum[k];
        }
        if (qh SCALElast && k == dimension - 1)
            maxcoord = qh MAXwidth;
        else {
            maxcoord = fmax_(maximum[k], -minimum[k]);
            if (qh GOODpointp) {
                temp = fmax_(qh GOODpointp[k], -qh GOODpointp[k]);
                maximize_(maxcoord, temp);
            }
            temp = maximum[k] - minimum[k];
            maximize_(qh MAXwidth, temp);
        }
        maximize_(qh MAXabs_coord, maxcoord);
        qh MAXsumcoord += maxcoord;
        fn_1_2E99B4(&set, maximum);
        fn_1_2E99B4(&set, minimum);
        qh NEARzero[k] = 80.0f * qh MAXsumcoord * REALepsilon;
    }
    if (qh IStracing >= 1) {
        // qh_printpoints
        void* fp = qh ferr;
        pointT **pp, *p;
        fn_1_2BB1B4(fp, "%s", "qh_maxmin: found the max and min points (by dim):");
        FOREACHsetelement_(pointT, set, p)
            fn_1_2BB1B4(fp, " p%d", fn_1_2DA8F8(p));
        fn_1_2BB1B4(fp, "\n");
    }
    return set;
}

// qh_maxabsval
extern "C" coordT* fn_1_2C22DC(coordT* normal, int dim) {
    realT maxval = -REALmax;
    coordT *maxp = NULL, *coord;
    realT temp;
    int k;

    for (k = dim, coord = normal; k--; coord++) {
        temp = fabs_(*coord);
        if (temp > maxval) {
            maxp = coord;
            maxval = temp;
        }
    }
    return maxp;
}

static inline realT qh_divzero(realT numer, realT denom, realT mindenom1, boolT* zerodiv) {
    realT temp, numerx, denomx;

    if (numer < mindenom1 && numer > -mindenom1) {
        numerx = fabs_(numer);
        denomx = fabs_(denom);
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

// qh_scalelast with newlow 0
static inline void qh_scalelast(coordT* points, int numpoints, int dim, coordT low, coordT high,
                                coordT newhigh) {
    realT scale, shift;
    coordT* coord;
    int i;
    boolT nearzero = False;

    scale = qh_divzero(newhigh, high - low, qh MINdenom_1, &nearzero);
    if (nearzero) {
        if (qh DELAUNAY)
            fn_1_2BB1B4(qh ferr,
                        "qhull input error: can not scale last coordinate. Input is cocircular\n"
                        " or cospherical. Use option 'Qz' to add a point at infinity.\n");
        else
            fn_1_2BB1B4(qh ferr,
                        "qhull input error: can not scale last coordinate. New bounds [0, %2.2g] "
                        "are too wide for\nexisting bounds [%2.2g, %2.2g] (width %2.2g)\n",
                        newhigh, low, high, high - low);
        fn_1_2ED2D0(1, NULL, NULL);
    }
    shift = -low * newhigh / (high - low);
    coord = points + dim - 1;
    for (i = numpoints; i--; coord += dim)
        *coord = *coord * scale + shift;
}

static inline void qh_setdelaunay(int dim, int count, pointT* points) {
    int i, k;
    coordT *coordp, coord;
    realT paraboloid;

    coordp = points;
    for (i = 0; i < count; i++) {
        coord = *coordp++;
        paraboloid = coord * coord;
        for (k = dim - 2; k--;) {
            coord = *coordp++;
            paraboloid += coord * coord;
        }
        *coordp++ = paraboloid;
    }
    if (qh last_low < REALmax * 0.5f)
        qh_scalelast(points, count, dim, qh last_low, qh last_high, qh last_newhigh);
}

// qh_joggleinput
extern "C" void fn_1_2C2334(void) {
    int size, i, seed;
    coordT *coordp, *inputp;
    realT randr, randa, randb;

    if (!qh input_points) {
        qh input_points = qh first_point;
        qh input_malloc = qh POINTSmalloc;
        size = qh num_points * qh hull_dim * sizeof(coordT);
        qh first_point = (coordT*)fn_1_236CD0(size, 0x12);
        if (!qh first_point) {
            fn_1_2BB1B4(qh ferr, "qhull error: insufficient memory to joggle %d points\n",
                        qh num_points);
            fn_1_2ED2D0(4, NULL, NULL);
        }
        qh POINTSmalloc = True;
        if (qh JOGGLEmax == 0.0) {
            qh JOGGLEmax = fn_1_2C489C(qh input_points, qh num_points, qh hull_dim);
            fn_1_2C4C48("QJoggle", NULL, &qh JOGGLEmax);
        }
    } else {
        if (!qh RERUN && qh build_cnt > 2) {
            realT maxjoggle = qh MAXwidth * 0.01;
            if (qh JOGGLEmax < maxjoggle) {
                qh JOGGLEmax *= 10.0;
                minimize_(qh JOGGLEmax, maxjoggle);
            }
        }
        fn_1_2C4C48("QJoggle", NULL, &qh JOGGLEmax);
    }
    if (qh build_cnt > 1 && qh JOGGLEmax > fmax_(qh MAXwidth * 0.25f, 0.1)) {
        fn_1_2BB1B4(qh ferr,
                    "qhull error: the current joggle for 'QJn', %.2g, is too large for the width\n"
                    "of the input. If possible, recompile Qhull with higher-precision reals.\n",
                    qh JOGGLEmax);
        fn_1_2ED2D0(5, NULL, NULL);
    }
    seed = qh_rand();
    fn_1_2C4C48("_joggle-seed", &seed, NULL);
    inputp = qh input_points;
    randa = 2.0 * qh JOGGLEmax / 2147483646.0;
    randb = -qh JOGGLEmax;
    size = qh num_points * qh hull_dim;
    for (i = size, coordp = qh first_point; i--;) {
        randr = qh_rand();
        *(coordp++) = *(inputp++) + (randr * randa + randb);
    }
    if (qh DELAUNAY) {
        qh last_low = qh last_high = qh last_newhigh = REALmax;
        qh_setdelaunay(qh hull_dim, qh num_points, qh first_point);
    }
}

// qh_inthresholds
extern "C" boolT fn_1_2C29D4(coordT* normal, realT* angle) {
    boolT within = True;
    int k;
    realT threshold;

    if (angle)
        *angle = 0.0f;
    for (k = 0; k < qh hull_dim; k++) {
        threshold = qh lower_threshold[k];
        if (threshold > -REALmax * 0.5f) {
            if (normal[k] < threshold)
                within = False;
            if (angle) {
                threshold -= normal[k];
                *angle += fabs_(threshold);
            }
        }
        if (qh upper_threshold[k] < REALmax * 0.5f) {
            threshold = qh upper_threshold[k];
            if (normal[k] > threshold)
                within = False;
            if (angle) {
                threshold -= normal[k];
                *angle += fabs_(threshold);
            }
        }
    }
    return within;
}

// qh_gram_schmidt
extern "C" boolT fn_1_2C2ADC(int dim, coordT** row) {
    coordT *rowi, *rowj;
    realT norm;
    int i, j, k;

    for (i = 0; i < dim; i++) {
        rowi = row[i];
        for (norm = 0.0f, k = dim; k--; rowi++)
            norm += *rowi * *rowi;
        norm = sqrtf(norm);
        minimize_(qhstat stats[0x204 / 4].r, norm);  // Wmindenom
        if (norm == 0.0)
            return False;
        for (k = dim; k--;)
            *(--rowi) /= norm;
        for (j = i + 1; j < dim; j++) {
            rowj = row[j];
            for (norm = 0.0f, k = dim; k--;)
                norm += *rowi++ * *rowj++;
            for (k = dim; k--;)
                *(--rowj) -= *(--rowi) * norm;
        }
    }
    return True;
}

// qh_getarea
extern "C" void fn_1_2C2F00(facetT* facetlist) {
    realT area, dist;
    facetT* facet;

    if (qh REPORTfreq)
        fn_1_2BB1B4(qh ferr, "computing area of each facet and volume of the convex hull\n");
    qh totarea = qh totvol = 0.0f;
    for (facet = facetlist; facet && facet->next; facet = facet->next) {
        if (!facet->normal)
            continue;
        if (facet->upperdelaunay && qh ATinfinity)
            continue;
        // qh_facetarea
        area = 0.0f;
        if (facet->simplicial) {
            vertexT* first = SETfirstt_(facet->vertices, vertexT);
            area = fn_1_2C33C0(qh hull_dim, first->point, facet->vertices, first, facet->toporient,
                               facet->normal, &facet->offset);
        } else {
            pointT* centrum;
            ridgeT *ridge, **ridgep;

            if (qh CENTERtype == 2)  // qh_AScentrum
                centrum = facet->center;
            else
                centrum = fn_1_2BCE6C(facet);
            FOREACHridge_(facet->ridges)
                area += fn_1_2C33C0(qh hull_dim, centrum, ridge->vertices, NULL,
                                    ridge->top == facet, facet->normal, &facet->offset);
            if (qh CENTERtype != 2)
                fn_1_2D4A70(centrum, qh normal_size);
        }
        if (facet->upperdelaunay && qh DELAUNAY)
            area = -area;
        facet->f.area = area;
        facet->isarea = True;
        if (qh DELAUNAY) {
            if (facet->upperdelaunay == qh UPPERdelaunay)
                qh totarea += area;
        } else {
            qh totarea += area;
            fn_1_2BE5E0(qh interior_point, facet, &dist);
            qh totvol += -dist * area / qh hull_dim;
        }
        if (qh PRINTstatistics) {
            qhstat stats[0x20 / 4].r += area;          // Wareatot
            maximize_(qhstat stats[0x24 / 4].r, area);  // Wareamax
            minimize_(qhstat stats[0x28 / 4].r, area);  // Wareamin
        }
    }
}

// qh_findgooddist
extern "C" facetT* fn_1_2C3184(pointT* point, facetT* facetA, realT* distp, facetT** facetlist) {
    realT bestdist = -REALmax, dist;
    facetT *neighbor, **neighborp, *bestfacet = NULL, *facet;
    boolT goodseen = False;

    if (facetA->good) {
        zinc_(0x48 / 4);  // Zcheckpart
        fn_1_2BE5E0(point, facetA, &bestdist);
        bestfacet = facetA;
        goodseen = True;
    }
    fn_1_2DA868(facetA);
    fn_1_2DC684(facetA);
    *facetlist = facetA;
    facetA->visitid = ++qh visit_id;
    for (facet = *facetlist; facet && facet->next; facet = facet->next) {
        FOREACHneighbor_(facet) {
            if (neighbor->visitid == qh visit_id)
                continue;
            neighbor->visitid = qh visit_id;
            if (goodseen && !neighbor->good)
                continue;
            zinc_(0x48 / 4);
            fn_1_2BE5E0(point, neighbor, &dist);
            if (dist > 0.0f) {
                fn_1_2DA868(neighbor);
                fn_1_2DC684(neighbor);
                if (neighbor->good) {
                    goodseen = True;
                    if (dist > bestdist) {
                        bestdist = dist;
                        bestfacet = neighbor;
                    }
                }
            }
        }
    }
    if (bestfacet) {
        *distp = bestdist;
        return bestfacet;
    }
    return NULL;
}

// qh_facetcenter
extern "C" coordT* fn_1_2C3334(setT* vertices) {
    setT* points = fn_1_2E7AEC(fn_1_2E7D68(vertices));
    vertexT *vertex, **vertexp;
    coordT* center;

    FOREACHvertex_(vertices)
        fn_1_2E99B4(&points, vertex->point);
    center = fn_1_2BEA64(qh hull_dim - 1, points);
    fn_1_2E7638(&points);
    return center;
}

// qh_determinant
static inline realT qh_determinant(coordT** rows, int dim, boolT* nearzero) {
    realT det = 0.0f;
    int i;
    boolT sign = False;

    *nearzero = False;
    if (dim < 2) {
        fn_1_2BB1B4(qh ferr,
                    "qhull internal error (qh_determinate): only implemented for dimension >= 2\n");
        fn_1_2ED2D0(5, NULL, NULL);
    } else if (dim == 2) {
        det = det2_(rows[0][0], rows[0][1], rows[1][0], rows[1][1]);
        if (fabs_(det) < qh NEARzero[1])
            *nearzero = True;
    } else if (dim == 3) {
        det = det3_(rows[0][0], rows[0][1], rows[0][2], rows[1][0], rows[1][1], rows[1][2],
                    rows[2][0], rows[2][1], rows[2][2]);
        if (fabs_(det) < qh NEARzero[2])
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

// qh_facetarea_simplex
extern "C" realT fn_1_2C33C0(int dim, pointT* apex, setT* vertices, vertexT* notvertex,
                             boolT toporient, coordT* normal, realT* offset) {
    pointT *coorda, *coordp, *gmcoord, **rows, *normalp;
    vertexT *vertex, **vertexp;
    realT area, dist;
    int i = 0, k;
    boolT nearzero;

    gmcoord = qh gm_matrix;
    rows = qh gm_row;
    FOREACHvertex_(vertices) {
        if (vertex == notvertex)
            continue;
        rows[i++] = gmcoord;
        coorda = vertex->point;
        coordp = apex;
        normalp = normal;
        if (notvertex) {
            for (k = dim; k--;)
                *(gmcoord++) = *coorda++ - *coordp++;
        } else {
            dist = *offset;
            for (k = dim; k--;)
                dist += *coorda++ * *normalp++;
            if (dist < -qh WIDEfacet) {
                zinc_(0x238 / 4);  // Znoarea
                return 0.0f;
            }
            coorda = vertex->point;
            normalp = normal;
            for (k = dim; k--;)
                *(gmcoord++) = (*coorda++ - dist * *normalp++) - *coordp++;
        }
    }
    if (i != dim - 1) {
        fn_1_2BB1B4(qh ferr,
                    "qhull internal error (qh_facetarea_simplex): #points %d != dim %d -1\n", i,
                    dim);
        fn_1_2ED2D0(5, NULL, NULL);
    }
    rows[i] = gmcoord;
    if (qh DELAUNAY) {
        for (i = 0; i < dim - 1; i++)
            rows[i][dim - 1] = 0.0f;
        for (k = dim; k--;)
            *(gmcoord++) = 0.0f;
        rows[dim - 1][dim - 1] = -1.0f;
    } else {
        normalp = normal;
        for (k = dim; k--;)
            *(gmcoord++) = *normalp++;
    }
    zinc_(0xBC / 4);  // Zdetsimplex
    area = qh_determinant(rows, dim, &nearzero);
    if (toporient)
        area = -area;
    area *= qh AREAfactor;
    return area;
}
