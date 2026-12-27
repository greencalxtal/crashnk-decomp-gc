// REL unit .text 0x21AB94..0x21B114: depth sort callback, the render-list walk
// (fn_1_21ABCC) and its per-node depth update (fn_1_21AE78), plus the
// refcounted list helpers and the init that registers fn_1_21AB68.
#include "fake_tgmath.h"

typedef unsigned long u32;
typedef signed long s32;
typedef unsigned char u8;
typedef float f32;
typedef unsigned long long u64;

#define FIELD_PTR(p, off) (*(char**)((char*)(p) + (off)))
#define FIELD_S32(p, off) (*(s32*)((char*)(p) + (off)))
#define FIELD_F32(p, off) (*(f32*)((char*)(p) + (off)))
// function slot at byte offset `off` of the vtable of `obj`
#define VSLOT(obj, off) (*(void**)(*(char**)(obj) + (off)))

extern "C" {
void* fn_1_219434(int pool);
void* fn_1_219948(void* pool);
void fn_1_219B3C(void);
void* fn_8004E1C0(void);
void fn_800590E4(void* p);
void* fn_8005A8B4(void* self);
void fn_8007B464(void* base, u32 count, u32 size, s32 (*cb)(void**, void**));
void fn_800A67F4(void* out, const void* a, const void* b);
void fn_800A6E3C(void* out, const void* src);
void fn_800AD8E4(f32* out, const f32* a, const void* m);
void fn_80112E94(void* a, void* b);
void fn_8011318C(void* a, void* b);
void fn_801361E0(void* p, void* value, void* fn, void* ref);
void fn_1_21AB68(void);
extern void* lbl_1_bss_5D944;
extern void* lbl_1_bss_5E018;
extern void* lbl_80239590;
extern void* lbl_8023F720;
}

static void ref_release(char* o) {
    s32 rc = FIELD_S32(o, 4) - 1;
    FIELD_S32(o, 4) = rc;
    if (!(rc & 0x7FFFFF)) {
        fn_800590E4(o);
    }
}

// sort key of a render node: the value fn_1_21AE78 stores at +0x34
extern "C" s32 fn_1_21AB94(void** a, void** b) {
    if (FIELD_F32(*a, 0x34) == FIELD_F32(*b, 0x34)) {
        return 0;
    }
    if (FIELD_F32(*a, 0x34) > FIELD_F32(*b, 0x34)) {
        return -1;
    }
    return 1;
}

// Per-node depth: walks the transform chain of `p`, accumulates a matrix and
// stores the squared length of the transformed offset at self+0x34.
extern "C" void fn_1_21AE78(char* self, char* p) {
    char* A = FIELD_PTR(p, 0x34);
    char* meta = (char*)lbl_80239590;
    s32 I = FIELD_S32(meta, 8);
    s32 K = ((s32*)FIELD_PTR(A, 0x44))[I];
    char* E = ((char**)FIELD_PTR(FIELD_PTR(A, 0x10), 0x10))[K];
    s32 J = FIELD_S32(E, 0x18);
    char* F;
    if (J >= 0) {
        F = ((char**)FIELD_PTR(E, 0x10))[J];
    } else {
        s32 n = FIELD_S32(E, 8);
        if (n != 0) {
            F = ((char**)FIELD_PTR(E, 0x10))[n - 1];
        } else {
            F = FIELD_PTR(E, 0x14);
        }
    }
    f32 acc[16];
    fn_800A6E3C(acc, F + 0xC);

    // the chain pointer moves to each element in turn (retail reuses r31)
    char* cur = self;
    for (s32 i = 0; i < FIELD_S32(self, 0x30); ++i) {
        char* X = FIELD_PTR(cur, 0x1C);
        char** Y = (char**)FIELD_PTR(X, 0x10);
        char* Q = Y[0];
        u64 ret = ((u64 (*)(void*, void*))VSLOT(p, 0x5c))(p, Y);
        ((void (*)(void*, u32, u32))VSLOT(Q, 0x90))(Q, (u32)(ret >> 32), (u32)ret);
        fn_800A67F4(acc, Q + 0x20, acc);
        cur = Q;
    }

    f32 v[3];
    fn_800AD8E4(v, (f32*)(self + 0x24), acc);
    FIELD_F32(self, 0x34) = v[2] * v[2] + (v[0] * v[0] + v[1] * v[1]);
}

