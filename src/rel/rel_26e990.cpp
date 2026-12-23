// REL unit .text 0x26E990..0x26F630 (Havok physics, cold census):
// fn_1_26E990 copies a 3x4 matrix; fn_1_26E9F4 runs fn_1_26EA6C unless body a's
// virtual at +0x3C returns non-zero; fn_1_26EA6C is the body-pair contact sweep
// (MOPP sphere hits, or the triangle lists of b's shape) that builds each
// triangle's contact (fn_1_26F6FC/26F698/280FF4) and pushes the 0x80-byte record
// into the contact list; fn_1_26F550 records the pair (a, b) for the solver.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): the sweep keeps retail's three
// loops as one helper, the call graph and the argument order are the same;
// the register allocation and the frame layout differ.

typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

template <typename T> static inline T& A(void* p, u32 off) { return *(T*)((u8*)p + off); }

extern "C" {
void fn_1_236F64(void* object, void* field, s32 flags);
void fn_1_23A1C8(void* v, void* pos, u32 n, void* value);
void fn_1_2632EC(void* v, void* pos, u32 n, const void* value);
u8 fn_1_26B18C(void* w, void* a, void* b, void* contact);
void fn_1_26E7A4(void* self, void* pair, void* info);
void fn_1_267268(void* vec, s32 flag);
void fn_1_26F630(f32* out, void* body);
void fn_1_26F698(void* tri, f32* v0, f32* v1, f32* v2);
void fn_1_26F6FC(void* out, void* verts, void* tri);
void fn_1_26F81C(f32* out, void* p);
void fn_1_272F44(void* p, u32 obj, void* m, void* v, f32 r);
s32 fn_1_273344(s32 n);
void fn_1_274AA0(void* list, void* pos, u32 n, void* value);
f32 fn_1_280FF4(void* tri, f32* p, void* out, u8* flag, f32 a, f32 b, f32 c);
u8 fn_1_281338(void* out, void* tri, void* verts, u8* flag, void* vec, void* m);
u8 fn_1_281954(void* out, void* tri, void* verts, u8* flag, void* base, void* hits, void* m);
void fn_1_282588(void* out, f32* p, f32 a, f32 b, f32 c);
void fn_1_284264(void* obj, void* q, void* vec, u32 n);
void fn_1_28EE64(void* p);
void fn_1_2B06A8(void* query, void* mopp, f32* sphere, void* hits);
void fn_1_2F1884(f32* out, const void* m);
void fn_1_2F1DAC(f32* out, void* a, void* b);
void fn_1_2F1F24(f32* out, const void* a, const void* b);
void fn_80007024(void* array, void* ctor, void* dtor, u32 size, u32 count);
void fn_1_2493F0(void);
void fn_1_26EA6C(void* w, void* a, void* b, void* p3, void* p4, void* list);
void fn_1_26F550(void* w, void* a, void* b, void* p3, void* p4);
}
extern "C" f32 lbl_1_rodata_1A8E8;
extern char lbl_1_data_3CF0;
extern char lbl_1_data_3D14;

extern "C" void fn_1_26E990(void* dst, void* src) {
    A<f32>(dst, 0x00) = A<f32>(src, 0x00);
    A<f32>(dst, 0x04) = A<f32>(src, 0x04);
    A<f32>(dst, 0x08) = A<f32>(src, 0x08);
    A<f32>(dst, 0x0C) = A<f32>(src, 0x0C);
    A<f32>(dst, 0x10) = A<f32>(src, 0x10);
    A<f32>(dst, 0x14) = A<f32>(src, 0x14);
    A<f32>(dst, 0x18) = A<f32>(src, 0x18);
    A<f32>(dst, 0x1C) = A<f32>(src, 0x1C);
    A<f32>(dst, 0x20) = A<f32>(src, 0x20);
    A<f32>(dst, 0x24) = A<f32>(src, 0x24);
    A<f32>(dst, 0x28) = A<f32>(src, 0x28);
    A<f32>(dst, 0x2C) = A<f32>(src, 0x2C);
}

extern "C" void fn_1_26E9F4(void* w, void* a, void* b, void* p3, void* p4, void* list) {
    typedef s32 (*VirtFn)(void*);
    VirtFn slot = (VirtFn)A<void*>(A<void*>(a, 0), 0x3C);
    if (slot(a) == 0) {
        fn_1_26EA6C(w, a, b, p3, p4, list);
    }
}

// Pair list (Vec<Pair>: count at +4, base at +8, 8-byte records).
static void pair_push(void* v, void* a, void* b) {
    void* pr[2] = {a, b};
    fn_1_2632EC(v, A<u8*>(v, 8) + (A<u32>(v, 4) << 3), 1, pr);
}

// Contact list (count at +4, base at +8, 0x80-byte records).
static void list_push(void* list, void* elem) {
    fn_1_274AA0(list, A<u8*>(list, 8) + (A<u32>(list, 4) << 7), 1, elem);
}

// Frees a {buffer, count, cap|flag} array unless bit 31 of cap marks it as stack storage.
static void free_owned(void* hits) {
    u32 cap = A<u32>(hits, 8);
    if (!(cap & 0x80000000u)) {
        fn_1_236F64(A<void*>(hits, 0), (void*)(cap << 3), 4);
    }
}

