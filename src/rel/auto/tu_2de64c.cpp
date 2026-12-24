// REL unit .text 0x2DE64C..0x2DFA44 (tu_2de64c).
//
// qhull poly2.c / qhull.c: qh_makenewfacets, qh_initialvertices, qh_initialhull,
// qh_initbuild. Global state: qhT at lbl_1_bss_673E0, qhstat at lbl_1_bss_67F78.
// Fields are read at their retail offsets.

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

extern char lbl_1_bss_673E0[];
extern char lbl_1_bss_67F78[];
extern f32 __float_max;

extern char lbl_1_rodata_218C4[];
extern char lbl_1_rodata_216F0[];
extern char lbl_1_rodata_216F4[];
extern char lbl_1_rodata_219D8[];
extern char lbl_1_rodata_21B50[];
extern char lbl_1_rodata_21B54[];
extern char lbl_1_rodata_21B84[];
extern char lbl_1_rodata_21BD8[];
extern char lbl_1_rodata_21BE0[];
extern char lbl_1_rodata_21BE8[];
extern char lbl_1_rodata_21BF8[];
extern char lbl_1_rodata_21C00[];
extern char lbl_1_rodata_21D24[];
extern char lbl_1_rodata_21D5C[];
extern char lbl_1_rodata_21D7C[];
extern char lbl_1_rodata_21DA0[];
extern char lbl_1_rodata_21E28[];
extern char lbl_1_rodata_21EB4[];
extern char lbl_1_data_38BA8[];

// qhT at lbl_1_bss_673E0.
#define H_S32(o) (*(s32*)(lbl_1_bss_673E0 + (o)))
#define H_U32(o) (*(u32*)(lbl_1_bss_673E0 + (o)))
#define H_F32(o) (*(f32*)(lbl_1_bss_673E0 + (o)))
#define H_PTR(o) (*(void**)(lbl_1_bss_673E0 + (o)))

// qhstat at lbl_1_bss_67F78.
#define S_S32(o) (*(s32*)(lbl_1_bss_67F78 + (o)))

// Field access on facet, vertex and set records.
#define F_PTR(p, o) (*(void**)((char*)(p) + (o)))
#define F_U8(p, o) (*(u8*)((char*)(p) + (o)))
#define F_S32(p, o) (*(s32*)((char*)(p) + (o)))
#define F_U32(p, o) (*(u32*)((char*)(p) + (o)))
#define F_F32(p, o) (*(f32*)((char*)(p) + (o)))

extern "C" {
double floor(double x);
void* memset(void*, int, unsigned long);
void fn_1_2BB1B4(void* ctx, const char* fmt, ...);
void fn_1_2ED2D0(s32 code, void* a, void* b);
void fn_1_2ED2C8(void* a, s32 b, s32 c);
void fn_1_2E4294(const char* msg);
void* fn_1_2D4B38(s32 size);
void* fn_1_2E7AEC(s32 n, void* g);
void fn_1_2E7638(void** p);
s32 fn_1_2E7D68(void* set);
s32 fn_1_2E894C(void* set, void* f);
void* fn_1_2E9004(void* list);
void fn_1_2E99B4(void* set, void* elem, ...);
void fn_1_2E9A5C(void** set, void* a, void* elem);
void fn_1_2C1620(s32 dim, void* a, void* b, void* c, void** out);
void* fn_1_2DB560(void* f, void* set, s32* flag);
void* fn_1_2DB440(void* f, void* set, s32* flag);
void fn_1_2DC610(void* f);
s32 fn_1_2DC21C(void* f, s32 a, s32 b);
void fn_1_2C157C(void* f);
void fn_1_2C3C68(void* a, void* set, s32 b, s32* flag);
s32 fn_1_2C0550(void);
void fn_1_2DD3D8(s32 a, s32 b);
void fn_1_2E05E8(void* vertices);
void* fn_1_2BD100(void* vertices);
void fn_1_2BB9E8(void* f);
void fn_1_2BE5E0(void* point, void* facet, f32* dist);
f32 fn_1_2BD21C(void* a, void* b);
void fn_1_2DFF60(void* f, s32 b);
s32 fn_1_2E6258(void* a, void* b, s32 c);
void fn_1_2E08E0(void* f);
void fn_1_2E1B80(void* f, s32 b);
void fn_1_2C4C48(void* a, s32 b, f32* c);
void* fn_1_2C1F8C(void* a, s32 b, s32 c);
void fn_1_2BFD3C(void* a, s32 b, s32 c, f32 x, f32 y, f32 z);
void fn_1_2C3FD0(void);
void fn_1_2E4B88(void* a1, void* a2, s32 a3);
void* fn_1_2BD98C(void* point, void* startfacet, f32* dist, s32 bestoutside, s32* isoutside, s32* numpart);
s32 fn_1_2DA8F8(void* p);
void fn_1_2DA868(void* f);
void* fn_1_2DE888(s32 dim, void* p1, void* p2, void* p3);
void fn_1_2DEE40(void* vertices);
}

