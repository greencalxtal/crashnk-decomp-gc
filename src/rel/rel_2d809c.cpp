// main_rel unit .text 0x2D809C-0x2D8E58
//
// qhull merge driver (qh_merge_degenredundant, qh_forcedmerges and the ridge /
// vertex-set bookkeeping around them). Equivalent C: the qhull structures are
// not transferred, so fields are read at their retail offsets (facet: 0x10
// replace, 0x1C next, 0x20 neighbors, 0x24 ridges, 0x28 vertices, 0x34 visitid,
// 0x38 id, 0x3D/0x3E/0x3F flags; merge record: 0x4 facet1, 0x8 facet2, 0xC type;
// set: s32 maxsize then NULL-terminated pointers). Globals: lbl_1_bss_673E0 (A),
// lbl_1_bss_67F78 (B), lbl_1_bss_67F10 (C).

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

#define NULL 0
#define FLD(T, p, off) (*(T*)((char*)(p) + (off)))
#define BSS_A ((void*)lbl_1_bss_673E0)
#define BSS_B ((void*)lbl_1_bss_67F78)
#define BSS_C ((void*)lbl_1_bss_67F10)

static inline void** elems(void* set) { return (void**)((char*)set + 4); }

extern "C" {
extern char lbl_1_bss_673E0[];
extern char lbl_1_bss_67F10[];
extern char lbl_1_bss_67F78[];

void fn_1_2BB1B4(void* ctx, const char* fmt, ...);
f32 fn_1_2BCD1C(void* a, void* b, void* c, void* d);
void fn_1_2D4A70(void* p, s32 n);
s32 fn_1_2D4F90(void* a, void* b);
void fn_1_2D6608(void* a, void* b, void* c, void* d, s32 e);
void* fn_1_2D9064(void* f, f32* a, s32* b, s32* c);
void fn_1_2D9C5C(void* a, void* b, s32 kind, s32 flag);
void fn_1_2DA868(void* f, s32 id);
void* fn_1_2DA9B0(void);
void fn_1_2DD95C(void* f, void* list);
void fn_1_2E5868(s32 kind, void* a, void* b);
void fn_1_2E6EA4(u32 set, void* g);
u32 fn_1_2E7190(void);
void fn_1_2E7638(u32* p);
void* fn_1_2E7AEC(s32 n, void* g);
s32 fn_1_2E7D68(void* set);
void* fn_1_2E8110(void* set, s32 n, s32 k, s32 f);
s32 fn_1_2E894C(void* set, void* f);
void* fn_1_2E9004(void* list);
u32 fn_1_2E9074(void* set, void* f);
void fn_1_2E99B4(void* set, void* elem, ...);
void fn_8007B464(void* base, s32 count, s32 size, ...);
void fn_1_2D8588(void* f);
void fn_1_2D9998(void);
void fn_1_2D99B0(void);
extern const char lbl_1_rodata_21110[];
extern const char lbl_1_rodata_2116C[];
}

// Tail of the merge loop: f1's set is exhausted, so if it still has fewer
// than G1.1F8 entries it is queued with kind 6.
static void merge_tail(void* f1) {
    if (fn_1_2E7D68(FLD(void*, f1, 0x28)) < FLD(s32, BSS_A, 0x1F8)) {
        fn_1_2D9C5C(f1, f1, 6, 0);
    }
}

