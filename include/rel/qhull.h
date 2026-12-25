#ifndef REL_QHULL_H
#define REL_QHULL_H

// qhull (public source, qhull.org): the types and macros of qhull.h, qset.h,
// mem.h, stat.h, poly.h and merge.h that the transferred units use. Built with
// REALfloat 1 and qh_NOtrace. Retail is close to 2003.1, but its qhT sits at
// slightly different offsets, so only the fields read by our units are named.

typedef float realT;
typedef float coordT;
typedef coordT pointT;
typedef unsigned int boolT;
typedef unsigned int flagT;
typedef unsigned int ptr_intT;  // retail pointers are 32 bits

#ifndef NULL
#define NULL 0
#endif
#define True 1
#define False 0

struct setT {
    int maxsize;
    void* e[1];  // NULL-terminated; the last slot of a non-full set holds size + 1
};

struct facetT;
struct vertexT;

struct facetT {
    coordT furthestdist;
    coordT maxoutside;
    coordT offset;
    coordT* normal;
    union {
        realT area;
        facetT* replace;
        facetT* samecycle;
        facetT* newcycle;
    } f;
    coordT* center;
    facetT* previous;
    facetT* next;
    setT* vertices;
    setT* ridges;
    setT* neighbors;
    setT* outsideset;
    setT* coplanarset;
    unsigned visitid;
    unsigned id;
    unsigned nummerge : 9;
    flagT tricoplanar : 1;
    flagT newfacet : 1;
    flagT visible : 1;
    flagT toporient : 1;
    flagT simplicial : 1;
    flagT seen : 1;
    flagT seen2 : 1;
    flagT flipped : 1;
    flagT upperdelaunay : 1;
    flagT notfurthest : 1;
    flagT good : 1;
    flagT isarea : 1;
    flagT dupridge : 1;
    flagT mergeridge : 1;
    flagT mergeridge2 : 1;
    flagT coplanar : 1;
    flagT mergehorizon : 1;
    flagT cycledone : 1;
    flagT tested : 1;
    flagT keepcentrum : 1;
    flagT newmerge : 1;
    flagT degenerate : 1;
    flagT redundant : 1;
};

struct ridgeT {
    setT* vertices;
    facetT* top;
    facetT* bottom;
    unsigned id : 24;
    flagT seen : 1;
    flagT tested : 1;
    flagT nonconvex : 1;
};

struct vertexT {
    vertexT* next;
    vertexT* previous;
    pointT* point;
    setT* neighbors;
    unsigned visitid;
    unsigned id : 24;
    flagT seen : 1;
    flagT seen2 : 1;
    flagT delridge : 1;
    flagT deleted : 1;
    flagT newlist : 1;
};

enum mergeType {
    MRGnone = 0,
    MRGcoplanar,
    MRGanglecoplanar,
    MRGconcave,
    MRGflip,
    MRGridge,
    MRGdegen,
    MRGredundant,
    MRGmirror
};

struct mergeT {
    realT angle;
    facetT* facet1;
    facetT* facet2;
    mergeType type;
};

#define qh_ASvoronoi 1
#define qh_ALL True
#define qh_ALGORITHMfault 0
#define qh_ERRqhull 5
#define qh_DIMreduceBuild 5
#define qh_MAXnewmerges 2

