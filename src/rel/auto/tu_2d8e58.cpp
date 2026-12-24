// REL unit .text 0x2D8E58..0x2DE64C (tu_2d8e58). Card functions only:
// 0x2DAA98, 0x2DABC8, 0x2DAC6C, 0x2DAF48, 0x2DB440, 0x2DB560, 0x2DB7E4.
//
// qhull (public source, qhull.org): qh_newfacet allocation, qh_matchvertices,
// the neighbour matching loop, qh_matchneighbor (hash table of facets keyed by
// the sum of vertex ids), qh_makenew_nonsimplicial, and the tolerance clamp.
// Global state: qhT at lbl_1_bss_673E0, qhstat at lbl_1_bss_67F78, qhmem at
// lbl_1_bss_67F10. Fields are read at their retail offsets.

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

extern char lbl_1_bss_673E0[];
extern char lbl_1_bss_67F78[];
extern char lbl_1_bss_67F10[];
extern f32 __float_max;

extern char lbl_1_rodata_2138C[];
extern char lbl_1_rodata_21390[];
extern char lbl_1_rodata_213DC[];
extern char lbl_1_rodata_213EC[];
extern char lbl_1_rodata_21410[];
extern char lbl_1_rodata_2146C[];
extern char lbl_1_rodata_21494[];
extern char lbl_1_rodata_21504[];
extern char lbl_1_rodata_21564[];

// qhT at lbl_1_bss_673E0.
#define H_S32(o) (*(s32*)(lbl_1_bss_673E0 + (o)))
#define H_U32(o) (*(u32*)(lbl_1_bss_673E0 + (o)))
#define H_F32(o) (*(f32*)(lbl_1_bss_673E0 + (o)))
#define H_PTR(o) (*(void**)(lbl_1_bss_673E0 + (o)))

// qhstat at lbl_1_bss_67F78.
#define S_S32(o) (*(s32*)(lbl_1_bss_67F78 + (o)))
#define S_F32(o) (*(f32*)(lbl_1_bss_67F78 + (o)))

// qhmem at lbl_1_bss_67F10: 0x18 freelists, 0x20 indextable (indexed by size).
#define M_PTR(o) (*(void**)(lbl_1_bss_67F10 + (o)))
#define M_S32(o) (*(s32*)(lbl_1_bss_67F10 + (o)))

// Field access on facet, vertex and set records.
#define F_PTR(p, o) (*(void**)((char*)(p) + (o)))
#define F_U8(p, o) (*(u8*)((char*)(p) + (o)))
#define F_S32(p, o) (*(s32*)((char*)(p) + (o)))
#define F_U32(p, o) (*(u32*)((char*)(p) + (o)))
#define F_F32(p, o) (*(f32*)((char*)(p) + (o)))

// setT: maxsize word, then element i at offset 4 + 4*i.
#define SE_PTR(s, i) (*(void**)((char*)(s) + 4 + (i) * 4))
#define SE_S32(s, i) (*(s32*)((char*)(s) + 4 + (i) * 4))

extern "C" {
void* memset(void*, int, unsigned long);
void fn_1_2BB1B4(void* ctx, const char* fmt, ...);
void fn_1_2BB9E8(void* f);
void fn_1_2BE5E0(f32* point, void* facet, f32* dist);
void fn_1_2D4A70(void* p, s32 n);
void* fn_1_2D4B38(s32 size);
void fn_1_2E4294(const char* msg);
void fn_1_2E5868(s32 kind, void* a, void* b);
s32 fn_1_2E7D68(void* set);
void* fn_1_2E84CC(s32 n);
void fn_1_2E89E4(void* set);
u32 fn_1_2E9074(void* set, void* f);
void fn_1_2E99B4(void* set, void* elem, ...);
void fn_1_2E9688(void* setp, void* elem);
void fn_1_2E7ECC(void* set, void* a, void* b);
s32 fn_1_2E88E4(void* set, void* f);
void fn_1_2E3554(void* f, void* table, s32 hs, s32 idx);
void fn_1_2E0FC4(void* facets);
void fn_1_2ED2C8(void* a, s32 b, s32 c);
void fn_1_2ED2D0(s32 code, void* a, void* b);
void fn_1_2DD768(void* ferr);
void fn_1_2DDD5C(s32 n);
void fn_1_2DE260(void* f, s32 idx, s32 n, s32* flag);
void* fn_1_2DBCAC(void* f, void* v, s32* c, s32* d, s32 e);
void* fn_1_2DB88C(void* nf, s32 bit, void* f);
void fn_1_2DAF48(void* f, s32 skip, s32 hashsize, s32* hashcount);
s32 fn_1_2DABC8(s32 firstindex, void* A, s32 skipA, void* B, s32* skipB, s32* same);
}

