// main_rel unit .text 0x2BE124-0x2BFD3C: qhull (transferred from public
// qhull, REALfloat 1): qh_findbest, qh_distplane, qh_voronoi_center,
// qh_sharpnewfacets, qh_sethalfspace_all, qh_sethalfspace, qh_scalepoints.

#include "rel/qhull.h"

extern "C" {
extern float __float_max[];

extern char lbl_1_rodata_1C828[];
extern char lbl_1_rodata_1C87C[];
extern char lbl_1_rodata_1C89C[];
extern char lbl_1_rodata_1C8B8[];
extern char lbl_1_rodata_1C8E4[];
extern char lbl_1_rodata_1C988[];
extern char lbl_1_rodata_1C998[];
extern char lbl_1_rodata_1C9A0[];
extern char lbl_1_rodata_1C9B8[];
extern char lbl_1_rodata_1CA20[];
extern char lbl_1_rodata_1CA78[];
extern char lbl_1_rodata_1CA9C[];
extern char lbl_1_rodata_1CAA0[];
extern char lbl_1_rodata_1CAA8[];
extern char lbl_1_rodata_1CAAC[];
extern char lbl_1_rodata_1CAF0[];
extern char lbl_1_rodata_1CB10[];
extern char lbl_1_rodata_1CB48[];
extern char lbl_1_rodata_1CB50[];
extern char lbl_1_rodata_1CBA4[];
extern char lbl_1_rodata_1CBAC[];
extern char lbl_1_rodata_1CBC0[];
extern char lbl_1_rodata_1CBD4[];
extern char lbl_1_rodata_1CCF8[];
extern char lbl_1_rodata_1CD58[];

void fn_1_2BB1B4(void* ferr, const char* fmt, ...); // fprintf
void fn_1_2ED2D0(int exitcode, facetT* facet, ridgeT* ridge); // qh_errexit
void* fn_1_2D4B38(int size);                        // qh_memalloc
void fn_1_2D4A70(void* object, int size);           // qh_memfree
void* fn_1_236CD0(unsigned size, int align);        // malloc
int fn_1_2C0550(void);                              // qh_rand
int fn_1_2DA8F8(pointT* point);                     // qh_pointid
int fn_1_2E7D68(setT* set);                         // qh_setsize
setT* fn_1_2E7AEC(int setsize);                     // qh_settemp
void fn_1_2E7638(setT** set);                       // qh_settempfree
void fn_1_2C1620(int dim, setT* points, pointT* first_point, int numpoints, setT** simplex);
void fn_1_2BD388(realT** rows, int dim, int ncols, boolT* sign, boolT* nearzero); // qh_gausselem
facetT* fn_1_2BD98C(pointT* point, facetT* startfacet, realT* dist, boolT bestoutside,
                    boolT* isoutside, int* numpart); // qh_findbestnew
facetT* fn_1_2BDD94(boolT findclosest, pointT* point, facetT* facet, boolT noupper,
                    realT* bestdist, int* numpart); // qh_findbesthorizon

facetT* fn_1_2BE124(pointT* point, facetT* startfacet, boolT bestoutside, boolT isnewfacets,
                    boolT noupper, realT* dist, boolT* isoutside, int* numpart);
void fn_1_2BE5E0(pointT* point, facetT* facet, realT* dist);
pointT* fn_1_2BEA64(int dim, setT* points);
int fn_1_2BF2EC(void);
coordT* fn_1_2BF428(int dim, int count, coordT* halfspaces, pointT* feasible);
boolT fn_1_2BF524(int dim, coordT* coords, coordT** nextp, coordT* normal, coordT* offset,
                  coordT* feasible);
void fn_1_2BF95C(pointT* points, int numpoints, int dim, realT* newlows, realT* newhighs);
}

#define REALmax (__float_max[0])
#define qh_INFINITE -10.101f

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

