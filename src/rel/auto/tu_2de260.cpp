// main_rel unit .text 0x2DE260-0x2DE64C
//
// qhull (public source, qhull.org), poly2.c: qh_matchduplicates.

#include "rel/qhull.h"

// qhT field the header does not name
#define Q_hash_table (*(setT**)((char*)&lbl_1_bss_673E0 + 0xADC))

enum { Zhashlookup = 0x180 / 4, Zhashtests = 0x18C / 4, Zmultiridge = 0x210 / 4 };

#define REALmax (*(float*)__float_max)
#define qh_DUPLICATEridge ((facetT*)1)  // neighbor needs matching
#define qh_MERGEridge ((facetT*)2)      // neighbor needs merging

extern "C" {
extern int __float_max[];
extern const char lbl_1_rodata_219E8[];
extern const char lbl_1_rodata_21A50[];
extern const char lbl_1_rodata_21AB8[];
extern const char lbl_1_rodata_21B1C[];
extern const char lbl_1_rodata_21B3C[];

void fn_1_2BB1B4(void* fp, const char* fmt, ...);                               // fprintf
realT fn_1_2BCD1C(facetT* facet, facetT* neighbor, realT* low, realT* high);    // qh_getdistance
boolT fn_1_2DABC8(int firstindex, setT* verticesA, int skipA, setT* verticesB, int* skipB,
                  boolT* same);                                                 // qh_matchvertices
int fn_1_2DBB4C(int hashsize, setT* set, int size, int firstindex, void* skipelem);  // qh_gethash
void fn_1_2E4294(const char* reason);                                           // qh_precision
void fn_1_2E5868(int exitcode, facetT* facet, facetT* otherfacet);              // qh_errexit2
void fn_1_2ED2CC(const char* string, facetT* facet, facetT* otherfacet, ridgeT* ridge,
                 vertexT* vertex);                                              // qh_errprint
void fn_1_2ED2D0(int exitcode, facetT* facet, ridgeT* ridge);                   // qh_errexit
}

// qh_matchduplicates
extern "C" void fn_1_2DE260(facetT* atfacet, int atskip, int hashsize, int* hashcount) {
    boolT same, ismatch;
    int hash, scan;
    facetT *facet, *newfacet, *maxmatch = NULL, *maxmatch2 = NULL, *nextfacet;
    int skip, newskip, nextskip = 0, maxskip = 0, maxskip2 = 0, makematch;
    realT maxdist = -REALmax, mindist, dist2, low, high;

    hash = fn_1_2DBB4C(hashsize, atfacet->vertices, qh hull_dim, 1, atfacet->vertices->e[atskip]);
    for (makematch = 0; makematch < 2; makematch++) {
        qh visit_id++;
        for (newfacet = atfacet, newskip = atskip; newfacet;
             newfacet = nextfacet, newskip = nextskip) {
            zinc_(Zhashlookup);
            nextfacet = NULL;
            newfacet->visitid = qh visit_id;
            for (scan = hash; (facet = (facetT*)Q_hash_table->e[scan]) != NULL;
                 scan = (++scan >= hashsize ? 0 : scan)) {
                if (!facet->dupridge || facet->visitid == qh visit_id)
                    continue;
                zinc_(Zhashtests);
                if (fn_1_2DABC8(1, newfacet->vertices, newskip, facet->vertices, &skip, &same)) {
                    ismatch = (same == (newfacet->toporient ^ facet->toporient));
                    if ((facetT*)facet->neighbors->e[skip] != qh_DUPLICATEridge) {
                        if (!makematch) {
                            fn_1_2BB1B4(qh ferr, lbl_1_rodata_219E8, facet->id, skip, newfacet->id,
                                        newskip, hash);
                            fn_1_2E5868(qh_ERRqhull, facet, newfacet);
                        }
                    } else if (ismatch && makematch) {
                        if ((facetT*)newfacet->neighbors->e[newskip] == qh_DUPLICATEridge) {
                            facet->neighbors->e[skip] = newfacet;
                            if (newfacet->tricoplanar)
                                newfacet->neighbors->e[newskip] = facet;
                            else
                                newfacet->neighbors->e[newskip] = qh_MERGEridge;
                            *hashcount -= 2;  // removed two unmatched facets
                        }
                    } else if (ismatch) {
                        mindist = fn_1_2BCD1C(facet, newfacet, &low, &high);
                        dist2 = fn_1_2BCD1C(newfacet, facet, &low, &high);
                        if (mindist > dist2)
                            mindist = dist2;
                        if (mindist > maxdist) {
                            maxdist = mindist;
                            maxmatch = facet;
                            maxskip = skip;
                            maxmatch2 = newfacet;
                            maxskip2 = newskip;
                        }
                    } else {
                        nextfacet = facet;
                        nextskip = skip;
                    }
                }
                // Never true (the loop ends on a NULL facet); the public source has it too.
                if (makematch && !facet && (facetT*)facet->neighbors->e[skip] == qh_DUPLICATEridge) {
                    fn_1_2BB1B4(qh ferr, lbl_1_rodata_21A50, newfacet->id, newskip, hash);
                    fn_1_2ED2D0(qh_ERRqhull, newfacet, NULL);
                }
            }
        }
        if (!makematch) {
            if (!maxmatch) {
                fn_1_2BB1B4(qh ferr, lbl_1_rodata_21AB8, atfacet->id, atskip, hash);
                fn_1_2ED2D0(qh_ERRqhull, atfacet, NULL);
            }
            maxmatch->neighbors->e[maxskip] = maxmatch2;
            maxmatch2->neighbors->e[maxskip2] = maxmatch;
            *hashcount -= 2;  // removed two unmatched facets
            zinc_(Zmultiridge);
            fn_1_2E4294(lbl_1_rodata_21B1C);
            if (qh IStracing >= 4)
                fn_1_2ED2CC(lbl_1_rodata_21B3C, maxmatch, maxmatch2, NULL, NULL);
        }
    }
}