// Vertex lookup used by the set walks: idx below H200 indexes the H204 table
// (rows of H1F8 floats, the address itself); larger idx indexes the H_AE0 set
// (slot 0 is its size). Negative or out of range gives NULL.
static void* elem_at(s32 idx) {
    if (idx < 0) return 0;
    if (idx < H_S32(0x200)) return (char*)H_PTR(0x204) + idx * H_S32(0x1F8) * 4;
    s32 j = idx - H_S32(0x200);
    if (j < fn_1_2E7D68(H_PTR(0xAE0))) return *(void**)((char*)H_PTR(0xAE0) + j * 4 + 4);
    return 0;
}

// Vertex id stamp: the top 24 bits of word 0x14 hold the counter, low byte kept.
static void stamp(void* p, s32 v) {
    F_U32(p, 0x14) = (F_U32(p, 0x14) & 0xFF) | ((u32)v << 8);
}

// qh_makenewfacets: adds the apex vertex for point a and builds new facets from
// the visible list; returns the apex.
extern "C" void* fn_1_2DE64C(void* a) {
    s32 flag = 0;
    void* r25 = 0;
    void* r26 = 0;
    H_PTR(0xA24) = H_PTR(0xA1C);
    H_PTR(0xA48) = H_PTR(0xA44);
    S_S32(0x31C) += 1;
    void* r28 = fn_1_2D4B38(0x18);
    memset(r28, 0, 0x18);
    if (H_U32(0xA64) == 0xFFFFFF) {
        fn_1_2BB1B4(H_PTR(0xA04), lbl_1_rodata_218C4, 0xFFFFFF);
        fn_1_2ED2D0(1, 0, 0);
    }
    if (H_S32(0xA64) == H_S32(0xA38)) H_PTR(0xA3C) = r28;
    s32 v = H_S32(0xA64);
    H_S32(0xA64) = v + 1;
    stamp(r28, v);
    F_PTR(r28, 0x8) = a;
    fn_1_2DC610(r28);
    H_S32(0xAC4) += 1;
    if (H_S32(0x9C) == 0) H_S32(0xA94) = 1;

    for (void* f = H_PTR(0xA28); f != 0 && (F_U8(f, 0x3D) & 0x10); f = F_PTR(f, 0x1C)) {
        void* set = F_PTR(f, 0x28);
        if (set != 0) {
            for (void** q = (void**)((char*)set + 4); *q != 0; q++) F_U8(*q, 0x3D) &= ~2;
        }
        if (F_PTR(f, 0x24) != 0) {
            F_S32(f, 0x34) = H_S32(0xAC4);
            r25 = fn_1_2DB560(f, r28, &flag);
        }
        if (F_U8(f, 0x3D) & 4) r26 = fn_1_2DB440(f, r28, &flag);
        if (H_S32(0x9C) == 0) {
            if (r25 != 0) r26 = r25;
            if (r26 != 0) F_PTR(f, 0x10) = r26;
            else S_S32(0x190) += 1;
            F_S32(F_PTR(f, 0x28), 4) = 0;
        }
    }
    if (H_S32(0x58) >= 4) fn_1_2ED2C8(H_PTR(0xA24), 0, 1);
    return r28;
}

