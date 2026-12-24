// main_rel unit .text 0x2BCE6C-0x2BD100: qhull qh_getcentrum, with
// qh_getcenter and qh_projectpoint inlined (transferred from public qhull).

#include "rel/qhull.h"

extern "C" {
extern char lbl_1_rodata_1C600[];

void fn_1_2BB1B4(void* ferr, const char* fmt, ...);         // fprintf
void fn_1_2ED2D0(int exitcode, facetT* facet, ridgeT* ridge); // qh_errexit
void* fn_1_2D4B38(int size);                                 // qh_memalloc
void fn_1_2D4A70(void* object, int size);                    // qh_memfree
int fn_1_2E7D68(setT* set);                                  // qh_setsize
void fn_1_2BE5E0(pointT* point, facetT* facet, realT* dist); // qh_distplane

pointT* fn_1_2BCE6C(facetT* facet);
}

// qh_getcentrum
pointT* fn_1_2BCE6C(facetT* facet) {
    setT* vertices = facet->vertices;
    int count = fn_1_2E7D68(vertices);
    int k;
    realT dist;
    realT* coord;
    coordT* normal;
    pointT* center;
    pointT* centrum;
    pointT* point;
    vertexT* vertex;
    vertexT** vertexp;
    void** freelistp;

    if (count < 2) {
        fn_1_2BB1B4(qh ferr, lbl_1_rodata_1C600, count);
        fn_1_2ED2D0(qh_ERRqhull, NULL, NULL);
    }
    center = (pointT*)fn_1_2D4B38(qh normal_size);
    for (k = 0; k < qh hull_dim; k++) {
        center[k] = 0.0f;
        FOREACHvertex_(vertices)
            center[k] += vertex->point[k];
        center[k] /= count;
    }
    zinc_(Zcentrumtests);
    fn_1_2BE5E0(center, facet, &dist);

    point = center;
    normal = facet->normal;
    qh_memalloc_(qh normal_size, freelistp, centrum, pointT);
    coord = centrum;
    for (k = qh hull_dim; k--;)
        *coord++ = *point++ - dist * *normal++;
    fn_1_2D4A70(center, qh normal_size);
    return centrum;
}