// qh_findbest
facetT* fn_1_2BE124(pointT* point, facetT* startfacet, boolT bestoutside, boolT isnewfacets,
                    boolT noupper, realT* dist, boolT* isoutside, int* numpart) {
    realT bestdist = -REALmax * 0.5f;
    facetT* facet;
    facetT* neighbor;
    facetT** neighborp;
    facetT* bestfacet = NULL;
    int oldtrace = qh IStracing;
    unsigned visitid = ++qh visit_id;
    int numpartnew = 0;
    boolT testhorizon = True;

    zinc_(Zfindbest);
    if (qh IStracing >= 3
        || (qh TRACElevel && qh TRACEpoint >= 0 && qh TRACEpoint == fn_1_2DA8F8(point))) {
        if (qh TRACElevel > qh IStracing)
            qh IStracing = qh TRACElevel;
        fn_1_2BB1B4(qh ferr, lbl_1_rodata_1C828, fn_1_2DA8F8(point), startfacet->id,
                    isnewfacets, bestoutside, qh MINoutside);
        fn_1_2BB1B4(qh ferr, lbl_1_rodata_1C87C, testhorizon, noupper);
        fn_1_2BB1B4(qh ferr, lbl_1_rodata_1C89C, qh furthest_id);
        fn_1_2BB1B4(qh ferr, lbl_1_rodata_1C8B8, zzval_(Ztotmerge), qh max_outside);
    }
    if (isoutside)
        *isoutside = True;
    if (!startfacet->flipped) {
        *numpart = 1;
        fn_1_2BE5E0(point, startfacet, dist);
        if (!bestoutside && *dist >= qh MINoutside
            && (!startfacet->upperdelaunay || !noupper)) {
            bestfacet = startfacet;
            goto LABELreturn_best;
        }
        bestdist = *dist;
        if (!startfacet->upperdelaunay)
            bestfacet = startfacet;
    } else
        *numpart = 0;
    startfacet->visitid = visitid;
    facet = startfacet;
    while (facet) {
        FOREACHneighbor_(facet) {
            if (!neighbor->newfacet && isnewfacets)
                continue;
            if (neighbor->visitid == visitid)
                continue;
            neighbor->visitid = visitid;
            if (!neighbor->flipped) {
                (*numpart)++;
                fn_1_2BE5E0(point, neighbor, dist);
                if (*dist > bestdist) {
                    if (!bestoutside && *dist >= qh MINoutside
                        && (!neighbor->upperdelaunay || !noupper)) {
                        bestfacet = neighbor;
                        goto LABELreturn_best;
                    }
                    // Retail moves to an upper Delaunay neighbour without taking its distance.
                    if (!neighbor->upperdelaunay) {
                        bestdist = *dist;
                        bestfacet = neighbor;
                    }
                    break;
                }
            }
        }
        facet = neighbor;
    }
    if (isnewfacets) {
        if (!bestfacet) {
            bestdist = -REALmax * 0.5f;
            bestfacet = fn_1_2BD98C(point, startfacet->next, &bestdist, bestoutside, isoutside,
                                    &numpartnew);
            testhorizon = False;
        } else if (!qh findbest_notsharp && bestdist < -qh DISTround) {
            if (fn_1_2BF2EC()) {
                zinc_(Zfindnewsharp);
                bestfacet = fn_1_2BD98C(point, bestfacet, &bestdist, bestoutside, isoutside,
                                        &numpartnew);
                testhorizon = False;
                qh findbestnew = True;
            } else
                qh findbest_notsharp = True;
        }
    }
    if (!bestfacet) {
        fn_1_2BB1B4(qh ferr, lbl_1_rodata_1C8E4, startfacet->id);
        fn_1_2ED2D0(qh_ERRqhull, startfacet, NULL);
    }
    if (testhorizon)
        bestfacet = fn_1_2BDD94(False, point, bestfacet, noupper, &bestdist, &numpartnew);
    *dist = bestdist;
    if (isoutside && bestdist < qh MINoutside)
        *isoutside = False;
LABELreturn_best:
    zadd_(Zfindbesttot, *numpart);
    zmax_(Zfindbestmax, *numpart);
    *numpart += numpartnew;
    qh IStracing = oldtrace;
    return bestfacet;
}