struct qhT {
    char pad000[0x4];
    boolT ANGLEmerge;              // 0x004
    boolT APPROXhull;              // 0x008
    realT MINoutside;              // 0x00C
    boolT ATinfinity;              // 0x010
    boolT AVOIDold;                // 0x014
    char pad018[0x8];
    boolT CDDoutput;               // 0x020
    boolT CHECKfrequently;         // 0x024
    realT premerge_cos;            // 0x028
    realT postmerge_cos;           // 0x02C
    boolT DELAUNAY;                // 0x030
    boolT DOintersections;         // 0x034
    int DROPdim;                   // 0x038
    boolT FORCEoutput;             // 0x03C
    int GOODpoint;                 // 0x040
    pointT* GOODpointp;            // 0x044
    int GOODthreshold;             // 0x048
    int GOODvertex;                // 0x04C
    char pad050[0x4];
    boolT HALFspace;               // 0x054
    int IStracing;                 // 0x058
    char pad05C[0x4];
    boolT KEEPcoplanar;            // 0x060
    boolT KEEPinside;              // 0x064
    char pad068[0x8];
    realT MAXcoplanar;             // 0x070
    boolT MERGEexact;              // 0x074
    boolT MERGEindependent;        // 0x078
    boolT MERGING;                 // 0x07C
    realT premerge_centrum;        // 0x080
    realT postmerge_centrum;       // 0x084
    char pad088[0x4];
    realT MINvisible;              // 0x08C
    char pad090[0x4];
    boolT NOnearinside;            // 0x094
    char pad098[0x4];
    boolT ONLYgood;                // 0x09C
    char pad0A0[0x8];
    boolT POSTmerge;               // 0x0A8
    boolT PREmerge;                // 0x0AC
    boolT PRINTcentrums;           // 0x0B0
    boolT PRINTcoplanar;           // 0x0B4
    int PRINTdim;                  // 0x0B8
    boolT PRINTdots;               // 0x0BC
    boolT PRINTgood;               // 0x0C0
    boolT PRINTinner;              // 0x0C4
    boolT PRINTneighbors;          // 0x0C8
    boolT PRINTnoplanes;           // 0x0CC
    char pad0D0[0x4];
    boolT PRINTouter;              // 0x0D4
    boolT PRINTprecision;          // 0x0D8
    int PRINTout0;                 // 0x0DC
    char pad0E0[0x6C];
    boolT PRINTridges;             // 0x14C
    boolT PRINTspheres;            // 0x150
    boolT PRINTstatistics;         // 0x154
    boolT PRINTsummary;            // 0x158
    char pad15C[0x4];
    boolT PROJECTdelaunay;         // 0x160
    int PROJECTinput;              // 0x164
    char pad168[0x4];
    boolT RANDOMdist;              // 0x16C
    realT RANDOMfactor;            // 0x170
    realT RANDOMa;                 // 0x174
    realT RANDOMb;                 // 0x178
    boolT RANDOMoutside;           // 0x17C
    int REPORTfreq;                // 0x180
    int REPORTfreq2;               // 0x184
    int RERUN;                     // 0x188
    int ROTATErandom;              // 0x18C
    boolT SCALEinput;              // 0x190
    boolT SCALElast;               // 0x194
    char pad198[0x4];
    boolT SKIPcheckmax;            // 0x19C
    char pad1A0[0x4];
    boolT SPLITthresholds;         // 0x1A4
    int STOPcone;                  // 0x1A8
    int STOPpoint;                 // 0x1AC
    char pad1B0[0x4];
    int TRACElevel;                // 0x1B4
    char pad1B8[0x4];
    int TRACEpoint;                // 0x1BC
    realT TRACEdist;               // 0x1C0
    int TRACEmerge;                // 0x1C4
    char pad1C8[0x4];
    boolT TRInormals;              // 0x1CC
    boolT UPPERdelaunay;           // 0x1D0
    boolT VERIFYoutput;            // 0x1D4
    char pad1D8[0x4];
    boolT VORONOI;                 // 0x1DC
    realT AREAfactor;              // 0x1E0
    char pad1E4[0x4];
    char* feasible_string;         // 0x1E8
    coordT* feasible_point;        // 0x1EC
    char pad1F0[0x4];
    boolT KEEPnearinside;          // 0x1F4
    int hull_dim;                  // 0x1F8
    int input_dim;                 // 0x1FC
    int num_points;                // 0x200
    pointT* first_point;           // 0x204
    boolT POINTSmalloc;            // 0x208
    pointT* input_points;          // 0x20C
    boolT input_malloc;            // 0x210
    char qhull_command[256];        // 0x214
    char rbox_command[256];       // 0x314
    char qhull_options[0x208];     // 0x414
    boolT VERTEXneighbors;         // 0x61C
    boolT ZEROcentrum;             // 0x620
    realT* upper_threshold;        // 0x624
    realT* lower_threshold;        // 0x628
    realT* upper_bound;            // 0x62C
    realT* lower_bound;            // 0x630
    char pad634[0x4];
    realT centrum_radius;          // 0x638
    realT cos_max;                 // 0x63C
    realT DISTround;               // 0x640
    realT MAXabs_coord;            // 0x644
    realT MAXlastcoord;            // 0x648
    realT MAXsumcoord;             // 0x64C
    realT MAXwidth;                // 0x650
    realT MINdenom_1;              // 0x654
    realT MINdenom;                // 0x658
    char pad65C[0x8];
    realT MINlastcoord;            // 0x664
    char pad668[0x4];
    realT* NEARzero;               // 0x66C
    char pad670[0x4];
    realT ONEmerge;                // 0x674
    realT outside_err;             // 0x678
    realT WIDEfacet;               // 0x67C
    char pad680[0x380];
    void* fout;                    // 0xA00
    void* ferr;                    // 0xA04
    pointT* interior_point;        // 0xA08
    int normal_size;               // 0xA0C
    int center_size;               // 0xA10
    int TEMPsize;                  // 0xA14
    facetT* facet_list;            // 0xA18
    facetT* facet_tail;            // 0xA1C
    facetT* facet_next;            // 0xA20
    facetT* newfacet_list;         // 0xA24
    facetT* visible_list;          // 0xA28
    int num_visible;               // 0xA2C
    unsigned tracefacet_id;        // 0xA30
    facetT* tracefacet;            // 0xA34
    char padA38[0x4];
    vertexT* tracevertex;          // 0xA3C
    vertexT* vertex_list;          // 0xA40
    vertexT* vertex_tail;          // 0xA44
    vertexT* newvertex_list;       // 0xA48
    int num_facets;                // 0xA4C
    int num_vertices;              // 0xA50
    char padA54[0x4];
    int num_good;                  // 0xA58
    unsigned facet_id;             // 0xA5C
    unsigned ridge_id;             // 0xA60
    unsigned vertex_id;            // 0xA64
    unsigned hulltime;             // 0xA68
    char padA6C[0x4];
    int build_cnt;                 // 0xA70
    int CENTERtype;                // 0xA74
    int furthest_id;               // 0xA78
    facetT* GOODclosest;           // 0xA7C
    realT JOGGLEmax;               // 0xA80
    boolT maxoutdone;              // 0xA84
    realT max_outside;             // 0xA88
    char padA8C[0x4];
    realT min_vertex;              // 0xA90
    boolT NEWfacets;               // 0xA94
    boolT findbestnew;             // 0xA98
    boolT findbest_notsharp;       // 0xA9C
    boolT NOerrexit;               // 0xAA0
    realT PRINTcradius;            // 0xAA4
    realT PRINTradius;             // 0xAA8
    boolT POSTmerging;             // 0xAAC
    int printoutvar;               // 0xAB0
    int printoutnum;               // 0xAB4
    boolT QHULLfinished;           // 0xAB8
    realT totarea;                 // 0xABC
    realT totvol;                  // 0xAC0
    unsigned visit_id;             // 0xAC4
    unsigned vertex_visit;         // 0xAC8
    boolT ZEROall_ok;              // 0xACC
    boolT WAScoplanar;             // 0xAD0
    setT* facet_mergeset;          // 0xAD4
    setT* degen_mergeset;          // 0xAD8
    setT* hash_table;              // 0xADC
    setT* other_points;            // 0xAE0
    setT* del_vertices;            // 0xAE4
    coordT* gm_matrix;             // 0xAE8
    coordT** gm_row;               // 0xAEC
    char* line;                    // 0xAF0
    char padAF4[0x4];
    coordT* half_space;            // 0xAF8
    coordT* temp_malloc;           // 0xAFC
    char padB00[0x4];
    boolT firstcentrum;            // 0xB04
    realT last_low;                // 0xB08
    realT last_high;               // 0xB0C
    realT last_newhigh;            // 0xB10
    char padB14[0x4];
    int mergereport;               // 0xB18
    boolT old_randomdist;          // 0xB1C
    int ridgeoutnum;               // 0xB20
    char padB24[0x8];
    setT* coplanarset;             // 0xB2C
};