// qh_initialvertices: picks dim+1 points for the initial simplex (p1 = maxpoints,
// p2 = first point, p3 = point count) and returns their vertices.
// fn_1_2E7AEC is qh_settemp; its second argument is unused.
extern "C" void* fn_1_2DE888(s32 dim, void* p1, void* p2, void* p3) {
    void* retSet = fn_1_2E7AEC(dim + 1, p1);
    void* set = fn_1_2E7AEC(dim + 1, p1);
    if (H_U32(0x0) != 0) {
        fn_1_2C1620(dim, 0, p2, p3, &set);
    } else if (H_U32(0x17C) != 0) {
        // The double at 219E0 is the compiler's int-to-float bias, so plain casts.
        f32 q31 = *(const f32*)lbl_1_rodata_21B50;
        s32 r24 = dim + 1;
        while (fn_1_2E7D68(set) != r24) {
            f32 t = (f32)H_S32(0x200) * ((f32)fn_1_2C0550() / q31);
            s32 r29 = (s32)floor((f64)t);
            for (;;) {
                if (fn_1_2E894C(set, elem_at(r29)) == 0) break;
                r29 = (r29 + 1 < H_S32(0x200)) ? r29 + 1 : 0;
            }
            fn_1_2E99B4(&set, elem_at(r29));
        }
    } else if (H_S32(0x1F8) < 8) {
        fn_1_2C1620(dim, p1, p2, p3, &set);
    } else {
        void* setC = fn_1_2E7AEC(dim + 1, p1);
        fn_1_2E99B4(&set, F_PTR(p1, 0x4));
        fn_1_2E99B4(&set, F_PTR(p1, 0x8));
        fn_1_2C1620(dim < 6 ? dim : 6, p1, p2, p3, &set);
        s32 r29 = fn_1_2E7D68(set);
        if (p1 != 0) {
            s32 n = fn_1_2E7D68(p1);
            for (s32 k = 0; k < n; k++) {
                void* r23 = F_PTR(p1, 4 + 4 * k);
                if ((k & 1) == 0) continue;
                if (fn_1_2E894C(set, r23) != 0) continue;
                if (fn_1_2E894C(setC, r23) != 0) continue;
                s32 f8 = 0;
                fn_1_2C3C68(r23, set, r29, &f8);
                if (f8 != 0) {
                    fn_1_2E99B4(&setC, r23);
                } else {
                    fn_1_2E99B4(&set, r23);
                    r29 += 1;
                    if (r29 == dim) break;
                }
            }
        }
        while (r29 != dim) {
            void* r23 = fn_1_2E9004(p1);
            if (r23 == 0) break;
            if (fn_1_2E894C(set, r23) != 0) continue;
            if (fn_1_2E894C(setC, r23) != 0) continue;
            s32 f8 = 0;
            fn_1_2C3C68(r23, set, r29, &f8);
            if (f8 != 0) {
                fn_1_2E99B4(&setC, r23);
            } else {
                fn_1_2E99B4(&set, r23);
                r29 += 1;
            }
        }
        s32 r31 = 0;
        while (r29 != dim) {
            void* r23 = elem_at(r31);
            r31 += 1;
            if (r23 == 0) break;
            if (fn_1_2E894C(set, r23) != 0) continue;
            if (fn_1_2E894C(setC, r23) != 0) continue;
            s32 f8 = 0;
            fn_1_2C3C68(r23, set, r29, &f8);
            if (f8 == 0) {
                fn_1_2E99B4(&set, r23);
                r29 += 1;
            }
        }
        fn_1_2E7638(&setC);
        fn_1_2C1620(dim, p1, p2, p3, &set);
    }

    if (set != 0) {
        for (void** q = (void**)((char*)set + 4); *q != 0; q++) {
            void* elem = *q;
            S_S32(0x31C) += 1;
            void* nf = fn_1_2D4B38(0x18);
            memset(nf, 0, 0x18);
            if (H_U32(0xA64) == 0xFFFFFF) {
                fn_1_2BB1B4(H_PTR(0xA04), lbl_1_rodata_218C4, 0xFFFFFF);
                fn_1_2ED2D0(1, 0, 0);
            }
            if (H_S32(0xA64) == H_S32(0xA38)) H_PTR(0xA3C) = nf;
            s32 v = H_S32(0xA64);
            H_S32(0xA64) = v + 1;
            stamp(nf, v);
            F_PTR(nf, 0x8) = elem;
            fn_1_2E9A5C(&retSet, 0, nf);
        }
    }
    fn_1_2E7638(&set);
    return retSet;
}

