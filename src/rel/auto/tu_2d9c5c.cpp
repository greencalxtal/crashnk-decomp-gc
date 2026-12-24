// main_rel unit .text 0x2D9C5C-0x2DAA98
//
// qhull (public source, qhull.org): the end of merge.c (qh_appendmergeset,
// qh_all_merges, qh_postmerge, qh_premerge) and the start of poly.c
// (qh_updatevertices, qh_removevertex, qh_removefacet, qh_pointid, qh_newridge).

#include "rel/qhull.h"

extern "C" {
extern const char lbl_1_rodata_21238[];
extern const char lbl_1_rodata_21288[];
extern const char lbl_1_rodata_212E4[];
extern const char lbl_1_rodata_212EC[];
extern const char lbl_1_rodata_21310[];

void* memset(void*, int, unsigned long);
int fn_1_2BB1B4(void* fp, const char* fmt, ...);                               // fprintf
void* fn_1_2D4B38(int insize);                                                 // qh_memalloc
boolT fn_1_2D4E08(void);                                                       // qh_test_vneighbors
boolT fn_1_2D5E3C(void);                                                       // qh_reducevertices
void fn_1_2D769C(facetT* facetlist, boolT* wasmerge);                          // qh_mergecycle_all
void fn_1_2D7E14(facetT* facet1, facetT* facet2, mergeType mergetype);         // qh_merge_nonconvex
int fn_1_2D809C(void);                                                         // qh_merge_degenredundant
void fn_1_2D83FC(facetT* facetlist);                                           // qh_mark_dupridges
void fn_1_2D8728(facetT* facetlist);                                           // qh_getmergeset_initial
void fn_1_2D893C(facetT* facetlist);                                           // qh_getmergeset
void fn_1_2D8B8C(boolT* wasmerge);                                             // qh_forcedmerges
void fn_1_2D8E58(facetT* facetlist, boolT* wasmerge);                          // qh_flippedmerges
void fn_1_2D9808(facetT* facet, facetT* delfacet);                             // qh_degen_redundant_neighbors
boolT fn_1_2D99D8(boolT testall);                                              // qh_checkzero
void fn_1_2DD56C(void);                                                        // qh_printlists
void fn_1_2E1B80(facetT* facetlist, int fault);                                // qh_checkconvex
void fn_1_2E35A0(void* fp);                                                    // qh_printsummary
void fn_1_2E5868(int exitcode, facetT* facet, facetT* otherfacet);             // qh_errexit2
void fn_1_2E58B4(pointT* furthest, facetT* facet);                             // qh_buildtracing
void fn_1_2E7638(setT** set);                                                  // qh_settempfree
setT* fn_1_2E7AEC(int setsize);                                                // qh_settemp
int fn_1_2E7D68(setT* set);                                                    // qh_setsize
void* fn_1_2E85C8(setT* set);                                                  // qh_setlast
int fn_1_2E88E4(setT* set, void* setelem);                                     // qh_setindex
int fn_1_2E8BA8(setT* setA, setT* setB);                                       // qh_setequal
void* fn_1_2E9004(setT* set);                                                  // qh_setdellast
void* fn_1_2E9074(setT* set, void* oldelem);                                   // qh_setdel
void fn_1_2E924C(setT* set);                                                   // qh_setcompact
void fn_1_2E99B4(setT** setp, void* elem);                                     // qh_setappend
void fn_1_2E9A5C(setT** setp, int nth, void* newelem);                         // qh_setaddnth
void fn_1_2EA6EC(void* fp, const char* string);                                // qh_printallstatistics
}