struct qhmemT {
    int BUFsize;
    int BUFinit;
    int TABLEsize;
    int NUMsizes;
    int LASTsize;
    int ALIGNmask;
    void** freelists;
    int* sizetable;
    int* indextable;
    void* curbuffer;
    void* freemem;
    int freesize;
    void* tempstack;
    void* ferr;
    int IStracing;
    int cntquick;
    int cntshort;
    int cntlong;
    int curlong;
    int freeshort;
    int freelong;
    int totshort;
    int totlong;
    int maxlong;
    int cntlarger;
    int totlarger;
};

// Statistic numbers read from the retail offsets (offset / 4).
enum {
    Zacoplanar = 0x0 / 4,
    Wacoplanarmax = 0x4 / 4,
    Wacoplanartot = 0x8 / 4,
    Zavoidold = 0x2C / 4,
    Wavoidoldmax = 0x30 / 4,
    Wavoidoldtot = 0x34 / 4,
    Zbestcentrum = 0x3C / 4,
    Zbestdist = 0x40 / 4,
    Zconcave = 0x50 / 4,
    Wconcavemax = 0x54 / 4,
    Wconcavetot = 0x58 / 4,
    Zcoplanar = 0x64 / 4,
    Wcoplanarmax = 0x68 / 4,
    Wcoplanartot = 0x6C / 4,
    Zcyclefacetmax = 0x8C / 4,
    Zcyclefacettot = 0x90 / 4,
    Zcyclehorizon = 0x94 / 4,
    Zcyclevertex = 0x98 / 4,
    Zdistzero = 0xDC / 4,
    Zcentrumtests = 0x44 / 4,
    Zdistplane = 0xD0 / 4,
    Zfindbest = 0x140 / 4,
    Zfindbestmax = 0x144 / 4,
    Zfindbesttot = 0x148 / 4,
    Zfindnewsharp = 0x174 / 4,
    Zdupridge = 0x128 / 4,
    Zflipped = 0x130 / 4,
    Wflippedmax = 0x134 / 4,
    Wflippedtot = 0x138 / 4,
    Zfindfail = 0x150 / 4,
    Zhashridge = 0x184 / 4,
    Zhashridgetest = 0x188 / 4,
    Zintersect = 0x194 / 4,
    Zintersectmax = 0x19C / 4,
    Zintersecttot = 0x1A4 / 4,
    Zonehorizon = 0x270 / 4,
    Zvertexridge = 0x344 / 4,
    Zvertexridgetot = 0x348 / 4,
    Zvertexridgemax = 0x34C / 4,
    Zdelvertextot = 0xB4 / 4,
    Zdelvertexmax = 0xB8 / 4,
    Zdistcheck = 0xC0 / 4,
    Zdetsimplex = 0xBC / 4,
    Zdistio = 0xCC / 4,
    Zsearchpoints = 0x2F8 / 4,
    Zsetplane = 0x2FC / 4,
    Zflippedfacets = 0x13C / 4,
    Zinsidevisible = 0x190 / 4,
    Zpostfacets = 0x2A0 / 4,
    Zpremergetot = 0x2A4 / 4,
    Ztotmerge = 0x30C / 4,
    Ztotridges = 0x318 / 4,
    Zvisfacettot = 0x354 / 4,
    Zvisfacetmax = 0x358 / 4
};