// qh_initialhull: creates the simplex, orients it outward and checks its angles.
extern "C" void fn_1_2DEE40(void* vertices) {
    fn_1_2E05E8(vertices);
    fn_1_2DD3D8(0, 1);
    f32 best = __float_max;
    H_PTR(0xA20) = H_PTR(0xA18);
    H_PTR(0xA08) = fn_1_2BD100(vertices);
    void* r29 = H_PTR(0xA18);
    fn_1_2BB9E8(r29);
    S_S32(0x268) += 1;
    f32 fc;
    fn_1_2BE5E0(H_PTR(0xA08), r29, &fc);
    if (fc > *(const f32*)lbl_1_rodata_216F0) {
        for (void* f = H_PTR(0xA18); f != 0 && F_PTR(f, 0x1C) != 0; f = F_PTR(f, 0x1C)) {
            F_U8(f, 0x3D) ^= 8;
        }
    }
    for (void* f = H_PTR(0xA18); f != 0 && F_PTR(f, 0x1C) != 0; f = F_PTR(f, 0x1C)) {
        fn_1_2BB9E8(f);
    }
    for (void* f = H_PTR(0xA18); f != 0 && F_PTR(f, 0x1C) != 0; f = F_PTR(f, 0x1C)) {
        if (fn_1_2DC21C(f, 0, 1) == 0) {
            F_U8(f, 0x3E) &= ~0x80;
            for (void* g = H_PTR(0xA18); g != 0 && F_PTR(g, 0x1C) != 0; g = F_PTR(g, 0x1C)) {
                F_U8(g, 0x3D) ^= 8;
                fn_1_2C157C(g);
            }
            break;
        }
    }
    for (void* f = H_PTR(0xA18); f != 0 && F_PTR(f, 0x1C) != 0; f = F_PTR(f, 0x1C)) {
        if (fn_1_2DC21C(f, 0, 0) == 0) {
            fn_1_2E4294(lbl_1_rodata_21B54);
            fn_1_2BB1B4(H_PTR(0xA04), lbl_1_rodata_21B84, F_S32(f, 0x38));
            fn_1_2ED2D0(2, f, 0);
        }
        void* set = F_PTR(f, 0x28);
        if (set != 0) {
            for (void** q = (void**)((char*)set + 4); *q != 0; q++) {
                f32 d = fn_1_2BD21C(F_PTR(f, 0xC), F_PTR(*q, 0xC));
                if (best > d) best = d;
            }
        }
    }
    if (best < *(const f64*)lbl_1_rodata_21BD8 && H_U32(0x90) == 0) {
        H_S32(0x668) = 1;
        f32 tmp = (f32)(*(const f64*)lbl_1_rodata_21BE0 + (f64)best);
        fn_1_2C4C48(lbl_1_rodata_21BE8, 0, &tmp);
        if (best < *(const f64*)lbl_1_rodata_21BF8 && H_S32(0x188) == 0 && H_U32(0xD8) != 0) {
            fn_1_2BB1B4(H_PTR(0xA04), lbl_1_rodata_21C00, (f64)(-best));
        }
    }
    S_S32(0x2A8) = H_S32(0x1F8) + 1;
    fn_1_2E08E0(H_PTR(0xA18));
    fn_1_2E1B80(H_PTR(0xA18), 1);
}