// qh_distplane
void fn_1_2BE5E0(pointT* point, facetT* facet, realT* dist) {
    coordT* normal = facet->normal;
    coordT* coordp;
    realT randr;
    int k;

    switch (qh hull_dim) {
    case 2:
        *dist = facet->offset + point[0] * normal[0] + point[1] * normal[1];
        break;
    case 3:
        *dist = facet->offset + point[0] * normal[0] + point[1] * normal[1]
                + point[2] * normal[2];
        break;
    case 4:
        *dist = facet->offset + point[0] * normal[0] + point[1] * normal[1]
                + point[2] * normal[2] + point[3] * normal[3];
        break;
    case 5:
        *dist = facet->offset + point[0] * normal[0] + point[1] * normal[1]
                + point[2] * normal[2] + point[3] * normal[3] + point[4] * normal[4];
        break;
    case 6:
        *dist = facet->offset + point[0] * normal[0] + point[1] * normal[1]
                + point[2] * normal[2] + point[3] * normal[3] + point[4] * normal[4]
                + point[5] * normal[5];
        break;
    case 7:
        *dist = facet->offset + point[0] * normal[0] + point[1] * normal[1]
                + point[2] * normal[2] + point[3] * normal[3] + point[4] * normal[4]
                + point[5] * normal[5] + point[6] * normal[6];
        break;
    case 8:
        *dist = facet->offset + point[0] * normal[0] + point[1] * normal[1]
                + point[2] * normal[2] + point[3] * normal[3] + point[4] * normal[4]
                + point[5] * normal[5] + point[6] * normal[6] + point[7] * normal[7];
        break;
    default:
        *dist = facet->offset;
        coordp = point;
        for (k = qh hull_dim; k--;)
            *dist += *coordp++ * *normal++;
        break;
    }
    zinc_(Zdistplane);
    if (!qh RANDOMdist && qh IStracing < 4)
        return;
    if (qh RANDOMdist) {
        randr = fn_1_2C0550();
        *dist += (2.0 * randr / 2147483646.0 - 1.0) * qh RANDOMfactor * qh MAXabs_coord;
    }
    if (qh IStracing >= 4) {
        fn_1_2BB1B4(qh ferr, lbl_1_rodata_1C988);
        fn_1_2BB1B4(qh ferr, lbl_1_rodata_1C998, *dist);
        fn_1_2BB1B4(qh ferr, lbl_1_rodata_1C9A0, fn_1_2DA8F8(point), facet->id);
    }
}