// Emits one node's draw entry through the virtual at +0x58 of `p`.
static void emit_node(char* p, char* node) {
    char* F = FIELD_PTR(node, 0x1C);
    void* H = ((char**)FIELD_PTR(F, 0x10))[0];
    ((void (*)(void*, void*))VSLOT(p, 0x58))(p, H);
}

// Walks the list at self+0x1C (and, when self+0x20 is set, the global list
// merged with it by depth); emits every node through p's vtable.
extern "C" s32 fn_1_21ABCC(char* self, char* p) {
    if (*(u8*)(self + 0x20) == 0) {
        char* X = FIELD_PTR(self, 0x1C);
        char** arr = (char**)FIELD_PTR(X, 0x10);
        char** end = arr + (X ? FIELD_S32(X, 8) : 0);
        for (char** c = arr; c != end; ++c) {
            fn_1_21AE78(*c, p);
        }
        if (FIELD_S32(X, 8) >= 2) {
            fn_8007B464(arr, FIELD_S32(X, 8), 4, fn_1_21AB94);
        }
        for (char** c = arr; c != end; ++c) {
            emit_node(p, *c);
        }
        return 0;
    }

    char* G = (char*)lbl_1_bss_5E018;
    char* X = FIELD_PTR(self, 0x1C);
    char** arr1 = (char**)FIELD_PTR(X, 0x10);
    char** end1 = arr1 + (X ? FIELD_S32(X, 8) : 0);
    for (char** c = arr1; c != end1; ++c) {
        fn_1_21AE78(*c, p);
    }
    if (FIELD_S32(X, 8) >= 2) {
        fn_8007B464(arr1, FIELD_S32(X, 8), 4, fn_1_21AB94);
    }

    char* GX = FIELD_PTR(G, 0x1C);
    char** arr2 = (char**)FIELD_PTR(GX, 0x10);
    char** end2 = arr2 + (GX ? FIELD_S32(GX, 8) : 0);
    for (char** c = arr2; c != end2; ++c) {
        fn_1_21AE78(*c, p);
    }
    if (FIELD_S32(GX, 8) >= 2) {
        fn_8007B464(arr2, FIELD_S32(GX, 8), 4, fn_1_21AB94);
    }

    // merge the two depth-sorted lists; the nearer one (lower key) goes first
    char** m1 = arr1;
    char** m2 = arr2;
    while (m1 != end1 && m2 != end2) {
        char* E1 = *m1;
        char* E2 = *m2;
        if (FIELD_F32(E1, 0x34) >= FIELD_F32(E2, 0x34)) {
            emit_node(p, E2);
            ++m2;
        } else {
            emit_node(p, E1);
            ++m1;
        }
    }
    while (m1 != end1) {
        emit_node(p, *m1);
        ++m1;
    }
    while (m2 != end2) {
        emit_node(p, *m2);
        ++m2;
    }
    return 0;
}

// Takes a reference on the global object and registers it with the owner
// returned by fn_1_219434. `self` is forwarded to fn_8005A8B4 unchanged (r3).
extern "C" void* fn_1_21AFC0(void* self) {
    void* o = fn_1_219434((int)fn_8005A8B4(self));
    fn_80112E94(lbl_1_bss_5E018, o);
    if (o != 0) {
        ref_release((char*)o);
    }
    return o;
}

extern "C" void fn_1_21B034(char* self) {
    FIELD_S32(self, 4) += 1;
    fn_8011318C(lbl_1_bss_5E018, self);
    s32 rc = FIELD_S32(self, 4) - 1;
    FIELD_S32(self, 4) = rc;
    if (!(rc & 0x7FFFFF)) {
        fn_800590E4(self);
    }
}

extern "C" void fn_1_21B09C(void) {
    lbl_1_bss_5E018 = fn_1_219948(fn_8004E1C0());
    void* f = lbl_8023F720;
    if (lbl_1_bss_5D944 == 0 || !(FIELD_S32(lbl_1_bss_5D944, 0x24) & 4)) {
        fn_1_219B3C();
    }
    fn_801361E0(f, lbl_1_bss_5D944, (void*)fn_1_21AB68, &lbl_1_bss_5D944);
}