// Triangle record (3 u16 vertex indices, 6 bytes) to contact: builds the
// triangle from body b's vertices, the contact against a, and returns the
// contact distance. contact (0x60 bytes) and flag are filled in.
static f32 tri_contact(void* w, void* a, void* b, u8* tri, u8* base, u8* verts,
                       u8* contact, u8* flag) {
    f32 tri3[12];
    fn_80007024(tri3, (void*)fn_1_2493F0, 0, 0x10, 3);
    u8 tmp[0x30];
    fn_1_26F6FC(tmp, verts, tri);
    u8* m = (u8*)b + 0x150;
    u8* v0 = verts + ((u32)A<u16>(tri, 0) << 4);
    u8* v1 = verts + ((u32)A<u16>(tri, 2) << 4);
    u8* v2 = verts + ((u32)A<u16>(tri, 4) << 4);
    f32 s100[4];
    f32 s110[4];
    f32 s120[4];
    fn_1_2F1DAC(s100, m, v2);
    fn_1_2F1DAC(s110, m, v1);
    fn_1_2F1DAC(s120, m, v0);
    fn_1_26F698(tri3, s120, s110, s100);
    A<u8>(contact, 0x40) = 0;
    A<s32>(contact, 0x58) = -1;
    A<u32>(contact, 0x5C) = 0xFFFFFFFFu;
    f32 pt[4];
    fn_1_26F630(pt, a);
    *flag = 0;
    f32 t = fn_1_280FF4(tri3, pt, contact, flag, A<f32>(a, 0x1E0), A<f32>(w, 0x14), pt[0]);
    A<s32>(contact, 0x5C) = (s32)(tri - base) / 6;
    return t;
}

// One triangle of a sweep. Returns true when the distance falls below the
// threshold (fn_1_26F550 has recorded the pair; the caller stops).
static bool tri_step(void* w, void* a, void* b, void* p3, void* p4, void* list,
                     u8* tri, u8* base, u8* verts, void* sink, bool fromHits) {
    u8 contact[0x60];
    u8 flag;
    f32 t = tri_contact(w, a, b, tri, base, verts, contact, &flag);
    if (t < lbl_1_rodata_1A8E8) {
        fn_1_26F550(w, a, b, p3, p4);
        return true;
    }
    if (A<u8>(a, 0x58) == 0 && A<u8>(b, 0x58) == 0 && t < A<f32>(w, 0x14) &&
        fn_1_26B18C(w, a, b, contact) != 0) {
        u8 elem[0x80];
        void* pr[2] = {a, b};
        u8* m = (u8*)b + 0x150;
        fn_1_26E7A4(elem, pr, contact);
        u8 hit = fromHits ? fn_1_281954(elem + 0x10, tri, verts, &flag, base, sink, m)
                          : fn_1_281338(elem + 0x10, tri, verts, &flag, sink, m);
        if ((hit & 0xFF) != 0) {
            list_push(list, elem);
        }
        // retail leaves the scratch record's vtable word at 3CF0 (3D14 is stored first)
        A<void*>(elem, 0x00) = &lbl_1_data_3D14;
        A<void*>(elem, 0x00) = &lbl_1_data_3CF0;
    }
    return false;
}

// Body b has MOPP code (+0x1E4): sphere query, then the hit triangles.
static void sweep_hits(void* w, void* a, void* b, void* p3, void* p4, void* list) {
    fn_1_28EE64(b);
    f32 s140[4];
    f32 s150[4];
    fn_1_26F81C(s140, (u8*)a + 0x20);
    fn_1_2F1DAC(s150, (u8*)b + 0x190, s140);
    f32 f5 = A<f32>(w, 0x14) + A<f32>(a, 0x1E0);
    f32 f4 = f5 + A<f32>(w, 0x14);
    f32 sphere[4] = {s150[0], s150[1], s150[2], f4};
    u8 query[0x20];
    u8 hitBuf[0x400];
    u8 hits[12];
    A<void*>(hits, 0) = hitBuf;
    A<u32>(hits, 4) = 0;
    A<u32>(hits, 8) = 0x80000080u;
    fn_1_2B06A8(query, A<void*>(b, 0x1E4), sphere, hits);
    u8* shape = A<u8*>(b, 0x1E0);
    u8* base = shape + 0x24;
    u8* verts = shape + 0x18;
    u32 n = A<u32>(hits, 4);
    if (n == 0) {
        free_owned(hits);
        return;
    }
    fn_1_28EE64(b);
    for (u32 i = 0; i < n; i++) {
        u8* tri = base + A<u32>(A<u8*>(hits, 0), i * 8) * 6;
        if (tri_step(w, a, b, p3, p4, list, tri, base, verts, hits, true)) {
            free_owned(hits);
            return;
        }
    }
    free_owned(hits);
}