// qh_voronoi_center
pointT* fn_1_2BEA64(int dim, setT* points) {
    pointT* point;
    pointT** pointp;
    pointT* point0;
    pointT* center = (pointT*)fn_1_2D4B38(qh center_size);
    setT* simplex;
    int i, j, k, size = fn_1_2E7D68(points);
    coordT* gmcoord;
    realT* diffp;
    realT sum2;
    realT* sum2row;
    realT* sum2p;
    realT det, factor;
    boolT nearzero, infinite;

    if (size == dim + 1)
        simplex = points;
    else if (size < dim + 1) {
        fn_1_2BB1B4(qh ferr, lbl_1_rodata_1C9B8, dim + 1);
        fn_1_2ED2D0(qh_ERRqhull, NULL, NULL);
    } else {
        simplex = fn_1_2E7AEC(dim + 1);
        fn_1_2C1620(dim, points, NULL, 0, &simplex);
    }
    point0 = SETfirstt_(simplex, pointT);
    gmcoord = qh gm_matrix;
    for (k = 0; k < dim; k++) {
        qh gm_row[k] = gmcoord;
        FOREACHsetelement_(pointT, simplex, point) {
            if (point != point0)
                *gmcoord++ = point[k] - point0[k];
        }
    }
    sum2row = gmcoord;
    for (i = 0; i < dim; i++) {
        sum2 = 0.0f;
        for (k = 0; k < dim; k++) {
            diffp = qh gm_row[k] + i;
            sum2 += *diffp * *diffp;
        }
        *gmcoord++ = sum2;
    }
    det = determinant(qh gm_row, dim, &nearzero);
    factor = divzero(0.5f, det, qh MINdenom, &infinite);
    if (infinite) {
        for (k = dim; k--;)
            center[k] = qh_INFINITE;
        if (qh IStracing) {
            // qh_printpoints
            void* fp = qh ferr;
            setT* set = simplex;
            fn_1_2BB1B4(fp, lbl_1_rodata_1CA9C, lbl_1_rodata_1CA78);
            FOREACHsetelement_(pointT, set, point)
                fn_1_2BB1B4(fp, lbl_1_rodata_1CAA0, fn_1_2DA8F8(point));
            fn_1_2BB1B4(fp, lbl_1_rodata_1CAA8);
        }
    } else {
        for (i = 0; i < dim; i++) {
            gmcoord = qh gm_matrix;
            sum2p = sum2row;
            for (k = 0; k < dim; k++) {
                qh gm_row[k] = gmcoord;
                if (k == i) {
                    for (j = dim; j--;)
                        *gmcoord++ = *sum2p++;
                } else {
                    FOREACHsetelement_(pointT, simplex, point) {
                        if (point != point0)
                            *gmcoord++ = point[k] - point0[k];
                    }
                }
            }
            center[i] = determinant(qh gm_row, dim, &nearzero) * factor + point0[i];
        }
    }
    if (simplex != points)
        fn_1_2E7638(&simplex);
    return center;
}

// qh_sharpnewfacets
int fn_1_2BF2EC(void) {
    facetT* facet;
    boolT issharp = False;
    int* quadrant;
    int k;

    quadrant = (int*)fn_1_2D4B38(qh hull_dim * sizeof(int));
    for (facet = qh newfacet_list; facet && facet->next; facet = facet->next) {
        if (facet == qh newfacet_list) {
            for (k = qh hull_dim; k--;)
                quadrant[k] = (facet->normal[k] > 0.0f);
        } else {
            for (k = qh hull_dim; k--;) {
                if (quadrant[k] != (facet->normal[k] > 0.0f)) {
                    issharp = True;
                    break;
                }
            }
        }
        if (issharp)
            break;
    }
    fn_1_2D4A70(quadrant, qh hull_dim * sizeof(int));
    return issharp;
}

// qh_sethalfspace_all
coordT* fn_1_2BF428(int dim, int count, coordT* halfspaces, pointT* feasible) {
    int i, newdim;
    pointT* newpoints;
    coordT* coordp;
    coordT* normalp;
    coordT* offsetp;

    newdim = dim - 1;
    newpoints = (coordT*)fn_1_236CD0(count * newdim * sizeof(coordT), 0x12);
    if (!newpoints) {
        fn_1_2BB1B4(qh ferr, lbl_1_rodata_1CAAC, count);
        fn_1_2ED2D0(4, NULL, NULL);
    }
    coordp = newpoints;
    normalp = halfspaces;
    for (i = 0; i < count; i++) {
        offsetp = normalp + newdim;
        if (!fn_1_2BF524(newdim, coordp, &coordp, normalp, offsetp, feasible)) {
            fn_1_2BB1B4(qh ferr, lbl_1_rodata_1CAF0, i);
            fn_1_2ED2D0(1, NULL, NULL);
        }
        normalp = offsetp + 1;
    }
    return newpoints;
}