extern "C" s32 fn_1_2D809C(void) {
    s32 count = 0;
    for (;;) {
        void* m = fn_1_2E9004(FLD(void*, BSS_A, 0xAD8));
        if (m == NULL) {
            break;
        }
        void* f1 = FLD(void*, m, 4);
        void* f2 = FLD(void*, m, 8);
        s32 type = FLD(s32, m, 0xC);
        fn_1_2D4A70(m, 0x10);
        if (FLD(u8, f1, 0x3D) & 0x10) {
            continue;
        }
        FLD(u8, f1, 0x3F) = (u8)(FLD(u8, f1, 0x3F) & ~2);
        FLD(u8, f1, 0x3F) = (u8)(FLD(u8, f1, 0x3F) & ~1);
        if (FLD(s32, BSS_A, 0x1C4) - 1 == FLD(s32, BSS_B, 0x30C)) {
            FLD(s32, BSS_A, 0x58) = FLD(s32, BSS_A, 0x1B4);
            FLD(s32, BSS_C, 0x38) = FLD(s32, BSS_A, 0x1B4);
        }
        if (type == 7) {
            FLD(s32, BSS_B, 0x218) += 1;
            // Walk f2's replace chain to the live facet; every flagged link
            // must have a replacement (qhull error message kept verbatim).
            void* f = f2;
            while (FLD(u8, f, 0x3D) & 0x10) {
                if (FLD(void*, f, 0x10) == NULL) {
                    fn_1_2BB1B4(FLD(void*, BSS_A, 0xA04),
                                lbl_1_rodata_21110,
                                FLD(s32, f1, 0x38), FLD(s32, f, 0x38));
                    fn_1_2E5868(5, f1, f);
                }
                f = FLD(void*, f, 0x10);
            }
            if (f1 == f) {
                void* s = FLD(void*, f1, 0x28);
                if (s == NULL) {
                    merge_tail(f1);
                    continue;
                }
                void** e = elems(s);
                for (;;) {
                    void* el = *e;
                    ++e;
                    if (el == NULL) {
                        merge_tail(f1);
                        break;
                    }
                    FLD(s32, BSS_A, 0xAC8) += 1;
                    s32 counter = FLD(s32, BSS_A, 0xAC8);
                    void* ne = FLD(void*, el, 0x20);
                    if (ne != NULL) {
                        for (void** p = elems(ne); *p != NULL; ++p) {
                            FLD(s32, *p, 0x10) = counter;
                        }
                    }
                    // r7: first neighbour of f1 not stamped with this counter.
                    void* r7 = NULL;
                    void* nb = FLD(void*, f1, 0x20);
                    if (nb != NULL) {
                        for (void** p = elems(nb);;) {
                            r7 = *p;
                            ++p;
                            if (r7 == NULL || FLD(s32, r7, 0x10) != counter) {
                                break;
                            }
                        }
                    }
                    if (r7 == NULL) {
                        // el is still the r4 of the loop above.
                        fn_1_2D9C5C(f1, el, 7, 0);
                        break;
                    }
                }
            } else {
                fn_1_2D6608(f1, f, NULL, NULL, 0);
                count += 1;
            }
        } else {
            s32 n = fn_1_2E7D68(FLD(void*, f1, 0x28));
            if (n == 0) {
                s32 id = FLD(s32, BSS_B, 0xAC);
                FLD(s32, BSS_B, 0xAC) = id + 1;
                fn_1_2DA868(f1, id);
                fn_1_2DD95C(f1, (char*)BSS_A + 0xA28);
                FLD(s32, BSS_A, 0xA2C) += 1;
                FLD(u8, f1, 0x3D) = (u8)(FLD(u8, f1, 0x3D) | 0x10);
                FLD(void*, f1, 0x10) = NULL;
                void* nb = FLD(void*, f1, 0x20);
                if (nb != NULL) {
                    for (void** p = elems(nb); *p != NULL; ++p) {
                        void* el = *p;
                        fn_1_2E9074(FLD(void*, el, 0xC), f1);
                        if (FLD(u32, FLD(void*, el, 0xC), 4) == 0) {
                            s32 c = FLD(s32, BSS_B, 0xA8);
                            FLD(s32, BSS_B, 0xA8) = c + 1;
                            FLD(u8, el, 0x17) = (u8)(FLD(u8, el, 0x17) | 0x10);
                            fn_1_2E99B4((char*)BSS_A + 0xAE4, el, c);
                        }
                    }
                }
                count += 1;
            } else if (n < FLD(s32, BSS_A, 0x1F8)) {
                f32 sp10;
                s32 spC;
                s32 sp8;
                void* other = fn_1_2D9064(f1, &sp10, &spC, &sp8);
                fn_1_2D6608(f1, other, &spC, &sp8, 0);
                count += 1;
                if (FLD(u32, BSS_A, 0x154) != 0) {
                    FLD(s32, BSS_B, 0x9C) += 1;
                    FLD(f32, BSS_B, 0xA4) = FLD(f32, BSS_B, 0xA4) + sp10;
                    if (FLD(f32, BSS_B, 0xA0) < sp10) {
                        FLD(f32, BSS_B, 0xA0) = sp10;
                    }
                }
            }
        }
    }
    return count;
}