// qh_appendmergeset
extern "C" void fn_1_2D9C5C(facetT* facet, facetT* neighbor, mergeType mergetype, realT* angle) {
    mergeT* merge;
    mergeT* lastmerge;
    void** freelistp;

    if (facet->redundant)
        return;
    if (facet->degenerate && mergetype == MRGdegen)
        return;
    qh_memalloc_(sizeof(mergeT), freelistp, merge, mergeT);
    merge->facet1 = facet;
    merge->facet2 = neighbor;
    merge->type = mergetype;
    if (angle && qh ANGLEmerge)
        merge->angle = *angle;
    if (mergetype < MRGdegen)
        fn_1_2E99B4(&(qh facet_mergeset), merge);
    else if (mergetype == MRGdegen) {
        facet->degenerate = True;
        if (!(lastmerge = (mergeT*)fn_1_2E85C8(qh degen_mergeset)) || lastmerge->type == MRGdegen)
            fn_1_2E99B4(&(qh degen_mergeset), merge);
        else
            fn_1_2E9A5C(&(qh degen_mergeset), 0, merge);
    } else if (mergetype == MRGredundant) {
        facet->redundant = True;
        fn_1_2E99B4(&(qh degen_mergeset), merge);
    } else /* mergetype == MRGmirror */ {
        if (facet->redundant || neighbor->redundant) {
            fn_1_2BB1B4(qh ferr, lbl_1_rodata_21238, facet->id, neighbor->id);
            fn_1_2E5868(qh_ERRqhull, facet, neighbor);
        }
        if (!fn_1_2E8BA8(facet->vertices, neighbor->vertices)) {
            fn_1_2BB1B4(qh ferr, lbl_1_rodata_21288, facet->id, neighbor->id);
            fn_1_2E5868(qh_ERRqhull, facet, neighbor);
        }
        facet->redundant = True;
        neighbor->redundant = True;
        fn_1_2E99B4(&(qh degen_mergeset), merge);
    }
}

// qh_all_merges
extern "C" void fn_1_2D9E98(boolT othermerge, boolT vneighbors) {
    facetT* facet1;
    facetT* facet2;
    mergeT* merge;
    boolT wasmerge = True, isreduce;
    void** freelistp;
    vertexT* vertex;
    mergeType mergetype;
    int numdegenredun = 0, numnewmerges = 0;

    while (True) {
        wasmerge = False;
        while (fn_1_2E7D68(qh facet_mergeset)) {
            while ((merge = (mergeT*)fn_1_2E9004(qh facet_mergeset)) != NULL) {
                facet1 = merge->facet1;
                facet2 = merge->facet2;
                mergetype = merge->type;
                qh_memfree_(merge, sizeof(mergeT), freelistp);
                if (facet1->visible || facet2->visible)  // deleted facet
                    continue;
                if ((facet1->newfacet && !facet1->tested) || (facet2->newfacet && !facet2->tested)) {
                    if (qh MERGEindependent && mergetype <= MRGanglecoplanar)
                        continue;  // perform independent sets of merges
                }
                fn_1_2D7E14(facet1, facet2, mergetype);
                numdegenredun += fn_1_2D809C();
                numnewmerges++;
                wasmerge = True;
            }
            if (qh POSTmerging && qh hull_dim <= qh_DIMreduceBuild && numnewmerges > qh_MAXnewmerges) {
                numnewmerges = 0;
                fn_1_2D5E3C();  // otherwise large post merges too slow
            }
            fn_1_2D893C(qh newfacet_list);  // facet_mergeset
        }
        if (qh VERTEXneighbors) {
            isreduce = False;
            if (qh hull_dim >= 4 && qh POSTmerging) {
                FORALLvertices
                    vertex->delridge = True;
                isreduce = True;
            }
            if ((wasmerge || othermerge) && (!qh MERGEexact || qh POSTmerging)
                && qh hull_dim <= qh_DIMreduceBuild) {
                othermerge = False;
                isreduce = True;
            }
            if (isreduce) {
                if (fn_1_2D5E3C()) {
                    fn_1_2D893C(qh newfacet_list);  // facet_mergeset
                    continue;
                }
            }
        }
        if (vneighbors && fn_1_2D4E08())
            continue;
        break;
    }
    if (qh CHECKfrequently && !qh MERGEexact) {
        qh old_randomdist = qh RANDOMdist;
        qh RANDOMdist = False;
        fn_1_2E1B80(qh newfacet_list, qh_ALGORITHMfault);
        qh RANDOMdist = qh old_randomdist;
    }
    if (qh IStracing >= 4 && qh num_facets < 50)
        fn_1_2DD56C();
}