// qh_initbuild: builds the initial hull, partitions all points into it and
// finds the good facets.
extern "C" void fn_1_2DF174(void) {
    H_S32(0xA78) = -1;
    H_S32(0xB14) = 0;
    H_S32(0xA60) = 0;
    H_S32(0xA64) = 0;
    H_S32(0xA5C) = 0;
    H_S32(0xAC8) = 0;
    H_S32(0xAC4) = 0;
    H_S32(0xA84) = 0;

    s32 h40 = H_S32(0x40);
    if (h40 > 0) {
        H_PTR(0x44) = elem_at(h40 - 1);
    } else if (h40 < 0) {
        H_PTR(0x44) = elem_at(-1 - h40);
    }
    s32 h4c = H_S32(0x4C);
    if (h4c > 0) {
        H_PTR(0x50) = elem_at(h4c - 1);
    } else if (h4c < 0) {
        H_PTR(0x50) = elem_at(-1 - h4c);
    }

    bool bad = false;
    if (H_S32(0x40) != 0) {
        u32 h44 = (u32)H_PTR(0x44);
        u32 hi = (u32)elem_at(H_S32(0x200) - 1);
        if (h44 < (u32)H_PTR(0x204) || h44 > hi) bad = true;
    }
    if (!bad && H_S32(0x4C) != 0) {
        u32 h50 = (u32)H_PTR(0x50);
        u32 hi = (u32)elem_at(H_S32(0x200) - 1);
        if (h50 < (u32)H_PTR(0x204) || h50 > hi) bad = true;
    }
    if (bad) {
        fn_1_2BB1B4(H_PTR(0xA04), lbl_1_rodata_21D24, H_S32(0x200) - 1);
        fn_1_2ED2D0(1, 0, 0);
    }

    void* set18 = fn_1_2C1F8C(H_PTR(0x204), H_S32(0x200), H_S32(0x1F8));
    if (H_U32(0x194) != 0) {
        fn_1_2BFD3C(H_PTR(0x204), H_S32(0x200), H_S32(0x1F8), H_F32(0x664), H_F32(0x648), H_F32(0x650));
    }
    fn_1_2C3FD0();

    if (H_U32(0x30) != 0) {
        f32 mx = __float_max;
        f32 c = *(const f32*)lbl_1_rodata_219D8;
        u32 off = (u32)H_S32(0x1F8) << 2;
        f32* p9 = (f32*)((char*)H_PTR(0x624) + off);
        f32* p8 = (f32*)((char*)H_PTR(0x628) + off);
        if (p9[-1] > mx * c && p8[-1] < (-mx) * c) {
            s32 n38 = H_S32(0x38);
            s32 h48 = H_S32(0x48);
            s32 h1a4 = H_S32(0x1A4);
            char* p = lbl_1_bss_673E0 + 0x70;
            s32 k = 28;
            while (k-- != 0) {
                p -= 4;
                if (F_S32(p, 0xDC) == 7 && n38 < 0 && h48 == 0 && h1a4 == 0) break;
            }
            if (k < 0) {
                f32 c2 = *(const f32*)lbl_1_rodata_216F4;
                if (H_U32(0x1D0) != 0) {
                    p8[-1] = c2 * H_F32(0x634);
                    H_S32(0x48) = 1;
                } else {
                    p9[-1] = c2 * (-H_F32(0x634));
                    if (H_U32(0x48) == 0) H_S32(0x1A4) = 1;
                }
            }
        }
    }

    void* retSet = fn_1_2DE888(H_S32(0x1F8), set18, H_PTR(0x204), (void*)H_S32(0x200));
    fn_1_2DEE40(retSet);
    fn_1_2E4B88(retSet, H_PTR(0x204), H_S32(0x200));

    if (H_U32(0xD0) != 0 || H_S32(0x1B4) != 0 || H_S32(0x58) != 0) {
        if (H_S32(0x1B4) != 0 || H_S32(0x58) != 0) {
            s32 r5 = H_S32(0x58) != 0 ? H_S32(0x58) : H_S32(0x1B4);
            fn_1_2BB1B4(H_PTR(0xA04), lbl_1_rodata_21D5C, r5, lbl_1_bss_673E0 + 0x314, lbl_1_bss_673E0 + 0x214);
        }
        fn_1_2BB1B4(H_PTR(0xA04), lbl_1_rodata_21D7C, lbl_1_data_38BA8, lbl_1_bss_673E0 + 0x414);
    }

    fn_1_2DD3D8(0, 1);
    void* r28 = 0;
    f32 best = -__float_max;
    H_PTR(0xA20) = H_PTR(0xA18);
    for (void* f = H_PTR(0xA18); f != 0 && F_PTR(f, 0x1C) != 0; f = F_PTR(f, 0x1C)) {
        if (F_U32(f, 0x2C) != 0 && F_F32(f, 0) > best) {
            r28 = f;
            best = F_F32(f, 0);
        }
    }
    if (r28 != 0) {
        fn_1_2DA868(r28);
        if (H_PTR(0xA20) == 0) H_PTR(0xA20) = H_PTR(0xA1C);
        void* t = H_PTR(0xA20);
        void* n = F_PTR(t, 0x18);
        F_PTR(r28, 0x18) = n;
        if (n != 0) F_PTR(n, 0x1C) = r28;
        F_PTR(t, 0x18) = r28;
        F_PTR(r28, 0x1C) = t;
        if (H_PTR(0xA18) == t) H_PTR(0xA18) = r28;
        H_PTR(0xA20) = r28;
        H_S32(0xA4C) += 1;
    }
    if (H_U32(0xAC) != 0) {
        H_F32(0x63C) = H_F32(0x28);
        H_F32(0x638) = H_F32(0x80);
    }

    if (H_U32(0x9C) != 0) {
        if (H_S32(0x4C) > 0 && H_U32(0x7C) != 0) {
            fn_1_2BB1B4(H_PTR(0xA04), lbl_1_rodata_21DA0);
            fn_1_2ED2D0(1, 0, 0);
        }
        if (H_U32(0x48) == 0 && H_S32(0x40) == 0 &&
            (H_U32(0x74) != 0 || H_U32(0xAC) != 0 || H_U32(0x50) == 0)) {
            fn_1_2BB1B4(H_PTR(0xA04), lbl_1_rodata_21E28);
            fn_1_2ED2D0(1, 0, 0);
        }
        bool findgood = true;
        if (H_S32(0x4C) > 0 && H_U32(0x7C) == 0) {
            void* hit = 0;
            u32 h50 = H_U32(0x50);
            if (retSet != 0) {
                for (void** q = (void**)((char*)retSet + 4); *q != 0; q++) {
                    if (F_U32(*q, 0x8) == h50) {
                        hit = *q;
                        break;
                    }
                }
            }
            if (hit == 0) {
                s32 isout = 0;
                s32 numpart = 0;
                f32 dist = 0.0f;
                void* r28n = fn_1_2BD98C(H_PTR(0x50), H_PTR(0xA18), &dist, 0, &isout, &numpart);
                S_S32(0xC8) += numpart;
                if (isout == 0) {
                    s32 dd = fn_1_2DA8F8(H_PTR(0x50));
                    fn_1_2BB1B4(H_PTR(0xA04), lbl_1_rodata_21EB4, dd);
                    fn_1_2ED2D0(1, 0, 0);
                }
                if (fn_1_2E6258(H_PTR(0x50), r28n, 0) == 0) findgood = false;
            }
        }
        if (findgood) fn_1_2DFF60(H_PTR(0xA18), 0);
    }
    fn_1_2E7638(&retSet);
    fn_1_2E7638(&set18);
}
