// REL unit .text 0x2C6A80..0x2C8D4C (tu_2c6a80), qhull qh_initflags (global.c, 2003.1).
//
// Parses the Qhull option string into the global qhT at lbl_1_bss_673E0 and
// reports through fn_1_2BB1B4 (fprintf) and fn_1_2C4C48 (qh_option). Names are
// the qhull names; offsets are the 2003.1 layout (see body comment).

typedef signed int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

#define NULL 0
extern char lbl_1_bss_673E0[];

#define O_ALLpoints 0x0
#define O_ANGLEmerge 0x4
#define O_APPROXhull 0x8
#define O_ATinfinity 0x10
#define O_AVOIDold 0x14
#define O_BESToutside 0x18
#define O_CDDinput 0x1c
#define O_CDDoutput 0x20
#define O_CHECKfrequently 0x24
#define O_DELAUNAY 0x30
#define O_DISTround 0x640
#define O_DOintersections 0x34
#define O_DROPdim 0x38
#define O_FORCEoutput 0x3c
#define O_GETarea 0x1f8
#define O_GOODpoint 0x40
#define O_GOODvertex 0x4c
#define O_HALFspace 0x54
#define O_IStracing 0x58
#define O_JOGGLEmax 0xa80
#define O_KEEParea 0x5c
#define O_KEEPcoplanar 0x60
#define O_KEEPinside 0x64
#define O_KEEPmerge 0x68
#define O_KEEPminArea 0x6c
#define O_MAXcoplanar 0x70
#define O_MERGEexact 0x74
#define O_MERGEindependent 0x78
#define O_MERGEvertices 0x88
#define O_MERGING 0x7c
#define O_MINoutside 0xc
#define O_MINvisible 0x8c
#define O_NOnarrow 0x90
#define O_NOnearinside 0x94
#define O_NOpremerge 0x98
#define O_ONLYgood 0x9c
#define O_ONLYmax 0xa0
#define O_PICKfurthest 0xa4
#define O_POSTmerge 0xa8
#define O_PREmerge 0xac
#define O_PRINTcentrums 0xb0
#define O_PRINTcoplanar 0xb4
#define O_PRINTdots 0xbc
#define O_PRINTgood 0xc0
#define O_PRINTinner 0xc4
#define O_PRINTneighbors 0xc8
#define O_PRINTnoplanes 0xcc
#define O_PRINToptions1st 0xd0
#define O_PRINTouter 0xd4
#define O_PRINTprecision 0xd8
#define O_PRINTridges 0x150
#define O_PRINTspheres 0x154
#define O_PRINTstatistics 0x158
#define O_PRINTsummary 0x15c
#define O_PRINTtransparent 0x160
#define O_PROJECTinput 0x168
#define O_RANDOMdist 0x170
#define O_RANDOMfactor 0x174
#define O_RANDOMoutside 0x180
#define O_REPORTfreq 0x184
#define O_REPORTfreq2 0x188
#define O_ROTATErandom 0x190
#define O_SCALEinput 0x194
#define O_SCALElast 0x198
#define O_SETroundoff 0x19c
#define O_SKIPcheckmax 0x1a0
#define O_SKIPconvex 0x1a4
#define O_STOPcone 0x1ac
#define O_TESTpoints 0x1b4
#define O_TESTvneighbors 0x1b8
#define O_TRACEpoint 0x1c4
#define O_TRIangulate 0x1d0
#define O_TRInormals 0x1d4
#define O_UPPERdelaunay 0x1d8
#define O_VERIFYoutput 0x1dc
#define O_VIRTUALmemory 0x1e0
#define O_VORONOI 0x1e4
#define O_feasible_string 0x1e8
#define O_ferr 0xa04
#define O_fout 0xa00
#define O_postmerge_centrum 0x84
#define O_postmerge_cos 0x2c
#define O_premerge_centrum 0x80
#define O_premerge_cos 0x28
#define O_qhull_command 0x214
#define O_PRINTout 0xdc
#define O_RERUN 0x18c
#define O_STOPpoint 0x1b0
#define O_TRACEdist 0x1c8
#define O_TRACEmerge 0x1cc

// qh_initflags (qhull 2003.1 global.c). The retail function reads the
// non-reentrant qhT global at lbl_1_bss_673E0 by offset; offsets come from the
// 2003.1 layout with REALfloat (checked against the retail stores), except
// fout/ferr/JOGGLEmax/qhull_command/DISTround, which are verified from retail.
// GETarea is not stored by any retail instruction in this function (unverified).
// qhmem.ferr (set by 'Tz') is not reachable from this unit: shortcut, skipped.