// qh_newfacet: takes a facet from the qhmem freelist for size 0x40 (or
// allocates one), clears it and fills in the defaults.
extern "C" void* fn_1_2DAA98(void) {
    void** freelists = (void**)M_PTR(0x18);
    s32 idx = *(s32*)((char*)M_PTR(0x20) + 0x100);  // indextable[0x40]
    void* f = freelists[idx];
    if (f == 0) {
        f = fn_1_2D4B38(0x40);
    } else {
        M_S32(0x3C) += 1;
        freelists[idx] = *(void**)f;
    }
    memset(f, 0, 0x40);
    if (H_U32(0xA5C) == H_U32(0xA30)) H_PTR(0xA34) = f;
    s32 id = H_S32(0xA5C);
    H_S32(0xA5C) = id + 1;
    F_S32(f, 0x38) = id;
    F_PTR(f, 0x28) = fn_1_2E84CC(H_S32(0x1F8));
    F_F32(f, 0x0) = *(f32*)lbl_1_rodata_2138C;
    if (H_S32(0x3C) != 0 && H_S32(0x8) != 0) {
        F_F32(f, 0x4) = H_F32(0xC);
    } else {
        F_F32(f, 0x4) = H_F32(0x640);
    }
    F_U8(f, 0x3D) |= 0x04;
    F_U8(f, 0x3E) |= 0x10;
    F_U8(f, 0x3D) |= 0x20;
    return f;
}

// qh_matchvertices: walks the vertex sets of two facets from firstindex up to
// skipA, allowing one unmatched element of B (its position goes to *skipB).
// Returns 0 on a second mismatch, else 1 with *skipB and *same set.
extern "C" s32 fn_1_2DABC8(s32 firstindex, void* A, s32 skipA, void* B, s32* skipB, s32* same) {
    char* r10 = (char*)A + 4 + firstindex * 4;
    char* r9 = (char*)B + 4 + firstindex * 4;
    char* r11 = 0;
    char* end = (char*)A + 4 + skipA * 4;
    for (;;) {
        if (r10 != end) {
            void* v = *(void**)r10;
            for (;;) {
                void* w = *(void**)r9;
                r9 += 4;
                if (v == w) break;
                if (r11 != 0) return 0;
                r11 = r9;
            }
        }
        r10 += 4;
        if (*(void**)r10 == 0) break;
    }
    if (r11 == 0) r11 = r9 + 4;
    s32 d = ((s32)(r11 - ((char*)B + 8))) >> 2;
    *skipB = d;
    *same = ((skipA ^ d) & 1) == 0;
    return 1;
}