// qh_postmerge
extern "C" void fn_1_2DA130(char* reason, realT maxcentrum, realT maxangle, boolT vneighbors) {
    facetT* newfacet;
    boolT othermerges = False;
    vertexT* vertex;

    if (qh REPORTfreq || qh IStracing) {
        fn_1_2E58B4(NULL, NULL);
        fn_1_2E35A0(qh ferr);
        if (qh PRINTstatistics)
            fn_1_2EA6EC(qh ferr, lbl_1_rodata_212E4);
        fn_1_2BB1B4(qh ferr, lbl_1_rodata_212EC, reason, maxcentrum, maxangle);
    }
    qh centrum_radius = maxcentrum;
    qh cos_max = maxangle;
    qh POSTmerging = True;
    qh degen_mergeset = fn_1_2E7AEC(qh TEMPsize);
    qh facet_mergeset = fn_1_2E7AEC(qh TEMPsize);
    if (qh visible_list != qh facet_list) {  // first call
        qh NEWfacets = True;
        qh visible_list = qh newfacet_list = qh facet_list;
        FORALLnew_facets {
            newfacet->newfacet = True;
            if (!newfacet->simplicial)
                newfacet->newmerge = True;
            zinc_(Zpostfacets);
        }
        qh newvertex_list = qh vertex_list;
        FORALLvertices
            vertex->newlist = True;
        if (qh VERTEXneighbors) {  // a merge has occurred
            FORALLvertices
                vertex->delridge = True;  // test for redundant, needed?
            if (qh MERGEexact) {
                if (qh hull_dim <= qh_DIMreduceBuild)
                    fn_1_2D5E3C();  // was skipped during pre-merging
            }
        }
        if (!qh PREmerge && !qh MERGEexact)
            fn_1_2D8E58(qh newfacet_list, &othermerges);
    }
    fn_1_2D8728(qh newfacet_list);
    fn_1_2D9E98(False, vneighbors);
    fn_1_2E7638(&qh facet_mergeset);
    fn_1_2E7638(&qh degen_mergeset);
}

// qh_premerge (apex is only read by the trace calls, which retail lacks)
extern "C" void fn_1_2DA3D4(vertexT* apex, realT maxcentrum, realT maxangle) {
    boolT othermerge = False;
    facetT* newfacet;

    if (qh ZEROcentrum && fn_1_2D99D8(!qh_ALL))
        return;
    if (qh IStracing >= 4 && qh num_facets < 50)
        fn_1_2DD56C();
    qh centrum_radius = maxcentrum;
    qh cos_max = maxangle;
    qh degen_mergeset = fn_1_2E7AEC(qh TEMPsize);
    qh facet_mergeset = fn_1_2E7AEC(qh TEMPsize);
    if (qh hull_dim >= 3) {
        fn_1_2D83FC(qh newfacet_list);  // facet_mergeset
        fn_1_2D769C(qh newfacet_list, &othermerge);
        fn_1_2D8B8C(&othermerge);
        FORALLnew_facets {  // test samecycle merges
            if (!newfacet->simplicial && !newfacet->mergeridge)
                fn_1_2D9808(newfacet, NULL);
        }
        if (fn_1_2D809C())
            othermerge = True;
    } else  // qh hull_dim == 2
        fn_1_2D769C(qh newfacet_list, &othermerge);
    fn_1_2D8E58(qh newfacet_list, &othermerge);
    if (!qh MERGEexact || zzval_(Ztotmerge)) {
        zinc_(Zpremergetot);
        qh POSTmerging = False;
        fn_1_2D8728(qh newfacet_list);
        fn_1_2D9E98(othermerge, False);
    }
    fn_1_2E7638(&qh facet_mergeset);
    fn_1_2E7638(&qh degen_mergeset);
}