extern "C" {
void fn_1_2C4C48(const char* option, s32* i, f32* r);   // qh_option
void fn_1_2C9794(s32 format);                            // qh_appendprint
f64 fn_1_2C4BF0(const char* s, char** end);              // qh_strtod
s32 fn_1_2C4B94(const char* s, char** end);              // qh_strtol
void fn_1_2ED2D0(s32 code, void* facet, void* vertex);   // qh_errexit
void fn_1_2BB1B4(void* stream, const char* fmt, ...);    // fprintf
void* fn_1_2BB1A4(const char* path, const char* mode, void* stream); // freopen (NULL = standard stream)
void* fn_1_236CD0(u32 size, s32 align);                  // retail allocator (calloc slot)
char* strncat(char* dst, const char* src, u32 n);
char* strncpy(char* dst, const char* src, u32 n);
}

#define FPRINTF(...) fn_1_2BB1B4(QPTR(O_ferr), __VA_ARGS__)
#define QS32(o) (*(s32*)(lbl_1_bss_673E0 + (o)))
#define QF32(o) (*(f32*)(lbl_1_bss_673E0 + (o)))
#define QPTR(o) (*(void**)(lbl_1_bss_673E0 + (o)))
#define QADDR(o) ((void*)(lbl_1_bss_673E0 + (o)))

// qh_PRINT enum values (qhull.h).
enum {
  PR_area = 1, PR_average, PR_coplanars, PR_centrums, PR_facets, PR_facets_xridge,
  PR_geom, PR_ids, PR_inner, PR_neighbors, PR_normals, PR_outer, PR_maple,
  PR_incidences, PR_mathematica, PR_merges, PR_off, PR_options, PR_pointintersect,
  PR_pointnearest, PR_points, PR_qhull, PR_size, PR_summary, PR_triangles,
  PR_vertices, PR_vneighbors, PR_extremes
};

// ctype for the ASCII input the option parser sees.
static inline s32 is_space(s32 c) { return c == ' ' || (c >= '\t' && c <= '\r'); }
static inline s32 is_digit(s32 c) { return c >= '0' && c <= '9'; }
static inline s32 to_upper(s32 c) { return (c >= 'a' && c <= 'z') ? c - 32 : c; }