// qh_sethalfspace
boolT fn_1_2BF524(int dim, coordT* coords, coordT** nextp, coordT* normal, coordT* offset,
                  coordT* feasible) {
    coordT* normp = normal;
    coordT* feasiblep = feasible;
    coordT* coordp = coords;
    realT dist;
    int k;
    boolT zerodiv;

    dist = *offset;
    for (k = dim; k--;)
        dist += *normp++ * *feasiblep++;
    if (dist > 0.0f)
        goto LABELerroroutside;
    normp = normal;
    if (dist < -qh MINdenom) {
        for (k = dim; k--;)
            *coordp++ = *normp++ / -dist;
    } else {
        for (k = dim; k--;) {
            *coordp++ = divzero(*normp++, -dist, qh MINdenom_1, &zerodiv);
            if (zerodiv)
                goto LABELerroroutside;
        }
    }
    *nextp = coordp;
    if (qh IStracing >= 4) {
        fn_1_2BB1B4(qh ferr, lbl_1_rodata_1CB10, *offset);
        for (k = dim, coordp = coords; k--;)
            fn_1_2BB1B4(qh ferr, lbl_1_rodata_1CB48, *coordp++);
        fn_1_2BB1B4(qh ferr, lbl_1_rodata_1CAA8);
    }
    return True;
LABELerroroutside:
    feasiblep = feasible;
    normp = normal;
    fn_1_2BB1B4(qh ferr, lbl_1_rodata_1CB50);
    for (k = dim; k--;)
        fn_1_2BB1B4(qh ferr, lbl_1_rodata_1CBA4, *feasiblep++);
    fn_1_2BB1B4(qh ferr, lbl_1_rodata_1CBAC);
    for (k = dim; k--;)
        fn_1_2BB1B4(qh ferr, lbl_1_rodata_1CBA4, *normp++);
    fn_1_2BB1B4(qh ferr, lbl_1_rodata_1CBC0);
    fn_1_2BB1B4(qh ferr, lbl_1_rodata_1CBA4, *offset);
    fn_1_2BB1B4(qh ferr, lbl_1_rodata_1CBD4);
    fn_1_2BB1B4(qh ferr, lbl_1_rodata_1CBA4, dist);
    fn_1_2BB1B4(qh ferr, lbl_1_rodata_1CAA8);
    return False;
}

// qh_scalepoints
void fn_1_2BF95C(pointT* points, int numpoints, int dim, realT* newlows, realT* newhighs) {
    int i, k;
    realT shift, scale, low, high, newlow, newhigh, mincoord, maxcoord;
    coordT* coord;
    boolT nearzero = False;

    for (k = 0; k < dim; k++) {
        newhigh = newhighs[k];
        newlow = newlows[k];
        if (newhigh > REALmax * 0.5f && newlow < -REALmax * 0.5f)
            continue;
        low = REALmax;
        high = -REALmax;
        for (i = numpoints, coord = points + k; i--; coord += dim) {
            if (low > *coord)
                low = *coord;
            if (high < *coord)
                high = *coord;
        }
        if (newhigh > REALmax * 0.5f)
            newhigh = high;
        if (newlow < -REALmax * 0.5f)
            newlow = low;
        if (qh DELAUNAY && k == dim - 1 && newhigh < newlow) {
            fn_1_2BB1B4(qh ferr, lbl_1_rodata_1CCF8, k, k, newhigh, newlow);
            fn_1_2ED2D0(1, NULL, NULL);
        }
        scale = divzero(newhigh - newlow, high - low, qh MINdenom_1, &nearzero);
        if (nearzero) {
            fn_1_2BB1B4(qh ferr, lbl_1_rodata_1CD58, k, newlow, newhigh, low, high);
            fn_1_2ED2D0(1, NULL, NULL);
        }
        shift = (newlow * high - low * newhigh) / (high - low);
        coord = points + k;
        for (i = numpoints; i--; coord += dim)
            *coord = *coord * scale + shift;
        coord = points + k;
        if (newlow < newhigh) {
            mincoord = newlow;
            maxcoord = newhigh;
        } else {
            mincoord = newhigh;
            maxcoord = newlow;
        }
        for (i = numpoints; i--; coord += dim) {
            if (*coord > maxcoord)
                *coord = maxcoord;
            if (*coord < mincoord)
                *coord = mincoord;
        }
    }
}
