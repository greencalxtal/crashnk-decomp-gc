// Engine unit .text 0x8010D00C..0x8010E2E8: bounding-box visibility test
// (box corners -> clip space -> frustum outcodes) and its dispatch wrappers.
// Retail fn_8010D00C, fn_8010D054, fn_8010D2B8, fn_8010DE98, fn_8010E02C,
// fn_8010E1A8, fn_8010E2A8. Flags: cflags_engine in configure.py (GC/2.7).
//
// EQUIVALENT, not matching (see the rows for this unit in the equivalents doc).
//
// Visibility results of fn_8010D2B8: 1 = fully inside, 2 = outside (or behind
// the camera), 3 = intersecting, 5 = inside the inner (scaled) frustum.

#include "ig/ig_object.h"

typedef unsigned int u32;
typedef unsigned char u8;

extern "C" void fn_800A67F4(void* matrix, u32, u32);

/* Retail reads the sign through a stack float; a union keeps the same
 * store/load shape and does not depend on byte order. */
union FloatBits {
    float f;
    u32 u;
};

static inline u32 signBit(float f) {
    FloatBits b;
    b.f = f;
    return b.u >> 31;
}

/* Six clip-plane bits of one corner (x, y, z, w); a bit is set when the
 * corner is on the inner side of the plane (-w - c < 0 and c - w < 0). */
static inline u32 outcode(float x, float y, float z, float w) {
    float nw = -w;
    u32 code = signBit(nw - x);
    code |= signBit(x + nw) << 1;
    code |= signBit(nw - y) << 2;
    code |= signBit(y + nw) << 3;
    code |= signBit(nw - z) << 4;
    code |= signBit(z + nw) << 5;
    return code;
}

/* Selector entry: current element is data[_18] when _18 >= 0, otherwise the
 * last element (count-1), or _14 when the list is empty. */
struct Selector {
    u8 _00[8];
    int _08;
    u8 _0C[4];
    void** _10;
    void* _14;
    int _18;
};

struct SelHolder {
    u8 _00[0x10];
    Selector** _10;
    u8 _14[0x44 - 0x14];
    int* _44;
};

struct SelIndex {
    u8 _00[8];
    int _08;
};

/* Object holding the cached 4x4 matrix at +0x1DC and the two selected
 * entries it was built from at +0x21C/+0x220. */
class igCullObject {
public:
    u8 _00[0x1C];
    igObject* _1C;
    u8 _20[0x34 - 0x20];
    SelHolder* _34;
    u8 _38[0xE4 - 0x38];
    u32 _E4;
    u8 _E8[0x1D8 - 0xE8];
    float* _1D8;
    float _1DC[16];
    u32 _21C;
    u32 _220;
};

struct DispatchTable : public igObject {
    u8 _08[8];
    int (**_10)(igCullObject*, igObject*);
};

/* Object with a child pointer at +0xC and a handler index at +0x18. */
class igCullTarget : public igObject {
public:
    u8 _08[4];
    igObject* _0C;
    u8 _10[8];
    int _18;
};

extern "C" SelIndex* lbl_80239590;
extern "C" SelIndex* lbl_802395D0;
extern "C" DispatchTable* lbl_8023F720;
extern "C" igMetaObject* lbl_80239928;
extern "C" float lbl_801E7C00;
extern "C" float lbl_80218260;
extern "C" float __float_max;
extern "C" void fn_800B106C(float* box, igObject* obj);

/* Rebuilds the cached matrix and remembers the entries it came from. */
#pragma dont_inline on // retail calls it out of line
extern "C" void fn_8010D00C(igCullObject* self, u32 a, u32 b) {
    fn_800A67F4(self->_1DC, a, b);
    self->_21C = a;
    self->_220 = b;
}
#pragma dont_inline reset

/* out[8][4] = corners of the box (min a, size b) transformed by matrix m
 * (row-vector convention: m[0..3]/m[4..7]/m[8..11] axes, m[12..15] origin).
 * Corner order: bit0 -> +z, bit1 -> +y, bit2 -> +x. */
#pragma auto_inline off // retail calls the helpers below out of line
extern "C" void fn_8010D054(float* out, const float* a, const float* b, const float* m) {
    float p0 = m[12] + (a[2] * m[8] + (a[0] * m[0] + a[1] * m[4]));
    float p1 = m[13] + (a[2] * m[9] + (a[0] * m[1] + a[1] * m[5]));
    float p2 = m[14] + (a[2] * m[10] + (a[0] * m[2] + a[1] * m[6]));
    float p3 = m[15] + (a[2] * m[11] + (a[0] * m[3] + a[1] * m[7]));
    float x0 = b[0] * m[0], x1 = b[0] * m[1], x2 = b[0] * m[2], x3 = b[0] * m[3];
    float y0 = b[1] * m[4], y1 = b[1] * m[5], y2 = b[1] * m[6], y3 = b[1] * m[7];
    float z0 = b[2] * m[8], z1 = b[2] * m[9], z2 = b[2] * m[10], z3 = b[2] * m[11];

    out[0] = p0;
    out[1] = p1;
    out[2] = p2;
    out[3] = p3;
    out[4] = p0 + z0;
    out[5] = p1 + z1;
    out[6] = p2 + z2;
    out[7] = p3 + z3;
    out[8] = p0 + y0;
    out[9] = p1 + y1;
    out[10] = p2 + y2;
    out[11] = p3 + y3;
    out[12] = z0 + (p0 + y0);
    out[13] = z1 + (p1 + y1);
    out[14] = z2 + (p2 + y2);
    out[15] = z3 + (p3 + y3);
    out[16] = p0 + x0;
    out[17] = p1 + x1;
    out[18] = p2 + x2;
    out[19] = p3 + x3;
    out[20] = z0 + (p0 + x0);
    out[21] = z1 + (p1 + x1);
    out[22] = z2 + (p2 + x2);
    out[23] = z3 + (p3 + x3);
    out[24] = y0 + (p0 + x0);
    out[25] = y1 + (p1 + x1);
    out[26] = y2 + (p2 + x2);
    out[27] = y3 + (p3 + x3);
    out[28] = z0 + (y0 + (p0 + x0));
    out[29] = z1 + (y1 + (p1 + x1));
    out[30] = z2 + (y2 + (p2 + x2));
    out[31] = z3 + (y3 + (p3 + x3));
}