union intrealT {
    int i;
    realT r;
};

struct qhstatT {
    intrealT stats[0xB68 / 4];  // the tail holds the id/doc/count tables
};

extern "C" {
extern qhT lbl_1_bss_673E0;
extern qhmemT lbl_1_bss_67F10;
extern qhstatT lbl_1_bss_67F78;
}

#define qh lbl_1_bss_673E0.
#define qhmem lbl_1_bss_67F10
#define qhstat lbl_1_bss_67F78.

#define zinc_(id) { qhstat stats[id].i++; }
#define zadd_(id, val) { qhstat stats[id].i += (val); }
#define zmax_(id, val) { if (qhstat stats[id].i < (val)) qhstat stats[id].i = (val); }
#define zzval_(id) (qhstat stats[id].i)

#define qh_memalloc_(size, freelistp, object, type) { \
    freelistp = qhmem.freelists + qhmem.indextable[size]; \
    if ((object = (type*)*freelistp) != NULL) { \
        qhmem.cntquick++; \
        *freelistp = *((void**)*freelistp); \
    } else \
        object = (type*)fn_1_2D4B38(size); }

#define qh_memfree_(object, size, freelistp) { \
    if (object) { \
        qhmem.freeshort++; \
        freelistp = qhmem.freelists + qhmem.indextable[size]; \
        *((void**)object) = *freelistp; \
        *freelistp = object; } }

#define FOREACHsetelement_(type, set, variable) \
    if (((variable = NULL), set)) \
        for (variable##p = (type**)&((set)->e[0]); (variable = *variable##p++) != NULL;)
#define FOREACHneighbor_(facet) FOREACHsetelement_(facetT, facet->neighbors, neighbor)
#define FOREACHridge_(ridges) FOREACHsetelement_(ridgeT, ridges, ridge)
#define FOREACHvertex_(vertices) FOREACHsetelement_(vertexT, vertices, vertex)
#define FORALLvertex_(vertexlist) \
    for (vertex = (vertexlist); vertex && vertex->next; vertex = vertex->next)
#define FORALLvertices FORALLvertex_(qh vertex_list)
#define FORALLnew_facets \
    for (newfacet = qh newfacet_list; newfacet && newfacet->next; newfacet = newfacet->next)
#define FORALLvisible_facets \
    for (visible = qh visible_list; visible && visible->visible; visible = visible->next)

#define SETref_(variable) variable##p[-1]
#define SETelemaddr_(set, n, type) ((type**)(&((set)->e[n])))
#define SETfirst_(set) ((set)->e[0])
#define SETfirstt_(set, type) ((type*)((set)->e[0]))
#define SETaddr_(set, type) ((type**)(&((set)->e[0])))
#define SETindex_(set, elem) ((void**)elem##p - (void**)&(set)->e[1])
#define otherfacet_(ridge, facet) (((ridge)->top == (facet)) ? (ridge)->bottom : (ridge)->top)

#endif