// qh_makenewfacets helper: bumps the neighbour set of every facet except the
// last, then matches the new facets' ridges (qh_matchneighbor).
extern "C" void fn_1_2DAC6C(void) {
    s32 flag = 0;
    s32 dim = H_S32(0x1F8);
    s32 count = 0;
    for (void* f = H_PTR(0xA24); f != 0 && F_PTR(f, 0x1C) != 0; f = F_PTR(f, 0x1C)) {
        void* set = F_PTR(f, 0x28);
        count++;
        s32 maxsize = *(s32*)set;
        *(s32*)((char*)set + maxsize * 4 + 4) = dim + 1;
        memset((char*)set + 8, 0, dim * 4);
    }
    fn_1_2DDD5C(count * (dim - 1));
    void** setp = (void**)(lbl_1_bss_673E0 + 0xADC);
    count = fn_1_2E7D68(*setp);

    for (void* g = H_PTR(0xA24); g != 0 && F_PTR(g, 0x1C) != 0; g = F_PTR(g, 0x1C)) {
        for (s32 k = 1; k < H_S32(0x1F8); k++) fn_1_2DAF48(g, k, count, &flag);
    }

    if (flag != 0) {
        for (void* g = H_PTR(0xA24); g != 0 && F_PTR(g, 0x1C) != 0; g = F_PTR(g, 0x1C)) {
            if (!(F_U8(g, 0x3E) & 0x04)) continue;
            void* set = F_PTR(g, 0x28);
            if (set == 0) continue;
            u32 r25 = (u32)SE_S32(set, 0);
            s32 r24 = 0;
            s32 r28 = 0;
            s32 r27 = fn_1_2E7D68(set);
            while (r24 < r27) {
                if (r25 == 1) fn_1_2DE260(g, r24, count, &flag);
                r25 = F_U32(set, r28 + 8);
                r24++;
                r28 += 4;
            }
        }
        fn_1_2BB1B4(H_PTR(0xA04), lbl_1_rodata_21390);
        fn_1_2DD768(H_PTR(0xA04));
        fn_1_2ED2D0(5, 0, 0);
    }

    fn_1_2E89E4(setp);
    if (H_U32(0xAC) != 0 || H_U32(0x74) != 0) {
        if (H_S32(0x58) >= 4) fn_1_2ED2C8(H_PTR(0xA24), 0, 1);
        for (void* g = H_PTR(0xA24); g != 0 && F_PTR(g, 0x1C) != 0; g = F_PTR(g, 0x1C)) {
            if (F_PTR(g, 0x0C) == 0 || (F_U8(g, 0x3E) & 0x80)) continue;
            S_S32(0xC0) += 1;
            f32 dist = 0.0f;
            fn_1_2BE5E0((f32*)H_PTR(0xA08), g, &dist);
            if (dist > -H_F32(0x640)) {
                F_U8(g, 0x3E) |= 0x80;
                S_S32(0x13C) += 1;
                fn_1_2E4294(lbl_1_rodata_213DC);
            }
        }
    } else {
        if (H_S32(0x3C) != 0) fn_1_2E0FC4(H_PTR(0xA24));
    }
}

