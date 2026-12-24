// Engine unit .text 0x800E94B0..0x800E99DC: TEV stage state getters and
// setters of the GX render context, texture buffer sizes and two methods of
// the class that follows (20 functions).
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_tex_state.h"

extern "C" {
void fn_80058A58(void* self);
void fn_80058A5C(void* self);
void fn_8005A814(void* self, void* block);
void fn_800D8F78(void* self);
}

extern "C" void fn_800E94B0(TexState* self, igS32 stage, igS32* a, igS32* b, igS32* c, igS32* d) {
    *a = self->colInA[stage];
    *b = self->colInB[stage];
    *c = self->colInC[stage];
    *d = self->colInD[stage];
}

extern "C" void fn_800E94E8(TexState* self, igS32 stage, igS32 bias, igS32 scale, igS32 op, igU8 clamp) {
    self->colOp[stage] = op;
    self->colBias[stage] = bias;
    self->colScale[stage] = scale;
    self->colClamp[stage] = clamp;
    self->flags |= 0x40;
}

extern "C" void fn_800E950C(TexState* self, igS32 stage, igS32* bias, igS32* scale, igS32* op, igU8* clamp) {
    *op = self->colOp[stage];
    *bias = self->colBias[stage];
    *scale = self->colScale[stage];
    *clamp = self->colClamp[stage] != 0;
}

// On stage 0 the "previous stage" input 3 becomes 5.
extern "C" void fn_800E954C(TexState* self, igS32 stage, igS32 a, igS32 b, igS32 c, igS32 d) {
    if (stage == 0) {
        if (a == 3)
            a = 5;
        if (b == 3)
            b = 5;
        if (c == 3)
            c = 5;
        if (d == 3)
            d = 5;
    }
    self->alphaInA[stage] = a;
    self->alphaInB[stage] = b;
    self->alphaInC[stage] = c;
    self->alphaInD[stage] = d;
    self->flags |= 0x40;
}

extern "C" void fn_800E95A8(TexState* self, igS32 stage, igS32* a, igS32* b, igS32* c, igS32* d) {
    *a = self->alphaInA[stage];
    *b = self->alphaInB[stage];
    *c = self->alphaInC[stage];
    *d = self->alphaInD[stage];
}

extern "C" void fn_800E95E0(TexState* self, igS32 stage, igS32 bias, igS32 scale, igS32 op, igU8 clamp) {
    self->alphaOp[stage] = op;
    self->alphaBias[stage] = bias;
    self->alphaScale[stage] = scale;
    self->alphaClamp[stage] = clamp;
    self->flags |= 0x40;
}

extern "C" void fn_800E9604(TexState* self, igS32 stage, igS32* bias, igS32* scale, igS32* op, igU8* clamp) {
    *op = self->alphaOp[stage];
    *bias = self->alphaBias[stage];
    *scale = self->alphaScale[stage];
    *clamp = self->alphaClamp[stage] != 0;
}

extern "C" void fn_800E9644(TexState* self, igS32 stage, igS32 reg) {
    self->colReg[stage] = reg;
}

extern "C" igS32 fn_800E9650(TexState* self, igS32 stage) {
    return self->colReg[stage];
}

extern "C" void fn_800E9660(TexState* self, igS32 stage, igS32 reg) {
    self->alphaReg[stage] = reg;
}

extern "C" igS32 fn_800E966C(TexState* self, igS32 stage) {
    return self->alphaReg[stage];
}

// Bytes of one texture level in the given GX format.
extern "C" igS32 fn_800E967C(igS32 width, igS32 height, igS32 gxFormat) {
    if (gxFormat == 14) {
        igU32 w = ((igU32)(width + 7) >> 2) & ~1;
        igU32 h = ((igU32)(height + 7) >> 2) & ~1;
        return (w * h) << 3;
    }
    igS32 bits;
    switch (gxFormat) {
    case 1:
        bits = 8;
        break;
    case 8:
        bits = 4;
        break;
    case 9:
        bits = 8;
        break;
    case 2:
        bits = 8;
        break;
    case 3:
        bits = 16;
        break;
    case 6:
        bits = 32;
        break;
    case 5:
        bits = 16;
        break;
    case 4:
        bits = 16;
        break;
    case 14:
        bits = 16;
        break;
    default:
        bits = 0;
        break;
    }
    igS32 blockW = 0;
    igS32 blockH = 0;
    switch (bits) {
    case 4:
        blockH = 8;
        blockW = 8;
        break;
    case 8:
        blockH = 4;
        blockW = 8;
        break;
    case 16:
        blockH = 4;
        blockW = 4;
        break;
    case 32:
        blockH = 4;
        blockW = 4;
        break;
    }
    return (igU32)(bits * (((width + (blockW - 1)) & ~(blockW - 1)) * ((height + (blockH - 1)) & ~(blockH - 1)))) >> 3;
}

// Bytes of the whole mip chain.
extern "C" igS32 fn_800E9798(TexEntry* tex) {
    igS32 width;
    igS32 height;
    if (tex->image._p) {
        width = tex->image._p->width;
        height = tex->image._p->height;
    } else {
        width = tex->width;
        height = tex->height;
    }
    igS32 size = fn_800E967C(width, height, tex->gxFormat);
    if (tex->levels != 0) {
        for (igU32 i = 0; i < 8; i++) {
            TexImage* mip = tex->mips[i]._p;
            if (mip) {
                size += fn_800E967C(mip->width, mip->height, tex->gxFormat);
            } else {
                igU32 w = (igU32)width >> (i + 1);
                igU32 h = (igU32)height >> (i + 1);
                size += fn_800E967C(w ? w : 1, (igS32)h ? h : 1, tex->gxFormat);
            }
        }
    }
    return size;
}

extern "C" igS32 fn_800E9880(TexState* self, igS32 idx) {
    return self->_658[idx];
}

// Makes the entry show a caller's buffer; true for kind 2 entries.
extern "C" igS32 fn_800E9890(TexState* self, igS32 idx, void* data) {
    TexEntry* tex = &self->texPool->tex[idx];
    tex->image.set(0);
    tex->data = data;
    tex->dirty |= 0x400;
    igS32 result = 0;
    if (tex != 0 && tex->kind == 2)
        result = 1;
    return result;
}

extern "C" void fn_800E9928(TexState* self, igS32 idx, igU8 value) {
    if (self->_698[idx] != value) {
        self->_698[idx] = value;
        self->flags |= 0x40;
    }
}

extern "C" igU8 fn_800E9950(TexState* self, igS32 idx) {
    return self->_698[idx];
}

struct BlockOwner {
    igU8 _00[8];
    void* block;   // +0x08
    igS32 size;    // +0x0C
    igU8 _10[0x20];
    igS32 _30;
};

extern "C" void fn_800E995C(BlockOwner* self) {
    self->_30 = 1;
    fn_80058A58(self);
}

extern "C" void fn_800E9984(BlockOwner* self) {
    if (self->block) {
        fn_800D8F78(self);
        fn_8005A814(self, self->block);
        self->block = 0;
        self->size = 0;
    }
    fn_80058A5C(self);
}