extern "C" void fn_1_2D83FC(void* arg0) {
    s32 changed = 0;
    if (arg0 != NULL) {
        for (void* r31 = arg0; r31 != NULL && FLD(void*, r31, 0x1C) != NULL;
             r31 = FLD(void*, r31, 0x1C)) {
            if (!((FLD(u8, r31, 0x3E) >> 2) & 1)) {
                continue;
            }
            void* s = FLD(void*, r31, 0x28);
            if (s == NULL) {
                continue;
            }
            for (void** p = elems(s); *p != NULL; ++p) {
                void* r30 = *p;
                if (r30 == (void*)2) {
                    FLD(u8, r31, 0x3E) = (u8)(FLD(u8, r31, 0x3E) | 2);
                } else if (((FLD(u8, r30, 0x3E) >> 2) & 1) &&
                           fn_1_2E894C(FLD(void*, r30, 0x28), r31) == 0) {
                    fn_1_2D9C5C(r31, r30, 5, 0);
                    changed += 1;
                    FLD(u8, r31, 0x3E) = (u8)(FLD(u8, r31, 0x3E) | 1);
                    FLD(u8, r31, 0x3E) = (u8)(FLD(u8, r31, 0x3E) | 2);
                }
            }
        }
    }
    if (changed != 0) {
        if (arg0 != NULL) {
            for (void* r31 = arg0; r31 != NULL && FLD(void*, r31, 0x1C) != NULL;
                 r31 = FLD(void*, r31, 0x1C)) {
                u8 fl = FLD(u8, r31, 0x3E);
                if (((fl >> 1) & 1) && !(fl & 1)) {
                    fn_1_2D8588(r31);
                }
            }
        }
        void* list = FLD(void*, BSS_A, 0xAD4);
        if (list != NULL) {
            for (void** p = elems(list); *p != NULL; ++p) {
                void* r28 = *p;
                if (FLD(s32, r28, 0xC) == 5) {
                    fn_1_2E99B4((char*)FLD(void*, r28, 8) + 0x28, FLD(void*, r28, 4));
                    fn_1_2D8588(FLD(void*, r28, 4));
                }
            }
        }
    }
}

// Rebuilds the ridges of facet r30 against each of its neighbours.
extern "C" void fn_1_2D8588(void* r30) {
    s32 sawTwo = 0;
    u8 fl = FLD(u8, r30, 0x3D);
    if (!((fl >> 2) & 1)) {
        return;
    }
    FLD(u8, r30, 0x3D) = (u8)(fl & ~4);
    void* s = FLD(void*, r30, 0x28);
    if (s != NULL) {
        for (void** p = elems(s); *p != NULL; ++p) {
            void* el = *p;
            if (el == (void*)2) {
                sawTwo = 1;
            } else {
                FLD(u8, el, 0x3D) = (u8)(FLD(u8, el, 0x3D) & ~2);
            }
        }
    }
    void* rs = FLD(void*, r30, 0x24);
    if (rs != NULL) {
        for (void** p = elems(rs); *p != NULL; ++p) {
            void* rr = *p;
            void* other = FLD(void*, rr, 4);
            if (other == r30) {
                other = FLD(void*, rr, 8);
            }
            FLD(u8, other, 0x3D) = (u8)(FLD(u8, other, 0x3D) | 2);
        }
    }
    void* s2 = FLD(void*, r30, 0x28);
    if (s2 != NULL) {
        s32 n = fn_1_2E7D68(s2);
        for (s32 k = 0; k < n; ++k) {
            void* v = elems(s2)[k];
            if (v != (void*)2 && !((FLD(u8, v, 0x3D) >> 1) & 1)) {
                void* r25 = fn_1_2DA9B0();
                FLD(void*, r25, 0) = fn_1_2E8110(FLD(void*, r30, 0x20), FLD(s32, BSS_A, 0x1F8), k, 0);
                s32 bit3 = (FLD(u8, r30, 0x3D) >> 3) & 1;
                if ((bit3 ^ (k & 1)) != 0) {
                    FLD(void*, r25, 4) = r30;
                    FLD(void*, r25, 8) = v;
                } else {
                    FLD(void*, r25, 4) = v;
                    FLD(void*, r25, 8) = r30;
                }
                fn_1_2E99B4((char*)r30 + 0x24, r25);
                fn_1_2E99B4((char*)v + 0x24, r25);
            }
        }
    }
    if (sawTwo != 0) {
        while (fn_1_2E9074(FLD(void*, r30, 0x28), (void*)2) != 0) {
        }
    }
}