// qh_updatevertices
extern "C" void fn_1_2DA5C4(void) {
    facetT* newfacet = NULL;
    facetT* neighbor;
    facetT** neighborp;
    facetT* visible;
    vertexT* vertex;
    vertexT** vertexp;

    if (qh VERTEXneighbors) {
        FORALLvertex_(qh newvertex_list) {
            FOREACHneighbor_(vertex) {
                if (neighbor->visible)
                    SETref_(neighbor) = NULL;
            }
            fn_1_2E924C(vertex->neighbors);
        }
        FORALLnew_facets {
            FOREACHvertex_(newfacet->vertices)
                fn_1_2E99B4(&vertex->neighbors, newfacet);
        }
        FORALLvisible_facets {
            FOREACHvertex_(visible->vertices) {
                if (!vertex->newlist && !vertex->deleted) {
                    FOREACHneighbor_(vertex) {  // this can happen under merging
                        if (!neighbor->visible)
                            break;
                    }
                    if (neighbor)
                        fn_1_2E9074(vertex->neighbors, visible);
                    else {
                        vertex->deleted = True;
                        fn_1_2E99B4(&qh del_vertices, vertex);
                    }
                }
            }
        }
    } else {  // !VERTEXneighbors
        FORALLvisible_facets {
            FOREACHvertex_(visible->vertices) {
                if (!vertex->newlist && !vertex->deleted) {
                    vertex->deleted = True;
                    fn_1_2E99B4(&qh del_vertices, vertex);
                }
            }
        }
    }
}

// qh_removevertex
extern "C" void fn_1_2DA804(vertexT* vertex) {
    vertexT* next = vertex->next;
    vertexT* previous = vertex->previous;

    if (vertex == qh newvertex_list)
        qh newvertex_list = next;
    if (previous) {
        previous->next = next;
        next->previous = previous;
    } else {  // 1st vertex in qh vertex_list
        qh vertex_list = vertex->next;
        qh vertex_list->previous = NULL;
    }
    qh num_vertices--;
}

// qh_removefacet
extern "C" void fn_1_2DA868(facetT* facet) {
    facetT* next = facet->next;
    facetT* previous = facet->previous;

    if (facet == qh newfacet_list)
        qh newfacet_list = next;
    if (facet == qh facet_next)
        qh facet_next = next;
    if (facet == qh visible_list)
        qh visible_list = next;
    if (previous) {
        previous->next = next;
        next->previous = previous;
    } else {  // 1st facet in qh facet_list
        qh facet_list = next;
        qh facet_list->previous = NULL;
    }
    qh num_facets--;
}

// qh_pointid
extern "C" int fn_1_2DA8F8(pointT* point) {
    long offset, id;

    if (!point)
        id = -3;
    else if (point == qh interior_point)
        id = -2;
    else if (point >= qh first_point && point < qh first_point + qh num_points * qh hull_dim) {
        offset = point - qh first_point;
        id = offset / qh hull_dim;
    } else if ((id = fn_1_2E88E4(qh other_points, point)) != -1)
        id += qh num_points;
    else
        id = -1;
    return (int)id;
}

// qh_newridge
extern "C" ridgeT* fn_1_2DA9B0(void) {
    ridgeT* ridge;
    void** freelistp;

    qh_memalloc_(sizeof(ridgeT), freelistp, ridge, ridgeT);
    memset((char*)ridge, 0, sizeof(ridgeT));
    zinc_(Ztotridges);
    if (qh ridge_id == 0xFFFFFF) {
        fn_1_2BB1B4(qh ferr, lbl_1_rodata_21310, 0xFFFFFF);
    }
    ridge->id = qh ridge_id++;
    return ridge;
}