// qh_matchneighbor: matches facet f's neighbour across ridge skip with a facet
// already in the hash table, keyed by the sum of the other vertex ids.
extern "C" void fn_1_2DAF48(void* f, s32 skip, s32 hashsize, s32* hashcount) {
    s32 foundSelf = 0;
    s32 dim = H_S32(0x1F8);
    char* V = (char*)F_PTR(f, 0x20) + 4;
    u32 sk = *(u32*)(V + skip * 4);
    u32* e1 = (u32*)(V + 4);
    s32 n = dim - 1;
    u32 h = 0;
    switch (n) {
    case 1: h = e1[0] - sk; break;
    case 2: h = e1[0] + e1[1] - sk; break;
    case 3: h = e1[0] + e1[1] + e1[2] - sk; break;
    case 4: h = e1[0] + e1[1] + e1[2] + e1[3] - sk; break;
    case 5: h = e1[0] + e1[1] + e1[2] + e1[3] + e1[4] - sk; break;
    case 6: h = e1[0] + e1[1] + e1[2] + e1[3] + e1[4] + e1[5] - sk; break;
    default: {
        // Rotate-and-xor hash over the elements other than the skipped one.
        u32 r7 = 3;
        u32* p = e1;
        for (;;) {
            u32 r9 = *p;
            p++;
            if (sk != r9) {
                u32 r5 = (32 - r7) >= 32 ? 0 : (r9 >> (32 - r7));
                u32 r6 = (r7 >= 32) ? 0 : (r9 << r7);
                r7 += 3;
                h ^= r6 + r5;
                if (r7 >= 0x20) r7 -= 0x20;
            }
            if (*p == 0) break;
        }
        break;
    }
    }
    u32 hs = (u32)hashsize;
    u32 h0 = (hs != 0) ? (h % hs) : 0;   // hash index, kept for fn_1_2E3554
    u32 idx = h0;
    S_S32(0x180) += 1;
    void* table = H_PTR(0xADC);
    for (;;) {
        // Probe the hash table at idx.
        void* slot = *(void**)((char*)table + 4 + idx * 4);
        if (slot == 0) {
            if (foundSelf == 0) *(void**)((char*)table + 4 + idx * 4) = f;
            *hashcount += 1;
            return;
        }
        if (slot != f) {
            S_S32(0x18C) += 1;
            s32 skipB = 0;
            s32 same = 0;
            if (fn_1_2DABC8(1, F_PTR(f, 0x20), skip, F_PTR(slot, 0x20), &skipB, &same) != 0) {
                s32 r10 = skipB;
                s32 r24 = same;
                u32 vNew = (u32)SE_S32(F_PTR(f, 0x20), skip);
                u32 vSlot = (u32)SE_S32(F_PTR(slot, 0x20), r10);
                if (vNew == vSlot) {
                    fn_1_2E4294(lbl_1_rodata_213EC);
                    fn_1_2BB1B4(H_PTR(0xA04), lbl_1_rodata_21410, F_S32(slot, 0x38), F_S32(f, 0x38));
                    fn_1_2E5868(3, slot, f);
                }
                // Toporient bits of f and slot must agree with "same", and the
                // slot's neighbour at r10 must still be empty: then link them.
                s32 xorbit = ((F_U8(f, 0x3D) >> 3) & 1) ^ ((F_U8(slot, 0x3D) >> 3) & 1);
                void* nbSlot = F_PTR(slot, 0x28);
                void* nb = SE_PTR(nbSlot, r10);
                if (r24 == xorbit && nb == 0) {
                    SE_PTR(nbSlot, r10) = f;
                    SE_PTR(F_PTR(f, 0x28), skip) = slot;
                    *hashcount -= 1;
                    return;
                }
                // Duplicate neighbour: report it unless the table is not in use.
                if (H_U32(0xAC) == 0 && H_U32(0x74) == 0) {
                    fn_1_2E4294(lbl_1_rodata_2146C);
                    s32 nbId = (nb != 0) ? F_S32(nb, 0x38) : -1;
                    fn_1_2BB1B4(H_PTR(0xA04), lbl_1_rodata_21494, F_S32(slot, 0x38), F_S32(f, 0x38), nbId);
                    fn_1_2E5868(3, slot, f);
                }
                // L2D4: mark f's ridge, re-hash f and slot.
                SE_S32(F_PTR(f, 0x28), skip) = 1;
                F_U8(f, 0x3E) |= 0x04;
                if (F_PTR(f, 0x0C) == 0) fn_1_2BB9E8(f);
                fn_1_2E3554(f, H_PTR(0xADC), hashsize, (s32)h0);
                *hashcount += 1;
                if (F_PTR(slot, 0x0C) == 0) fn_1_2BB9E8(slot);
                if (nb == (void*)1) return;
                SE_S32(F_PTR(slot, 0x28), r10) = 1;
                F_U8(slot, 0x3E) |= 0x04;
                if (F_PTR(slot, 0x0C) == 0) fn_1_2BB9E8(slot);
                if (nb == 0) return;
                s32 ix = fn_1_2E88E4(F_PTR(nb, 0x28), slot);
                SE_S32(F_PTR(nb, 0x28), ix) = 1;
                F_U8(nb, 0x3E) |= 0x04;
                if (F_PTR(nb, 0x0C) == 0) fn_1_2BB9E8(nb);
                fn_1_2E3554(nb, H_PTR(0xADC), hashsize, (s32)h0);
                *hashcount += 2;
                return;
            }
        } else {
            foundSelf = 1;
        }
        // Next slot, wrapping at hashsize.
        idx += 1;
        if (idx >= hs) idx = 0;
    }
}

// qh_makenew_nonsimplicial: for each facet of the visible list with a ridge
// (facet f's neighbour set), builds the new facet and links its neighbours.
extern "C" void* fn_1_2DB440(void* f, void* v, s32* counter) {
    void* ret = 0;
    void* set = F_PTR(f, 0x28);
    if (set == 0) return 0;
    char* p = (char*)set + 4;
    for (;;) {
        void* r30 = *(void**)p;
        p += 4;
        if (r30 == 0) break;
        u8 b = F_U8(r30, 0x3D);
        if (b & 0x02) continue;
        if (b & 0x10) continue;
        s32 c = 0;
        s32 d = 0;
        void* nf = fn_1_2DBCAC(r30, f, &c, &d, 1);
        F_PTR(nf, 0x4) = v;
        s32 bit = (F_U8(r30, 0x3D) & 0x08) ? (c & 1) : ((c & 1) ^ 1);
        ret = fn_1_2DB88C(nf, bit, r30);
        *counter += 1;
        if (F_U8(r30, 0x3F) & 0x80) {
            if (H_U32(0xAC) != 0 || H_U32(0x74) != 0) {
                F_PTR(ret, 0x10) = ret;
                F_U8(ret, 0x3F) |= 0x40;
            }
        }
        if (H_S32(0x9C) == 0) {
            *(void**)((char*)F_PTR(r30, 0x28) + c * 4 + 4) = ret;
        }
    }
    return ret;
}