// Body b has a second shape list (+0x1E8): a query into it gives the candidate
// triangles, kept in a Vec of triangle pointers.
static void sweep_list(void* w, void* a, void* b, void* p3, void* p4, void* list) {
    u8* obj = A<u8*>(b, 0x1E8);
    fn_1_28EE64(b);
    f32 s0d0[4];
    f32 s0e0[4];
    fn_1_26F81C(s0d0, (u8*)a + 0x20);
    fn_1_2F1DAC(s0e0, (u8*)b + 0x190, s0d0);
    f32 p1a0[4] = {s0e0[0], s0e0[1], s0e0[2], s0e0[3]};
    u8 q320[0x70];
    fn_1_282588(q320, p1a0, A<f32>(a, 0x1E0), A<f32>(w, 0x14), s0e0[0]);
    u8 vec[12];
    A<u32>(vec, 0) = 0;
    A<u32>(vec, 4) = 0;
    A<u32>(vec, 8) = 0;
    fn_1_284264(obj, q320, vec, A<u32>(obj, 0));
    if (A<u32>(vec, 4) == 0) {
        fn_1_267268(vec, -1);
        return;
    }
    fn_1_28EE64(b);
    u8* shape = A<u8*>(b, 0x1E0);
    u8* base = shape + 0x24;
    u8* verts = shape + 0x18;
    u8* cur = A<u8*>(vec, 8);
    u8* end = cur + A<u32>(vec, 4) * 4;
    for (; cur != end; cur += 4) {
        if (tri_step(w, a, b, p3, p4, list, A<u8*>(cur, 0), base, verts, vec, false)) {
            fn_1_267268(vec, -1);
            return;
        }
    }
    fn_1_267268(vec, -1);
}

// Neither of the above: the triangles of b's shape, shuffled, into a Vec.
static void sweep_pairs(void* w, void* a, void* b, void* p3, void* p4, void* list) {
    u8 vec[12];
    A<u32>(vec, 0) = 0;
    A<u32>(vec, 4) = 0;
    A<u32>(vec, 8) = 0;
    u8* shape = A<u8*>(b, 0x1E0);
    if (A<void*>(b, 0x1EC) != 0) {
        fn_1_28EE64(b);
        fn_1_28EE64(a);
        u8* obj = A<u8*>(b, 0x1EC);
        f32 m1e0[16];
        f32 m220[16];
        fn_1_2F1884(m1e0, (u8*)a + 0x150);
        fn_1_2F1F24(m220, m1e0, (u8*)b + 0x150);
        fn_1_272F44((u8*)a + 0x20, (u32)obj, m220, vec, A<f32>(w, 0x14));
    } else {
        u32 off = 0;
        for (u32 i = 0; i < A<u32>(shape, 0x20); i++) {
            u8* rec = A<u8*>(shape, 0x24) + off;
            fn_1_23A1C8(vec, A<u8*>(vec, 8) + (A<u32>(vec, 4) << 2), 1, &rec);
            off += 6;
        }
        u32 cnt = A<u32>(vec, 4);
        if (cnt > 1) {
            // shuffle the candidate list in place; fn_1_273344 picks the partner
            u8* base = A<u8*>(vec, 8);
            u8* end = base + cnt * 4;
            s32 rem = (s32)cnt;
            for (u8* cur = base; cur < end - 4; cur += 4) {
                s32 j = fn_1_273344(rem) * 4;
                u32 old = A<u32>(cur, 0);
                A<u32>(cur, 0) = A<u32>(cur, j);
                A<u32>(cur, j) = old;
                rem--;
            }
        }
    }
    if (A<u32>(vec, 4) == 0) {
        fn_1_267268(vec, -1);
        return;
    }
    fn_1_28EE64(b);
    shape = A<u8*>(b, 0x1E0);
    u8* base = shape + 0x24;
    u8* verts = shape + 0x18;
    u8* cur = A<u8*>(vec, 8);
    u8* end = cur + A<u32>(vec, 4) * 4;
    for (; cur != end; cur += 4) {
        if (tri_step(w, a, b, p3, p4, list, A<u8*>(cur, 0), base, verts, vec, false)) {
            fn_1_267268(vec, -1);
            return;
        }
    }
    fn_1_267268(vec, -1);
}

extern "C" void fn_1_26EA6C(void* w, void* a, void* b, void* p3, void* p4, void* list) {
    bool flagged = (A<u8>(A<u8*>(b, 0x18), 0x18) & 0x80) != 0;
    if (flagged && A<void*>(b, 0x1E4) != 0) {
        sweep_hits(w, a, b, p3, p4, list);
    } else if (flagged && A<void*>(b, 0x1E8) != 0) {
        sweep_list(w, a, b, p3, p4, list);
    } else {
        sweep_pairs(w, a, b, p3, p4, list);
    }
}

extern "C" void fn_1_26F550(void* w, void* a, void* b, void* p3, void* p4) {
    typedef u8 (*ShapeCb)(void*, void*, u32);
    ShapeCb cb = (ShapeCb)A<void*>(w, 0xAC);
    if (cb != 0 && (cb(a, b, 0) & 0xFF) == 0) {
        return;
    }
    if (A<u8>(a, 0x58) != 0 || A<u8>(b, 0x58) != 0) {
        pair_push(p4, a, b);
    } else {
        pair_push(p3, a, b);
    }
}
