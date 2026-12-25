// ig unit .text 0x8009C150-0x8009C7C0: matrix-attribute registration, the setter for its
// two matrices (flags the first one as identity) and the per-element matrix update.

#include "ig/ig_object.h"

extern "C" {
extern igMetaObject* lbl_802397B0;
extern char lbl_802043F8[];
extern void* lbl_80242554;
extern const igF32 lbl_801E6F78;  // 1
extern const igF32 lbl_801E6F7C;  // 0
extern igF32 lbl_801E6F80;  // 0.999999
extern igF32 lbl_801E6F84;  // 1.000001
extern igF32 lbl_801E6F88;  // -0.000001
extern igF32 lbl_801E6F8C;  // 0.000001

igS32 fn_80056B18(igMetaObject* meta);
void fn_800566BC(igMetaObject* meta, const char* name, igS32 count);
void* fn_80056674(igMetaObject* meta, igS32 index);
void fn_80056738(igMetaObject* meta, const char* a, const char* b,
                 const char* c, igS32 n);
void* fn_8005A688(void* self, igU32 size, igU32 align);
void fn_800A67F4(void* out, void* a, void* b);
void fn_800A6E3C(void* dst, void* src);
void fn_800A9634(void* self, const igF32* m);
void fn_800B3928(void* arg, igS32 count, void* matrices);
void fn_8009BDB0();
}

/* Object at +0x18: element count and a table of offsets. */
struct Skel {
    igU8 _00[8];
    igS32 count;
    igU8 _0C[4];
    igS32* offsets;
};

struct Palette {
    igU8 _00[0xC];
    igU8 isIdentity;
    igU8 isSet;
    igU8 _0E[2];
    void* matrices;
    igS32 numMatrices;
    Skel* skel;
    igMatrix44f a;
    igMatrix44f b;
};

struct Base {
    igU8 _00[8];
    char* base;
};

static inline bool isOne(const igF32& v) { return v >= lbl_801E6F80 && v <= lbl_801E6F84; }
static inline bool isZero(const igF32& v) { return v >= lbl_801E6F88 && v <= lbl_801E6F8C; }

extern "C" void fn_8009C150() {
    igMetaObject* meta = lbl_802397B0;
    char* const base = lbl_802043F8;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x18, 2);
    void* field = fn_80056674(meta, n);

    igF32 one = lbl_801E6F78;
    igF32 zero = lbl_801E6F7C;
    igVec4f v;
    v.y = zero;
    v.x = one;
    v.z = zero;
    v.w = zero;

    igMatrix44f m;
    m.m[0][0] = one;
    m.m[0][1] = zero;
    m.m[0][2] = zero;
    m.m[0][3] = zero;
    m.m[1][0] = zero;
    m.m[1][1] = one;
    m.m[1][2] = zero;
    m.m[1][3] = zero;
    m.m[2][0] = zero;
    m.m[2][1] = zero;
    m.m[2][2] = one;
    m.m[2][3] = zero;
    m.m[3][0] = zero;
    m.m[3][1] = zero;
    m.m[3][2] = zero;
    m.m[3][3] = one;

    fn_800A9634(field, m.m[0]);

    field = fn_80056674(meta, n + 1);
    *(void**)((char*)field + 0x30) = (void*)fn_8009BDB0;
    fn_80056738(meta, base + 0x30, base + 0x38, base + 0x40, n);
}

extern "C" void fn_8009C258(Palette* self, igMatrix44f* a, igMatrix44f* b) {
    const igF32* m = a->m[0];
    if (isOne(m[0]) && isZero(m[1]) && isZero(m[2]) && isZero(m[3]) &&
        isZero(m[4]) && isOne(m[5]) && isZero(m[6]) && isZero(m[7]) &&
        isZero(m[8]) && isZero(m[9]) && isOne(m[10]) && isZero(m[11]) &&
        isZero(m[12]) && isZero(m[13]) && isZero(m[14]) && isOne(m[15])) {
        self->isIdentity = 1;
    } else {
        self->isIdentity = 0;
    }
    fn_800A6E3C(&self->a, a);
    fn_800A6E3C(&self->b, b);
    self->isSet = 1;
}

#pragma dont_inline on
extern "C" void fn_8009C67C(Palette* self, void* target) {
    igS32 count = self->skel->count;
    if (!self->isSet)
        fn_8009C258(self, &self->a, &self->b);
    if (!self->matrices && count > 0) {
        self->matrices = fn_8005A688(self, count * sizeof(igMatrix44f), 16);
        self->numMatrices = count;
    }
    if (!self->isIdentity) {
        for (igS32 i = 0; i < count; i++) {
            fn_800A67F4((igMatrix44f*)self->matrices + i, &self->a,
                        self->skel->offsets[i] + ((Base*)lbl_80242554)->base);
        }
    } else {
        for (igS32 i = 0; i < count; i++) {
            fn_800A6E3C((igMatrix44f*)self->matrices + i,
                        self->skel->offsets[i] + ((Base*)lbl_80242554)->base);
        }
    }
    fn_800B3928(target, count, self->matrices);
}
#pragma dont_inline reset