// Vertex ridge walk (qh_makenew_nonsimplicial over the ridge pairs of f22):
// frees pair sets that were already visited, creates new facets for the rest.
extern "C" void* fn_1_2DB560(void* f22, void* v23, s32* counter24) {
    void* ret = 0;
    void* set = F_PTR(f22, 0x24);
    if (set != 0) {
        char* p = (char*)set + 4;
        for (;;) {
            void* r28 = *(void**)p;
            p += 4;
            if (r28 == 0) break;
            void* a = F_PTR(r28, 0x4);
            void* r29 = (a == f22) ? F_PTR(r28, 0x8) : a;
            if (F_U8(r29, 0x3D) & 0x10) {
                // Already-visited ridge: return its set to the freelist.
                if (H_S32(0x9C) == 0 && F_U32(r29, 0x34) == H_U32(0xAC4)) {
                    fn_1_2E89E4(r28);
                    if (r28 != 0) {
                        M_S32(0x4C) += 1;
                        s32 idx = *(s32*)((char*)M_PTR(0x20) + 0x40);  // indextable[0x10]
                        void** fl = (void**)M_PTR(0x18);
                        *(void**)r28 = fl[idx];
                        fl[idx] = r28;
                    }
                }
            } else {
                // L620: a new facet for the ridge r28.
                s32 r25 = (a == f22) ? 1 : 0;
                void* local8 = fn_1_2E84CC(H_S32(0x1F8));
                fn_1_2E99B4(&local8, v23);
                fn_1_2E9688(&local8, *(void**)r28);
                void* nf = fn_1_2DB88C(local8, r25, r29);
                ret = nf;
                *counter24 += 1;
                if (F_U8(r29, 0x3F) & 0x80) {
                    F_U8(nf, 0x3F) |= 0x40;
                    if (!(F_U8(r29, 0x3D) & 0x02)) {
                        F_PTR(nf, 0x10) = nf;
                        F_PTR(r29, 0x10) = nf;
                    } else {
                        void* t = F_PTR(r29, 0x10);
                        F_PTR(nf, 0x10) = F_PTR(t, 0x10);
                        F_PTR(t, 0x10) = nf;
                    }
                }
                if (H_S32(0x9C) != 0) {
                    if (!(F_U8(r29, 0x3D) & 0x04)) fn_1_2E99B4((char*)nf + 0x24, r28);
                } else {
                    u8 b = F_U8(r29, 0x3D);
                    if (b & 0x02) {
                        if (b & 0x04) {
                            fn_1_2BB1B4(H_PTR(0xA04), lbl_1_rodata_21504, F_S32(r29, 0x38), F_S32(f22, 0x38));
                            fn_1_2E5868(5, r29, f22);
                        }
                        fn_1_2E99B4((char*)r29 + 0x28, nf);
                    } else {
                        fn_1_2E7ECC(F_PTR(r29, 0x28), f22, nf);
                    }
                    if (F_U8(r29, 0x3D) & 0x04) {
                        fn_1_2E9074(F_PTR(r29, 0x24), r28);
                        fn_1_2E89E4(r28);
                        fn_1_2D4A70(r28, 0x10);
                    } else {
                        fn_1_2E99B4((char*)nf + 0x24, r28);
                        if (r25 != 0) F_PTR(r28, 0x4) = nf;
                        else F_PTR(r28, 0x8) = nf;
                    }
                }
            }
            F_U8(r29, 0x3D) |= 0x02;
        }
    }
    if (H_S32(0x9C) == 0 && set != 0) {
        F_S32(set, 0x4) = 0;
    }
    return ret;
}

// Walks the facet list and frees the facets flagged 0x40 (fn_1_2BB9E8), then
// clamps qh.0xa90 to the negated qhstat limit when the tolerance is exceeded.
extern "C" void fn_1_2DB7E4(void) {
    void* r31 = H_PTR(0xA24);
    while (r31 != 0 && F_PTR(r31, 0x1C) != 0) {
        if (!(F_U8(r31, 0x3F) & 0x40)) fn_1_2BB9E8(r31);
        r31 = F_PTR(r31, 0x1C);
    }
    f32 f1 = __float_max;
    f32 f0 = *(f32*)lbl_1_rodata_21564;
    f0 = f1 * f0;
    f32 f2 = H_F32(0xA80);
    if (!(f2 < f0)) return;
    f1 = H_F32(0xA90);
    f0 = -S_F32(0x234);
    if (!(f1 > f0)) return;
    H_F32(0xA90) = f0;
}