extern "C" void fn_1_2D8728(void* arg0) {
    FLD(s32, BSS_A, 0xAC4) += 1;
    if (arg0 != NULL) {
        for (void* r31 = arg0; r31 != NULL && FLD(void*, r31, 0x1C) != NULL;
             r31 = FLD(void*, r31, 0x1C)) {
            FLD(s32, r31, 0x34) = FLD(s32, BSS_A, 0xAC4);
            FLD(u8, r31, 0x3F) = (u8)(FLD(u8, r31, 0x3F) | 0x10);
            void* s = FLD(void*, r31, 0x28);
            if (s != NULL) {
                for (void** p = elems(s); *p != NULL; ++p) {
                    void* r29 = *p;
                    if (FLD(s32, r29, 0x34) != FLD(s32, BSS_A, 0xAC4) &&
                        fn_1_2D4F90(r31, r29) != 0) {
                        void* rs = FLD(void*, r29, 0x24);
                        if (rs != NULL) {
                            for (void** q = elems(rs); *q != NULL; ++q) {
                                void* rr = *q;
                                void* other = FLD(void*, rr, 4);
                                if (other == r29) {
                                    other = FLD(void*, rr, 8);
                                }
                                if (r31 == other) {
                                    FLD(u8, rr, 0xF) = (u8)(FLD(u8, rr, 0xF) | 0x20);
                                    break;
                                }
                            }
                        }
                    }
                }
            }
            void* ridges = FLD(void*, r31, 0x24);
            if (ridges != NULL) {
                for (void** p = elems(ridges); *p != NULL; ++p) {
                    FLD(u8, *p, 0xF) = (u8)(FLD(u8, *p, 0xF) | 0x40);
                }
            }
        }
    }
    s32 n = fn_1_2E7D68(FLD(void*, BSS_A, 0xAD4));
    if (FLD(u32, BSS_A, 0x4) != 0) {
        fn_8007B464((char*)FLD(void*, BSS_A, 0xAD4) + 4, n, 4, reinterpret_cast<void*>(&fn_1_2D99B0));
    } else {
        fn_8007B464((char*)FLD(void*, BSS_A, 0xAD4) + 4, n, 4, reinterpret_cast<void*>(&fn_1_2D9998));
    }
    if (FLD(u32, BSS_A, 0xAAC) != 0) {
        FLD(s32, BSS_B, 0x1E4) += n;
        return;
    }
    FLD(s32, BSS_B, 0x1DC) += n;
    if (FLD(s32, BSS_B, 0x1E0) < n) {
        FLD(s32, BSS_B, 0x1E0) = n;
    }
}

extern "C" void fn_1_2D893C(void* arg0) {
    fn_1_2E7D68(FLD(void*, BSS_A, 0xAD4));
    FLD(s32, BSS_A, 0xAC4) += 1;
    if (arg0 != NULL) {
        for (void* r29 = arg0; r29 != NULL && FLD(void*, r29, 0x1C) != NULL;
             r29 = FLD(void*, r29, 0x1C)) {
            if ((FLD(u8, r29, 0x3F) >> 4) & 1) {
                continue;
            }
            FLD(s32, r29, 0x34) = FLD(s32, BSS_A, 0xAC4);
            FLD(u8, r29, 0x3F) = (u8)(FLD(u8, r29, 0x3F) | 0x10);
            void* s = FLD(void*, r29, 0x28);
            if (s != NULL) {
                for (void** p = elems(s); *p != NULL; ++p) {
                    void* el = *p;
                    FLD(u8, el, 0x3D) = (u8)(FLD(u8, el, 0x3D) & ~2);
                }
            }
            void* rs = FLD(void*, r29, 0x24);
            if (rs != NULL) {
                for (void** p = elems(rs); *p != NULL; ++p) {
                    void* rr = *p;
                    u8 rf = FLD(u8, rr, 0xF);
                    if (((rf >> 6) & 1) && !((rf >> 5) & 1)) {
                        continue;
                    }
                    void* other = FLD(void*, rr, 4);
                    if (other == r29) {
                        other = FLD(void*, rr, 8);
                    }
                    if ((FLD(u8, other, 0x3D) >> 1) & 1) {
                        FLD(u8, rr, 0xF) = (u8)(FLD(u8, rr, 0xF) | 0x40);
                        FLD(u8, rr, 0xF) = (u8)(FLD(u8, rr, 0xF) & ~0x20);
                    } else if (FLD(s32, other, 0x34) != FLD(s32, BSS_A, 0xAC4)) {
                        FLD(u8, rr, 0xF) = (u8)(FLD(u8, rr, 0xF) | 0x40);
                        FLD(u8, rr, 0xF) = (u8)(FLD(u8, rr, 0xF) & ~0x20);
                        FLD(u8, other, 0x3D) = (u8)(FLD(u8, other, 0x3D) | 2);
                        if (fn_1_2D4F90(r29, other) != 0) {
                            FLD(u8, rr, 0xF) = (u8)(FLD(u8, rr, 0xF) | 0x20);
                        }
                    }
                }
            }
        }
    }
    s32 n = fn_1_2E7D68(FLD(void*, BSS_A, 0xAD4));
    if (FLD(u32, BSS_A, 0x4) != 0) {
        fn_8007B464((char*)FLD(void*, BSS_A, 0xAD4) + 4, n, 4, reinterpret_cast<void*>(&fn_1_2D99B0));
    } else {
        fn_8007B464((char*)FLD(void*, BSS_A, 0xAD4) + 4, n, 4, reinterpret_cast<void*>(&fn_1_2D9998));
    }
    if (FLD(u32, BSS_A, 0xAAC) != 0) {
        FLD(s32, BSS_B, 0x1F8) += n;
        return;
    }
    FLD(s32, BSS_B, 0x1F0) += n;
    if (FLD(s32, BSS_B, 0x1F4) < n) {
        FLD(s32, BSS_B, 0x1F4) = n;
    }
}

