#include "dolphin/types.h"

// Havok-side range solver (main_rel .text 0x2B51F0-0x2B57D0). `self` is the
// six-float object built by fn_1_2B5744 (k4..k18 at +0x4..+0x18, vtable at +0).
// Slot 5 of the vtable (+0x14) is a virtual returning an extra term.
// The clamp-and-polynomial term has a plus form (2B5600, first block of 2B51F0)
// and a minus form (2B5458, second block of 2B51F0).

extern "C" f32 lbl_1_rodata_1C3D0; // 0.0f
extern "C" f32 lbl_1_rodata_1C3D4; // 0.5f
extern "C" f32 lbl_1_rodata_1C3D8; // 1500.0f
extern "C" f32 lbl_1_rodata_1C3DC; // 2.9f
extern "C" f32 lbl_1_rodata_1C3E0; // 3.0f
extern "C" f32 lbl_1_rodata_1C3E4; // 0.75f
extern "C" f32 lbl_1_rodata_1C3E8; // 6.0f
extern "C" f32 lbl_1_rodata_1C3EC; // 5.0f
extern "C" f32 lbl_1_rodata_1C3F8; // -0.03f

extern "C" char lbl_1_data_38AD0[];
extern "C" char lbl_1_data_38B38[];
extern "C" void fn_1_2B5194(f32* self);

struct HkRangeSelf {
    void* vtbl;
    f32 k4;
    f32 k8;
    f32 kC;
    f32 k10;
    f32 k14;
    f32 k18;
};

struct HkRangeQuery {
    s32 lo;
    s32 hi;
    f32 t0;
    f32 t1;
    f32 a;
    s32 n14;
    u32 pad18;
    f32 w1C;
    f32 d;
    void* p24;
    s32 n28;
    s32 n2C;
    s32 n30;
    s32 n34;
    f32 f38;
};

struct HkRangeOut {
    f32 v0;
    f32 v4;
    f32 v8;
    f32 vC;
    f32 v10;
    f32 v14;
    f32 v18;
    f32 v1C;
};

struct HkBodyRef {
    u8 pad00[0x10];
    f32 v10;
};

typedef f32 (*HkVirtRange)(void* self, const HkRangeQuery* q);

// Clamped span: min(k18, t1 - t0) when lo < hi, else 0.
static f32 range_clamp(const HkRangeSelf* self, const HkRangeQuery* q) {
    if (q->lo < q->hi) {
        f32 span = q->t1 - q->t0;
        return self->k18 < span ? self->k18 : span;
    }
    return lbl_1_rodata_1C3D0;
}

// Polynomial term (1500 x^8 + 2.9 x^2 + 3.0 x^4) * k10.
static f32 range_term(const HkRangeSelf* self, f32 x) {
    f32 x2 = x * x;
    f32 x4 = x2 * x2;
    f32 x8 = x4 * x4;
    return (lbl_1_rodata_1C3D8 * x8 + (lbl_1_rodata_1C3DC * x2 + lbl_1_rodata_1C3E0 * x4)) * self->k10;
}

// Tail term: |(n14 - n34)| * w1C, shifted by 0.75 (scale 6) when lo < hi, then a^4 * kC.
static f32 range_tail(const HkRangeSelf* self, const HkRangeQuery* q) {
    f32 d = (f32)(q->n14 - q->n34);
    if (d < 0.0f) {
        d = -d;
    }
    f32 w = d * q->w1C;
    f32 y;
    if (q->lo < q->hi) {
        y = (w - lbl_1_rodata_1C3E4) * lbl_1_rodata_1C3E8;
        if (!(y >= 0.0f)) {
            return lbl_1_rodata_1C3D0;
        }
    } else {
        y = w * w;
    }
    f32 y2 = y * y;
    f32 y3 = y * y2;
    f32 y4 = y * y3;
    return y4 * self->kC;
}

// Minus-form block of 2B51F0 (fn_1_2B5458 returns the sum of both blocks' parts).
extern "C" f32 fn_1_2B5458(HkRangeSelf* self, const HkRangeQuery* q) {
    f32 s = range_clamp(self, q);
    f32 x = q->a * ((q->d - q->t0) - s) - lbl_1_rodata_1C3D4;
    f32 term = lbl_1_rodata_1C3D0;
    if (x <= 0.0f) {
        term = range_term(self, x);
    }
    f32 tail = range_tail(self, q);
    f32 lead = (q->f38 - q->d) * q->a * self->k8;
    f32 mid = self->k4 * (lbl_1_rodata_1C3EC * ((f32)q->n30 * q->w1C));
    return lead + (mid + (term + tail));
}

extern "C" void fn_1_2B51F0(HkRangeSelf* self, const HkRangeQuery* q, HkRangeOut* out) {
    f32 s = range_clamp(self, q);
    f32 x = q->a * ((q->d - q->t0) + s) - lbl_1_rodata_1C3D4;
    f32 termA = lbl_1_rodata_1C3D0;
    if (x >= 0.0f) {
        termA = range_term(self, x);
    }
    out->v4 = termA;

    x = q->a * ((q->d - q->t0) - s) - lbl_1_rodata_1C3D4;
    f32 termB = lbl_1_rodata_1C3D0;
    if (x <= 0.0f) {
        termB = range_term(self, x);
    }
    out->vC = termB;

    out->v10 = range_tail(self, q);
    out->v0 = self->k4 * (lbl_1_rodata_1C3EC * ((f32)q->n30 * q->w1C));
    out->v14 = (q->f38 - q->d) * q->a * self->k8;
    out->v18 = q->t0;
    out->v1C = q->t1;
}

// Plus-form term plus the virtual at slot 5, with a -0.03 * k14 penalty when
// the (n2C - n28) count is under 16.
extern "C" f32 fn_1_2B5600(HkRangeSelf* self, const HkRangeQuery* q) {
    f32 s = range_clamp(self, q);
    f32 x = q->a * ((q->d - q->t0) + s) - lbl_1_rodata_1C3D4;
    f32 term = lbl_1_rodata_1C3D0;
    if (x >= 0.0f) {
        term = range_term(self, x);
    }
    f32 virt = ((HkVirtRange*)self->vtbl)[5](self, q);
    f32 pen = lbl_1_rodata_1C3D0;
    if ((q->n2C - q->n28) < 0x10) {
        pen = lbl_1_rodata_1C3F8 * self->k14;
    }
    return pen + (term + virt);
}

extern "C" f32 fn_1_2B5738(void* self, const HkRangeQuery* q) {
    return ((const HkBodyRef*)q->p24)->v10;
}

// Constructor: vtable (first store overwritten, as in retail), then k4..k18
// copied from the six floats at `in`, after the 2B5194 default fill.
extern "C" void* fn_1_2B5744(HkRangeSelf* self, const f32* in) {
    self->vtbl = lbl_1_data_38AD0;
    self->vtbl = lbl_1_data_38B38;
    fn_1_2B5194((f32*)((u8*)self + 4));
    f32* dst = (f32*)((u8*)self + 4);
    dst[0] = in[0];
    dst[1] = in[1];
    dst[2] = in[2];
    dst[3] = in[3];
    dst[4] = in[4];
    dst[5] = in[5];
    return self;
}