#define CODE(i) outcode(c[(i) * 4], c[(i) * 4 + 1], c[(i) * 4 + 2], c[(i) * 4 + 3])
#define SCALED(i) outcode(c[(i) * 4] * s, c[(i) * 4 + 1] * s, c[(i) * 4 + 2] * s, c[(i) * 4 + 3])

/* c = 8 clip-space corners (x, y, z, w). */
extern "C" int fn_8010D2B8(float* c) {
    if (signBit(c[3]) & signBit(c[7]) & signBit(c[11]) & signBit(c[15]) & signBit(c[19]) &
        signBit(c[23]) & signBit(c[27]) & signBit(c[31]))
        return 2;

    u32 c0 = CODE(0), c1 = CODE(1), c2 = CODE(2), c3 = CODE(3);
    u32 c4 = CODE(4), c5 = CODE(5), c6 = CODE(6), c7 = CODE(7);
    u32 andAll = 0x3F & c0 & c1 & c2 & c3 & c4 & c5 & c6 & c7;
    u32 orAll = c0 | c1 | c2 | c3 | c4 | c5 | c6 | c7;
    if (orAll != 0x3F)
        return 2;
    if (andAll == 0x3F)
        return 1;
    if (lbl_801E7C00 == lbl_80218260)
        return 3;

    float s = lbl_80218260;
    andAll &= SCALED(0) & SCALED(1) & SCALED(2) & SCALED(3) & SCALED(4) & SCALED(5) &
              SCALED(6) & SCALED(7);
    if (andAll == 0x3F)
        return 5;
    return 3;
}

static inline u32 currentOf(Selector* s) {
    if (s->_18 >= 0)
        return (u32)s->_10[s->_18];
    if (s->_08 != 0)
        return (u32)s->_10[s->_08 - 1];
    return (u32)s->_14;
}

/* Tests the box {+8: min xyz, +0x14: max xyz} against the frustum, refreshing
 * the cached matrix when the two selected entries changed. */
extern "C" int fn_8010DE98(igCullObject* self, float* box) {
    SelHolder* h = self->_34;
    u32 a = currentOf(h->_10[h->_44[lbl_80239590->_08]]) + 0xC;
    u32 b = currentOf(h->_10[h->_44[lbl_802395D0->_08]]) + 0xC;
    bool same = false;
    if (self->_21C == a && self->_220 == b)
        same = true;
    if (!same)
        fn_8010D00C(self, a, b);

    float corners[32];
    float size[3];
    size[0] = box[5] - box[2];
    size[1] = box[6] - box[3];
    size[2] = box[7] - box[4];
    fn_8010D054(corners, box + 2, size, self->_1DC);
    return fn_8010D2B8(corners);
}

/* Maps a visibility result to the dispatch: 1/5 run the type handler with the
 * global dispatch object temporarily installed at +0x1C; 3 runs it directly. */
extern "C" int fn_8010E02C(igCullObject* self, igCullTarget* obj, int vis) {
    switch (vis) {
    case 3: {
        int r = lbl_8023F720->_10[obj->_18](self, obj);
        return r == 2 ? 2 : 0;
    }
    case 1:
    case 5: {
        igObject* saved = self->_1C;
        igObject* g = lbl_8023F720;
        if (g)
            g->addRef();
        if (self->_1C)
            self->_1C->release();
        self->_1C = g;
        int r = lbl_8023F720->_10[obj->_18](self, obj);
        if (saved)
            saved->addRef();
        if (self->_1C)
            self->_1C->release();
        self->_1C = saved;
        return r == 2 ? 2 : 0;
    }
    default:
        return 0;
    }
}

#pragma auto_inline reset

extern "C" int fn_8010E1A8(igCullObject* self, igCullTarget* obj) {
    igObject* child = obj->_0C;
    if ((self->_E4 & 0x200) && child) {
        igObject* src;
        if (lbl_80239928 == child->getMeta()) {
            src = child;
        } else {
            float* box = self->_1D8;
            box[2] = __float_max;
            box[3] = __float_max;
            box[4] = __float_max;
            box[5] = -__float_max;
            box[6] = -__float_max;
            box[7] = -__float_max;
            fn_800B106C(box, child);
            src = (igObject*)box;
        }
        int vis = fn_8010DE98(self, (float*)src);
        return fn_8010E02C(self, obj, vis);
    }
    return lbl_8023F720->_10[obj->_18](self, obj);
}

extern "C" int fn_8010E2A8(igCullObject* self, igCullTarget* obj) {
    return lbl_8023F720->_10[obj->_18](self, obj);
}