extern "C" void fn_1_2C6A80(const char* command) {
  s32 k, i, lastproject;
  char *s = (char*)command, *t, *prev_s, *start, key;
  s32 isgeom = 0, wasproject;
  f32 r;

  if (command != (const char*)QADDR(O_qhull_command)) {
    *(char*)QADDR(O_qhull_command) = '\0';
    strncat((char*)QADDR(O_qhull_command), command, 256);
  }
  while (*s && !is_space(*s))  /* skip program name */
    s++;
  while (*s) {
    while (*s && is_space(*s))
      s++;
    if (*s == '-')
      s++;
    if (!*s)
      break;
    prev_s = s;
    switch (*s++) {
    case 'd':
      fn_1_2C4C48("delaunay", NULL, NULL);
      QS32(O_DELAUNAY) = 1;
      break;
    case 'f':
      fn_1_2C4C48("facets", NULL, NULL);
      fn_1_2C9794(PR_facets);
      break;
    case 'i':
      fn_1_2C4C48("incidence", NULL, NULL);
      fn_1_2C9794(PR_incidences);
      break;
    case 'm':
      fn_1_2C4C48("mathematica", NULL, NULL);
      fn_1_2C9794(PR_mathematica);
      break;
    case 'n':
      fn_1_2C4C48("normals", NULL, NULL);
      fn_1_2C9794(PR_normals);
      break;
    case 'o':
      fn_1_2C4C48("offFile", NULL, NULL);
      fn_1_2C9794(PR_off);
      break;
    case 'p':
      fn_1_2C4C48("points", NULL, NULL);
      fn_1_2C9794(PR_points);
      break;
    case 's':
      fn_1_2C4C48("summary", NULL, NULL);
      QS32(O_PRINTsummary) = 1;
      break;
    case 'v':
      fn_1_2C4C48("voronoi", NULL, NULL);
      QS32(O_VORONOI) = 1;
      QS32(O_DELAUNAY) = 1;
      break;
    case 'A':
      if (!is_digit(*s) && *s != '.' && *s != '-')
        FPRINTF("qhull warning: no maximum cosine angle given for option 'An'.  Ignored.\n");
      else {
        if (*s == '-') {
          QF32(O_premerge_cos) = -(f32)fn_1_2C4BF0(s, &s);
          fn_1_2C4C48("Angle-premerge-", NULL, (f32*)QADDR(O_premerge_cos));
          QS32(O_PREmerge) = 1;
        } else {
          QF32(O_postmerge_cos) = (f32)fn_1_2C4BF0(s, &s);
          fn_1_2C4C48("Angle-postmerge", NULL, (f32*)QADDR(O_postmerge_cos));
          QS32(O_POSTmerge) = 1;
        }
        QS32(O_MERGING) = 1;
      }
      break;
    case 'C':
      if (!is_digit(*s) && *s != '.' && *s != '-')
        FPRINTF("qhull warning: no centrum radius given for option 'Cn'.  Ignored.\n");
      else {
        if (*s == '-') {
          QF32(O_premerge_centrum) = -(f32)fn_1_2C4BF0(s, &s);
          fn_1_2C4C48("Centrum-premerge-", NULL, (f32*)QADDR(O_premerge_centrum));
          QS32(O_PREmerge) = 1;
        } else {
          QF32(O_postmerge_centrum) = (f32)fn_1_2C4BF0(s, &s);
          fn_1_2C4C48("Centrum-postmerge", NULL, (f32*)QADDR(O_postmerge_centrum));
          QS32(O_POSTmerge) = 1;
        }
        QS32(O_MERGING) = 1;
      }
      break;
    case 'E':
      if (*s == '-')
        FPRINTF("qhull warning: negative maximum roundoff given for option 'An'.  Ignored.\n");
      else if (!is_digit(*s))
        FPRINTF("qhull warning: no maximum roundoff given for option 'En'.  Ignored.\n");
      else {
        QF32(O_DISTround) = (f32)fn_1_2C4BF0(s, &s);
        fn_1_2C4C48("Distance-roundoff", NULL, (f32*)QADDR(O_DISTround));
        QS32(O_SETroundoff) = 1;
      }
      break;
    case 'H':
      start = s;
      QS32(O_HALFspace) = 1;
      fn_1_2C4BF0(s, &t);
      while (t > s) {
        if (*t && !is_space(*t)) {
          if (*t == ',')
            t++;
          else
            FPRINTF("qhull warning: origin for Halfspace intersection should be 'Hn,n,n,...'\n");
        }
        s = t;
        fn_1_2C4BF0(s, &t);
      }
      if (start < t) {
        void* feas = fn_1_236CD0((u32)(t - start + 1), 0x12);
        QPTR(O_feasible_string) = feas;
        if (!feas) {
          FPRINTF("qhull error: insufficient memory for 'Hn,n,n'\n");
          fn_1_2ED2D0(4, NULL, NULL);   /* qh_ERRmem */
        }
        strncpy((char*)feas, start, (u32)(t - start));
        fn_1_2C4C48("Halfspace-about", NULL, NULL);
        fn_1_2C4C48((const char*)QPTR(O_feasible_string), NULL, NULL);
      } else
        fn_1_2C4C48("Halfspace", NULL, NULL);
      break;
    case 'R':
      if (!is_digit(*s))
        FPRINTF("qhull warning: missing random perturbation for option 'Rn'.  Ignored\n");
      else {
        QF32(O_RANDOMfactor) = (f32)fn_1_2C4BF0(s, &s);
        fn_1_2C4C48("Random_perturb", NULL, (f32*)QADDR(O_RANDOMfactor));
        QS32(O_RANDOMdist) = 1;
      }
      break;
    case 'V':
      if (!is_digit(*s) && *s != '-')
        FPRINTF("qhull warning: missing visible distance for option 'Vn'.  Ignored\n");
      else {
        QF32(O_MINvisible) = (f32)fn_1_2C4BF0(s, &s);
        fn_1_2C4C48("Visible", NULL, (f32*)QADDR(O_MINvisible));
      }
      break;
    case 'U':
      if (!is_digit(*s) && *s != '-')
        FPRINTF("qhull warning: missing coplanar distance for option 'Un'.  Ignored\n");
      else {
        QF32(O_MAXcoplanar) = (f32)fn_1_2C4BF0(s, &s);
        fn_1_2C4C48("U-coplanar", NULL, (f32*)QADDR(O_MAXcoplanar));
      }
      break;
    case 'W':
      if (*s == '-')
        FPRINTF("qhull warning: negative outside width for option 'Wn'.  Ignored.\n");
      else if (!is_digit(*s))
        FPRINTF("qhull warning: missing outside width for option 'Wn'.  Ignored\n");
      else {
        QF32(O_MINoutside) = (f32)fn_1_2C4BF0(s, &s);
        fn_1_2C4C48("W-outside", NULL, (f32*)QADDR(O_MINoutside));
        QS32(O_APPROXhull) = 1;
      }
      break;
    /************  sub menus ***************/
    case 'F':
      while (*s && !is_space(*s)) {
        switch (*s++) {
        case 'a':
          fn_1_2C4C48("Farea", NULL, NULL);
          fn_1_2C9794(PR_area);
          QS32(O_GETarea) = 1;
          break;
        case 'A':
          fn_1_2C4C48("FArea-total", NULL, NULL);
          QS32(O_GETarea) = 1;
          break;
        case 'c':
          fn_1_2C4C48("Fcoplanars", NULL, NULL);
          fn_1_2C9794(PR_coplanars);
          break;
        case 'C':
          fn_1_2C4C48("FCentrums", NULL, NULL);
          fn_1_2C9794(PR_centrums);
          break;
        case 'd':
          fn_1_2C4C48("Fd-cdd-in", NULL, NULL);
          QS32(O_CDDinput) = 1;
          break;
        case 'D':
          fn_1_2C4C48("FD-cdd-out", NULL, NULL);
          QS32(O_CDDoutput) = 1;
          break;
        case 'F':
          fn_1_2C4C48("FFacets-xridge", NULL, NULL);
          fn_1_2C9794(PR_facets_xridge);
          break;
        case 'i':
          fn_1_2C4C48("Finner", NULL, NULL);
          fn_1_2C9794(PR_inner);
          break;
        case 'I':
          fn_1_2C4C48("FIDs", NULL, NULL);
          fn_1_2C9794(PR_ids);
          break;
        case 'm':
          fn_1_2C4C48("Fmerges", NULL, NULL);
          fn_1_2C9794(PR_merges);
          break;
        case 'M':
          fn_1_2C4C48("FMaple", NULL, NULL);
          fn_1_2C9794(PR_maple);
          break;
        case 'n':
          fn_1_2C4C48("Fneighbors", NULL, NULL);
          fn_1_2C9794(PR_neighbors);
          break;
        case 'N':
          fn_1_2C4C48("FNeighbors-vertex", NULL, NULL);
          fn_1_2C9794(PR_vneighbors);
          break;
        case 'o':
          fn_1_2C4C48("Fouter", NULL, NULL);
          fn_1_2C9794(PR_outer);
          break;
        case 'O':
          if (QS32(O_PRINToptions1st)) {
            fn_1_2C4C48("FOptions", NULL, NULL);
            fn_1_2C9794(PR_options);
          } else
            QS32(O_PRINToptions1st) = 1;
          break;
        case 'p':
          fn_1_2C4C48("Fpoint-intersect", NULL, NULL);
          fn_1_2C9794(PR_pointintersect);
          break;
        case 'P':
          fn_1_2C4C48("FPoint-nearest", NULL, NULL);
          fn_1_2C9794(PR_pointnearest);
          break;
        case 'Q':
          fn_1_2C4C48("FQhull", NULL, NULL);
          fn_1_2C9794(PR_qhull);
          break;
        case 's':
          fn_1_2C4C48("Fsummary", NULL, NULL);
          fn_1_2C9794(PR_summary);
          break;
        case 'S':
          fn_1_2C4C48("FSize", NULL, NULL);
          fn_1_2C9794(PR_size);
          QS32(O_GETarea) = 1;
          break;
        case 't':
          fn_1_2C4C48("Ftriangles", NULL, NULL);
          fn_1_2C9794(PR_triangles);
          break;
        case 'v':
          /* option set in qh_initqhull_globals */
          fn_1_2C9794(PR_vertices);
          break;
        case 'V':
          fn_1_2C4C48("FVertex-average", NULL, NULL);
          fn_1_2C9794(PR_average);
          break;
        case 'x':
          fn_1_2C4C48("Fxtremes", NULL, NULL);
          fn_1_2C9794(PR_extremes);
          break;
        default:
          s--;
          FPRINTF("qhull warning: unknown 'F' output option %c, rest ignored\n", (int)s[0]);
          while (*++s && !is_space(*s))
            ;
          break;
        }
      }
      break;
    case 'G':
      isgeom = 1;
      fn_1_2C9794(PR_geom);
      while (*s && !is_space(*s)) {
        switch (*s++) {
        case 'a':
          fn_1_2C4C48("Gall-points", NULL, NULL);
          QS32(O_PRINTdots) = 1;
          break;
        case 'c':
          fn_1_2C4C48("Gcentrums", NULL, NULL);
          QS32(O_PRINTcentrums) = 1;
          break;
        case 'h':
          fn_1_2C4C48("Gintersections", NULL, NULL);
          QS32(O_DOintersections) = 1;
          break;
        case 'i':
          fn_1_2C4C48("Ginner", NULL, NULL);
          QS32(O_PRINTinner) = 1;
          break;
        case 'n':
          fn_1_2C4C48("Gno-planes", NULL, NULL);
          QS32(O_PRINTnoplanes) = 1;
          break;
        case 'o':
          fn_1_2C4C48("Gouter", NULL, NULL);
          QS32(O_PRINTouter) = 1;
          break;
        case 'p':
          fn_1_2C4C48("Gpoints", NULL, NULL);
          QS32(O_PRINTcoplanar) = 1;
          break;
        case 'r':
          fn_1_2C4C48("Gridges", NULL, NULL);
          QS32(O_PRINTridges) = 1;
          break;
        case 't':
          fn_1_2C4C48("Gtransparent", NULL, NULL);
          QS32(O_PRINTtransparent) = 1;
          break;
        case 'v':
          fn_1_2C4C48("Gvertices", NULL, NULL);
          QS32(O_PRINTspheres) = 1;
          break;
        case 'D':
          if (!is_digit(*s))
            FPRINTF("qhull input error: missing dimension for option 'GDn'\n");
          else {
            if (QS32(O_DROPdim) >= 0)
              FPRINTF("qhull warning: can only drop one dimension.  Previous 'GD%d' ignored\n",
                      QS32(O_DROPdim));
            QS32(O_DROPdim) = fn_1_2C4B94(s, &s);
            fn_1_2C4C48("GDrop-dim", (s32*)QADDR(O_DROPdim), NULL);
          }
          break;
        default:
          s--;
          FPRINTF("qhull warning: unknown 'G' print option %c, rest ignored\n", (int)s[0]);
          while (*++s && !is_space(*s))
            ;
          break;
        }
      }
      break;
    case 'P':
      while (*s && !is_space(*s)) {
        switch (*s++) {
        case 'd':
        case 'D': /* see qh_initthresholds() */
          key = s[-1];
          i = fn_1_2C4B94(s, &s);
          r = 0;
          if (*s == ':') {
            s++;
            r = (f32)fn_1_2C4BF0(s, &s);
          }
          if (key == 'd')
            fn_1_2C4C48("Pdrop-facets-dim-less", &i, &r);
          else
            fn_1_2C4C48("PDrop-facets-dim-more", &i, &r);
          break;
        case 'g':
          fn_1_2C4C48("Pgood-facets", NULL, NULL);
          QS32(O_PRINTgood) = 1;
          break;
        case 'G':
          fn_1_2C4C48("PGood-facet-neighbors", NULL, NULL);
          QS32(O_PRINTneighbors) = 1;
          break;
        case 'o':
          fn_1_2C4C48("Poutput-forced", NULL, NULL);
          QS32(O_FORCEoutput) = 1;
          break;
        case 'p':
          fn_1_2C4C48("Pprecision-ignore", NULL, NULL);
          QS32(O_PRINTprecision) = 0;
          break;
        case 'A':
          if (!is_digit(*s))
            FPRINTF("qhull input error: missing facet count for keep area option 'PAn'\n");
          else {
            QS32(O_KEEParea) = fn_1_2C4B94(s, &s);
            fn_1_2C4C48("PArea-keep", (s32*)QADDR(O_KEEParea), NULL);
            QS32(O_GETarea) = 1;
          }
          break;
        case 'F':
          if (!is_digit(*s))
            FPRINTF("qhull input error: missing facet area for option 'PFn'\n");
          else {
            QF32(O_KEEPminArea) = (f32)fn_1_2C4BF0(s, &s);
            fn_1_2C4C48("PFacet-area-keep", NULL, (f32*)QADDR(O_KEEPminArea));
            QS32(O_GETarea) = 1;
          }
          break;
        case 'M':
          if (!is_digit(*s))
            FPRINTF("qhull input error: missing merge count for option 'PMn'\n");
          else {
            QS32(O_KEEPmerge) = fn_1_2C4B94(s, &s);
            fn_1_2C4C48("PMerge-keep", (s32*)QADDR(O_KEEPmerge), NULL);
          }
          break;
        default:
          s--;
          FPRINTF("qhull warning: unknown 'P' print option %c, rest ignored\n", (int)s[0]);
          while (*++s && !is_space(*s))
            ;
          break;
        }
      }
      break;
    case 'Q':
      lastproject = -1;
      while (*s && !is_space(*s)) {
        switch (*s++) {
        case 'b':
        case 'B': /* handled by qh_initthresholds */
          key = s[-1];
          if (key == 'b' && *s == 'B') {
            s++;
            r = 0.5f;   /* qh_DEFAULTbox */
            QS32(O_SCALEinput) = 1;
            fn_1_2C4C48("QbBound-unit-box", NULL, &r);
            break;
          }
          if (key == 'b' && *s == 'b') {
            s++;
            QS32(O_SCALElast) = 1;
            fn_1_2C4C48("Qbbound-last", NULL, NULL);
            break;
          }
          k = fn_1_2C4B94(s, &s);
          r = 0.0f;
          wasproject = 0;
          if (*s == ':') {
            s++;
            if ((r = (f32)fn_1_2C4BF0(s, &s)) == 0.0f) {
              t = s; /* need true dimension for memory allocation */
              while (*t && !is_space(*t)) {
                if (to_upper(*t++) == 'B'
                    && k == fn_1_2C4B94(t, &t)
                    && *t++ == ':'
                    && fn_1_2C4BF0(t, &t) == 0.0) {
                  QS32(O_PROJECTinput)++;
                  fn_1_2C4C48("Qb-project-dim", &k, NULL);
                  wasproject = 1;
                  lastproject = k;
                  break;
                }
              }
            }
          }
          if (!wasproject) {
            if (lastproject == k && r == 0.0f)
              lastproject = -1; /* doesn't catch all possible sequences */
            else if (key == 'b') {
              QS32(O_SCALEinput) = 1;
              if (r == 0.0f)
                r = -0.5f;      /* -qh_DEFAULTbox */
              fn_1_2C4C48("Qbound-dim-low", &k, &r);
            } else {
              QS32(O_SCALEinput) = 1;
              if (r == 0.0f)
                r = 0.5f;       /* qh_DEFAULTbox */
              fn_1_2C4C48("QBound-dim-high", &k, &r);
            }
          }
          break;
        case 'c':
          fn_1_2C4C48("Qcoplanar-keep", NULL, NULL);
          QS32(O_KEEPcoplanar) = 1;
          break;
        case 'f':
          fn_1_2C4C48("Qfurthest-outside", NULL, NULL);
          QS32(O_BESToutside) = 1;
          break;
        case 'g':
          fn_1_2C4C48("Qgood-facets-only", NULL, NULL);
          QS32(O_ONLYgood) = 1;
          break;
        case 'i':
          fn_1_2C4C48("Qinterior-keep", NULL, NULL);
          QS32(O_KEEPinside) = 1;
          break;
        case 'm':
          fn_1_2C4C48("Qmax-outside-only", NULL, NULL);
          QS32(O_ONLYmax) = 1;
          break;
        case 'r':
          fn_1_2C4C48("Qrandom-outside", NULL, NULL);
          QS32(O_RANDOMoutside) = 1;
          break;
        case 's':
          fn_1_2C4C48("Qsearch-initial-simplex", NULL, NULL);
          QS32(O_ALLpoints) = 1;
          break;
        case 't':
          fn_1_2C4C48("Qtriangulate", NULL, NULL);
          QS32(O_TRIangulate) = 1;
          break;
        case 'T':
          fn_1_2C4C48("QTestPoints", NULL, NULL);
          if (!is_digit(*s))
            FPRINTF("qhull input error: missing number of test points for option 'QTn'\n");
          else {
            QS32(O_TESTpoints) = fn_1_2C4B94(s, &s);
            fn_1_2C4C48("QTestPoints", (s32*)QADDR(O_TESTpoints), NULL);
          }
          break;
        case 'u':
          fn_1_2C4C48("QupperDelaunay", NULL, NULL);
          QS32(O_UPPERdelaunay) = 1;
          break;
        case 'v':
          fn_1_2C4C48("Qvertex-neighbors-convex", NULL, NULL);
          QS32(O_TESTvneighbors) = 1;
          break;
        case 'x':
          fn_1_2C4C48("Qxact-merge", NULL, NULL);
          QS32(O_MERGEexact) = 1;
          break;
        case 'z':
          fn_1_2C4C48("Qz-infinity-point", NULL, NULL);
          QS32(O_ATinfinity) = 1;
          break;
        case '0':
          fn_1_2C4C48("Q0-no-premerge", NULL, NULL);
          QS32(O_NOpremerge) = 1;
          break;
        case '1':
          if (!is_digit(*s)) {
            fn_1_2C4C48("Q1-no-angle-sort", NULL, NULL);
            QS32(O_ANGLEmerge) = 0;
            break;
          }
          switch (*s++) {
          case '0':
            fn_1_2C4C48("Q10-no-narrow", NULL, NULL);
            QS32(O_NOnarrow) = 1;
            break;
          case '1':
            fn_1_2C4C48("Q11-trinormals Qtriangulate", NULL, NULL);
            QS32(O_TRInormals) = 1;
            QS32(O_TRIangulate) = 1;
            break;
          default:
            s--;
            FPRINTF("qhull warning: unknown 'Q' qhull option 1%c, rest ignored\n", (int)s[0]);
            while (*++s && !is_space(*s))
              ;
            break;
          }
          break;
        case '2':
          fn_1_2C4C48("Q2-no-merge-independent", NULL, NULL);
          QS32(O_MERGEindependent) = 0;
          goto LABELcheckdigit;
        case '3':
          fn_1_2C4C48("Q3-no-merge-vertices", NULL, NULL);
          QS32(O_MERGEvertices) = 0;
        LABELcheckdigit:
          if (is_digit(*s))
            FPRINTF("qhull warning: can not follow '1', '2', or '3' with a digit.  '%c' skipped.\n",
                    *s++);
          break;
        case '4':
          fn_1_2C4C48("Q4-avoid-old-into-new", NULL, NULL);
          QS32(O_AVOIDold) = 1;
          break;
        case '5':
          fn_1_2C4C48("Q5-no-check-outer", NULL, NULL);
          QS32(O_SKIPcheckmax) = 1;
          break;
        case '6':
          fn_1_2C4C48("Q6-no-concave-merge", NULL, NULL);
          QS32(O_SKIPconvex) = 1;
          break;
        case '7':
          fn_1_2C4C48("Q7-no-breadth-first", NULL, NULL);
          QS32(O_VIRTUALmemory) = 1;
          break;
        case '8':
          fn_1_2C4C48("Q8-no-near-inside", NULL, NULL);
          QS32(O_NOnearinside) = 1;
          break;
        case '9':
          fn_1_2C4C48("Q9-pick-furthest", NULL, NULL);
          QS32(O_PICKfurthest) = 1;
          break;
        case 'G':
          i = fn_1_2C4B94(s, &t);
          if (QS32(O_GOODpoint))
            FPRINTF("qhull warning: good point already defined for option 'QGn'.  Ignored\n");
          else if (s == t)
            FPRINTF("qhull warning: missing good point id for option 'QGn'.  Ignored\n");
          else if (i < 0 || *s == '-') {
            QS32(O_GOODpoint) = i - 1;
            fn_1_2C4C48("QGood-if-dont-see-point", &i, NULL);
          } else {
            QS32(O_GOODpoint) = i + 1;
            fn_1_2C4C48("QGood-if-see-point", &i, NULL);
          }
          s = t;
          break;
        case 'J':
          if (!is_digit(*s) && *s != '-')
            QF32(O_JOGGLEmax) = 0.0f;
          else {
            QF32(O_JOGGLEmax) = (f32)fn_1_2C4BF0(s, &s);
            fn_1_2C4C48("QJoggle", NULL, (f32*)QADDR(O_JOGGLEmax));
          }
          break;
        case 'R':
          if (!is_digit(*s) && *s != '-')
            FPRINTF("qhull warning: missing random seed for option 'QRn'.  Ignored\n");
          else {
            i = fn_1_2C4B94(s, &s);
            QS32(O_ROTATErandom) = i;
            if (i > 0)
              fn_1_2C4C48("QRotate-id", &i, NULL);
            else if (i < -1)
              fn_1_2C4C48("QRandom-seed", &i, NULL);
          }
          break;
        case 'V':
          i = fn_1_2C4B94(s, &t);
          if (QS32(O_GOODvertex))
            FPRINTF("qhull warning: good vertex already defined for option 'QVn'.  Ignored\n");
          else if (s == t)
            FPRINTF("qhull warning: no good point id given for option 'QVn'.  Ignored\n");
          else if (i < 0) {
            QS32(O_GOODvertex) = i - 1;
            fn_1_2C4C48("QV-good-facets-not-point", &i, NULL);
          } else {
            fn_1_2C4C48("QV-good-facets-point", &i, NULL);
            QS32(O_GOODvertex) = i + 1;
          }
          s = t;
          break;
        default:
          s--;
          FPRINTF("qhull warning: unknown 'Q' qhull option %c, rest ignored\n", (int)s[0]);
          while (*++s && !is_space(*s))
            ;
          break;
        }
      }
      break;
    case 'T':
      while (*s && !is_space(*s)) {
        if (is_digit(*s) || *s == '-')
          QS32(O_IStracing) = fn_1_2C4B94(s, &s);
        else
          switch (*s++) {
          case 'c':
            fn_1_2C4C48("Tcheck-frequently", NULL, NULL);
            QS32(O_CHECKfrequently) = 1;
            break;
          case 's':
            fn_1_2C4C48("Tstatistics", NULL, NULL);
            QS32(O_PRINTstatistics) = 1;
            break;
          case 'v':
            fn_1_2C4C48("Tverify", NULL, NULL);
            QS32(O_VERIFYoutput) = 1;
            break;
          case 'z':
            if (!QPTR(O_fout))
              FPRINTF("qhull warning: output file undefined (stdout).  Option 'Tz' ignored.\n");
            else {
              fn_1_2C4C48("Tz-stdout", NULL, NULL);
              QPTR(O_ferr) = QPTR(O_fout);
              /* shortcut: qhmem.ferr (mem.c global) is not set here */
            }
            break;
          case 'C':
            if (!is_digit(*s))
              FPRINTF("qhull warning: missing point id for cone for trace option 'TCn'.  Ignored\n");
            else {
              i = fn_1_2C4B94(s, &s);
              fn_1_2C4C48("TCone-stop", &i, NULL);
              QS32(O_STOPcone) = i + 1;
            }
            break;
          case 'F':
            if (!is_digit(*s))
              FPRINTF("qhull warning: missing frequency count for trace option 'TFn'.  Ignored\n");
            else {
              QS32(O_REPORTfreq) = fn_1_2C4B94(s, &s);
              fn_1_2C4C48("TFacet-log", (s32*)QADDR(O_REPORTfreq), NULL);
              QS32(O_REPORTfreq2) = QS32(O_REPORTfreq) / 2; /* for tracemerging() */
            }
            break;
          case 'I':
            if (s[0] != ' ' || s[1] == '\"' || s[1] == '\'' || is_space(s[1])) {
              s++;
              FPRINTF("qhull warning: option 'TI' mistyped.\nUse 'TI', one space, file name, and space or end-of-line.\nDo not use quotes.  Option 'FI' ignored.\n");
            } else { /* not a procedure because of qh_option (filename, NULL, NULL); */
              char filename[500];
              char* p = filename;

              s++;
              while (*s) {
                if (p - filename >= (s32)sizeof(filename) - 2) {
                  FPRINTF("qhull error: filename for 'TI' too long.\n");
                  fn_1_2ED2D0(1, NULL, NULL);   /* qh_ERRinput */
                }
                if (is_space(*s))
                  break;
                *(p++) = *s++;
              }
              *p = '\0';
              if (!fn_1_2BB1A4(filename, "r", NULL)) {
                FPRINTF("qhull error: could not open file \"%s\".", filename);
                fn_1_2ED2D0(1, NULL, NULL);   /* qh_ERRinput */
              } else {
                fn_1_2C4C48("TInput-file", NULL, NULL);
                fn_1_2C4C48(filename, NULL, NULL);
              }
            }
            break;
          case 'O':
            if (s[0] != ' ' || s[1] == '\"' || is_space(s[1])) {
              s++;
              FPRINTF("qhull warning: option 'TO' mistyped.\nUse 'TO', one space, file name, and space or end-of-line.\nThe file name may be enclosed in single quotes.\nDo not use double quotes.  Option 'FO' ignored.\n");
            } else { /* not a procedure because of qh_option (filename, NULL, NULL); */
              char filename[500];
              char* p = filename;
              s32 isquote = 0;

              s++;
              if (*s == '\'') {
                isquote = 1;
                s++;
              }
              while (*s) {
                if (p - filename >= (s32)sizeof(filename) - 2) {
                  FPRINTF("qhull error: filename for 'TO' too long.\n");
                  fn_1_2ED2D0(1, NULL, NULL);   /* qh_ERRinput */
                }
                if (isquote) {
                  if (*s == '\'') {
                    s++;
                    isquote = 0;
                    break;
                  }
                } else if (is_space(*s))
                  break;
                *(p++) = *s++;
              }
              *p = '\0';
              if (isquote)
                FPRINTF("qhull error: missing end quote for option 'TO'.  Rest of line ignored.\n");
              else if (!fn_1_2BB1A4(filename, "w", NULL)) {
                FPRINTF("qhull error: could not open file \"%s\".", filename);
                fn_1_2ED2D0(1, NULL, NULL);   /* qh_ERRinput */
              } else {
                fn_1_2C4C48("TOutput-file", NULL, NULL);
                fn_1_2C4C48(filename, NULL, NULL);
              }
            }
            break;
          case 'P':
            if (!is_digit(*s))
              FPRINTF("qhull warning: missing point id for trace option 'TPn'.  Ignored\n");
            else {
              QS32(O_TRACEpoint) = fn_1_2C4B94(s, &s);
              fn_1_2C4C48("Trace-point", (s32*)QADDR(O_TRACEpoint), NULL);
            }
            break;
          case 'M':
            if (!is_digit(*s))
              FPRINTF("qhull warning: missing merge id for trace option 'TMn'.  Ignored\n");
            else {
              QS32(O_TRACEmerge) = fn_1_2C4B94(s, &s);
              fn_1_2C4C48("Trace-merge", (s32*)QADDR(O_TRACEmerge), NULL);
            }
            break;
          case 'R':
            if (!is_digit(*s))
              FPRINTF("qhull warning: missing rerun count for trace option 'TRn'.  Ignored\n");
            else {
              QS32(O_RERUN) = fn_1_2C4B94(s, &s);
              fn_1_2C4C48("TRerun", (s32*)QADDR(O_RERUN), NULL);
            }
            break;
          case 'V':
            i = fn_1_2C4B94(s, &t);
            if (s == t)
              FPRINTF("qhull warning: missing furthest point id for trace option 'TVn'.  Ignored\n");
            else if (i < 0) {
              QS32(O_STOPpoint) = i - 1;
              fn_1_2C4C48("TV-stop-before-point", &i, NULL);
            } else {
              QS32(O_STOPpoint) = i + 1;
              fn_1_2C4C48("TV-stop-after-point", &i, NULL);
            }
            s = t;
            break;
          case 'W':
            if (!is_digit(*s))
              FPRINTF("qhull warning: missing max width for trace option 'TWn'.  Ignored\n");
            else {
              QF32(O_TRACEdist) = (f32)fn_1_2C4BF0(s, &s);
              fn_1_2C4C48("TWide-trace", NULL, (f32*)QADDR(O_TRACEdist));
            }
            break;
          default:
            s--;
            FPRINTF("qhull warning: unknown 'T' trace option %c, rest ignored\n", (int)s[0]);
            while (*++s && !is_space(*s))
              ;
            break;
          }
      }
      break;
    default:
      FPRINTF("qhull warning: unknown flag %c (%x)\n", (int)s[-1], (int)s[-1]);
      break;
    }
    if (s - 1 == prev_s && *s && !is_space(*s)) {
      FPRINTF("qhull warning: missing space after flag %c (%x); reserved for menu. Skipped.\n",
              (int)*prev_s, (int)*prev_s);
      while (*s && !is_space(*s))
        s++;
    }
  }
  if (isgeom && !QS32(O_FORCEoutput) && QS32(O_PRINTout + 4))
    FPRINTF("qhull warning: additional output formats are not compatible with Geomview\n");
  /* set derived values in qh_initqhull_globals */
}