extern "C" void fn_1_2D8B8C(s32* arg0) {
    s32 changed = 0;
    if (FLD(s32, BSS_A, 0x1C4) - 1 == FLD(s32, BSS_B, 0x30C)) {
        FLD(s32, BSS_A, 0x58) = FLD(s32, BSS_A, 0x1B4);
        FLD(s32, BSS_C, 0x38) = FLD(s32, BSS_A, 0x1B4);
    }
    u32 list0 = fn_1_2E7190();
    // r4 is the @ha half of &BSS_A in retail at this call; passing the full
    // address here is an equivalence choice.
    FLD(void*, BSS_A, 0xAD4) = fn_1_2E7AEC(FLD(s32, BSS_A, 0xA14), (void*)BSS_A);
    fn_1_2E6EA4(list0, (void*)BSS_A);
    if (list0 != 0U) {
        for (void** e = (void**)((char*)list0 + 4); *e != NULL; ++e) {
            void* r23 = *e;
            if (FLD(s32, r23, 0xC) != 5) {
                continue;
            }
            void* r25 = FLD(void*, r23, 4);
            void* r24 = FLD(void*, r23, 8);
            while (FLD(u8, r25, 0x3D) & 0x10) {
                r25 = FLD(void*, r25, 0x10);
            }
            while (FLD(u8, r24, 0x3D) & 0x10) {
                r24 = FLD(void*, r24, 0x10);
            }
            if (r25 == r24) {
                continue;
            }
            if (fn_1_2E894C(FLD(void*, r24, 0x28), r25) == 0) {
                fn_1_2BB1B4(FLD(void*, BSS_A, 0xA04),
                            lbl_1_rodata_2116C,
                            FLD(s32, FLD(void*, r23, 4), 0x38), FLD(s32, FLD(void*, r23, 8), 0x38),
                            FLD(s32, r25, 0x38), FLD(s32, r24, 0x38));
                fn_1_2E5868(5, r25, r24);
            }
            if (FLD(s32, BSS_A, 0x1C4) - 1 == FLD(s32, BSS_B, 0x30C)) {
                FLD(s32, BSS_A, 0x58) = FLD(s32, BSS_A, 0x1B4);
                FLD(s32, BSS_C, 0x38) = FLD(s32, BSS_A, 0x1B4);
            }
            f32 sp18, sp14, sp10, spC;
            f32 f31 = fn_1_2BCD1C(r25, r24, &sp18, &sp10);
            f32 f30 = fn_1_2BCD1C(r24, r25, &sp14, &spC);
            if (f31 < f30) {
                fn_1_2D6608(r25, r24, &sp18, &sp10, 0);
            } else {
                fn_1_2D6608(r24, r25, &sp14, &spC, 0);
                f31 = f30;
                r25 = r24;
            }
            if ((FLD(u8, r25, 0x3E) >> 7) & 1) {
                FLD(s32, BSS_B, 0x1D4) += 1;
            } else {
                changed += 1;
            }
            if (FLD(u32, BSS_A, 0x154) != 0) {
                FLD(s32, BSS_B, 0x11C) += 1;
                FLD(f32, BSS_B, 0x124) = FLD(f32, BSS_B, 0x124) + f31;
                if (FLD(f32, BSS_B, 0x120) < f31) {
                    FLD(f32, BSS_B, 0x120) = f31;
                }
            }
        }
    }
    if (list0 != 0U) {
        for (void** e = (void**)((char*)list0 + 4); *e != NULL; ++e) {
            void* r4 = *e;
            if (FLD(s32, r4, 0xC) == 5) {
                fn_1_2D4A70(r4, 0x10);
            } else {
                fn_1_2E99B4((char*)BSS_A + 0xAD4, r4);
            }
        }
    }
    fn_1_2E7638(&list0);
    if (changed != 0) {
        *arg0 = 1;
    }
}
