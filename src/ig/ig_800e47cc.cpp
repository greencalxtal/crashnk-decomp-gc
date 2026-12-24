// Engine unit .text 0x800E47CC..0x800E4B18: fog state of the graphics context
// (the object whose dirty-flags word at +0x518 is set by the setters; see
// igA_800E46A0 and igA_800E327C). Setters and getters for the fog enable
// byte (+0x4C4), the fog parameter (+0x4C8), the fog type index (+0x4CC),
// the fog colour floats (+0x4D0..+0x4DC), start/end z (+0x4E0/+0x4E4), the
// 0x4F8..0x501 record copied from a source block, and the byte at +0x502.
// fn_800E48C0 is the flush: it converts the colour to bytes, derives near/far
// from the last matrix of the list at +0x450 and calls GXSetFog.
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. GXColor is passed by address (as in the retail call).

#include "ig/ig_types.h"

struct M44 {
    igF32 m[16];
};

// Matrix list header (same shape as igA_800E327C): count at +8, data at +0x10.
struct FogMtxList {
    void* _00;
    igS32 _04;
    igS32 count;
    igS32 capacity;
    M44* data;
};

struct FogCtx {
    igU8 _000[0x139];
    igU8 field139;          // +0x139, read by fn_800E4A7C
    igU8 _13A[0x450 - 0x13A];
    FogMtxList* stack0;     // +0x450
    igU8 _454[0x4C4 - 0x454];
    igU8 fogEnable;         // +0x4C4
    igU8 _4C5[3];
    igF32 fogParamA;        // +0x4C8
    igU32 fogTypeIdx;       // +0x4CC, index into lbl_802128B0
    igF32 fogColour[4];     // +0x4D0
    igF32 fogStartZ;        // +0x4E0
    igF32 fogEndZ;          // +0x4E4
    igU8 _4E8[0x4F8 - 0x4E8];
    igU32 w4F8;             // +0x4F8
    igU32 w4FC;             // +0x4FC
    igU8 b500;              // +0x500
    igS8 s501;              // +0x501
    igU8 field502;          // +0x502
    igU8 _503[0x518 - 0x503];
    igU32 dirty;            // +0x518
};

// 0x18-byte record, copied to and from FogCtx +0x4F8..+0x501.
struct FogSrc {
    igU8 _00;
    igU8 b01;               // +1
    igU8 _02[2];
    igU32 w04;              // +4
    igU32 w08;              // +8
    igU8 _0C[8];
    igS32 w14;              // +0x14
};

extern "C" {
extern igU8 lbl_8023B4DE;
extern igU32 lbl_802339D8;
extern igU32 lbl_802339DC;
extern igU32 lbl_802128B0[];
extern igF32 lbl_801E74F0;  // 0.0f
extern igF32 lbl_801E74F4;  // 1.0f
extern igF32 lbl_801E74F8;  // colour scale to byte
extern igF32 lbl_801E74FC;  // near floor
extern igF32 lbl_801E7500;  // 0.0f sentinel compared against the matrix field
extern igF32 lbl_801E7504;  // near used by the fallback GXSetFog

extern void GXSetFog(igU32 type, igF32 startz, igF32 endz, igF32 nearz,
                     igF32 farz, void* colour);

void fn_800E47CC(FogCtx* self, igU8 value) {
    if (lbl_8023B4DE != 0) {
        value = 0;
    }
    self->fogEnable = value;
    self->dirty |= 0x8;
}

igU8 fn_800E47F4(FogCtx* self) {
    return self->fogEnable;
}

void fn_800E47FC(FogCtx* self, igF32 value) {
    self->fogParamA = value;
    self->dirty |= 0x8;
}

igF32 fn_800E4810(FogCtx* self) {
    return self->fogParamA;
}

void fn_800E4818(FogCtx* self, igU32 value) {
    self->fogTypeIdx = value;
    self->dirty |= 0x8;
}

igU32 fn_800E482C(FogCtx* self) {
    return self->fogTypeIdx;
}

void fn_800E4834(FogCtx* self, igF32* src) {
    self->fogColour[0] = src[0];
    self->fogColour[1] = src[1];
    self->fogColour[2] = src[2];
    self->fogColour[3] = src[3];
    self->dirty |= 0x8;
}

void fn_800E4864(FogCtx* self, igF32* dst) {
    dst[0] = self->fogColour[0];
    dst[1] = self->fogColour[1];
    dst[2] = self->fogColour[2];
    dst[3] = self->fogColour[3];
}

void fn_800E4888(FogCtx* self, igF32 value) {
    self->fogStartZ = value;
    self->dirty |= 0x8;
}

igF32 fn_800E489C(FogCtx* self) {
    return self->fogStartZ;
}

void fn_800E48A4(FogCtx* self, igF32 value) {
    self->fogEndZ = value;
    self->dirty |= 0x8;
}

igF32 fn_800E48B8(FogCtx* self) {
    return self->fogEndZ;
}

// Flush: colour bytes from the four fog colour floats, near/far from the
// last matrix of the list at +0x450 (m[10] and m[14]), then GXSetFog.
void fn_800E48C0(FogCtx* self) {
    igF32 scale = lbl_801E74F8;
    igF32 one = lbl_801E74F4;
    igF32 zero = lbl_801E74F0;
    igU8 colour[4];
    igF32 a;
    igF32 b;
    igF32 q = zero;
    igF32 r = zero;
    igF32 nearz;
    igF32 farz;
    M44* last;

    colour[0] = (igU8)(igS32)(self->fogColour[0] * scale);
    colour[1] = (igU8)(igS32)(self->fogColour[1] * scale);
    colour[2] = (igU8)(igS32)(self->fogColour[2] * scale);
    colour[3] = (igU8)(igS32)(self->fogColour[3] * scale);
    self->dirty &= ~0x8;

    last = &self->stack0->data[self->stack0->count - 1];
    a = last->m[10];
    b = last->m[14];

    if (one != a) {
        q = b / (a - one);
    }
    nearz = lbl_801E74FC;
    if (q > nearz) {
        nearz = q;
    }

    if (lbl_801E7500 != a) {
        r = b / (one + a);
    }
    farz = lbl_801E74FC + nearz;
    if (r > farz) {
        farz = r;
    }

    if (farz < nearz || nearz < zero) {
        GXSetFog(0, self->fogStartZ, self->fogEndZ, lbl_801E7504, one, colour);
    } else {
        igU32 type = 0;
        if (self->fogEnable != 0) {
            type = lbl_802128B0[self->fogTypeIdx];
        }
        GXSetFog(type, self->fogStartZ, self->fogEndZ, nearz, farz, colour);
    }
}

void fn_800E4A7C(igU32* out, FogCtx* self, FogSrc* src) {
    if (self->field139 == 1) {
        *out = lbl_802339DC;
        return;
    }
    if (src == 0) {
        *out = lbl_802339DC;
        return;
    }
    self->w4F8 = src->w04;
    self->w4FC = src->w08;
    self->b500 = src->b01;
    self->s501 = (igS8)src->w14;
    *out = lbl_802339D8;
}

void fn_800E4AE0(FogCtx* self, FogSrc* out) {
    out->w04 = self->w4F8;
    out->w08 = self->w4FC;
    out->b01 = self->b500;
    out->w14 = self->s501;
}

void fn_800E4B08(FogCtx* self, igU8 value) {
    self->field502 = value;
}

igU8 fn_800E4B10(FogCtx* self) {
    return self->field502;
}
}
