// Engine unit .text 0x800E327C..0x800E4130: matrix-stack state object
// (24 functions). The object owns ten matrix stacks addressed by index:
// stack 0 at +0x450, stack 1 at +0x454 and a pointer to the remaining
// eight at +0x458. Each stack holds a count (+8), a capacity (+0xC) and
// a data pointer (+0x10) to 0x40-byte matrices. The +0x518 word is a
// dirty-flags word consumed by fn_800E3DC0. Reconstructed from the
// retail disassembly; every call's arguments were traced in the asm
// (several m2c draft arguments are leftover registers the callee does
// not read: fn_800A6E3C takes two matrix pointers, fn_800E34F4 one).
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_types.h"

#pragma auto_inline off

typedef igF32 Mtx34[3][4];

struct M44 {
    igF32 m[16];
};

struct MatrixStack {
    igU8 pad0[8];
    igS32 count;     // +8
    igS32 capacity;  // +0xC
    M44* data;       // +0x10
};

struct MatrixState {
    igU8 pad0[0x450];
    MatrixStack* stack0;    // +0x450
    MatrixStack* stack1;    // +0x454
    MatrixStack** stacks;   // +0x458, stacks[k] serves index k+2
    igU8 flag45C;           // +0x45C
    igU8 pad45D[0x23];
    igU8 flag480;           // +0x480
    igU8 pad481[3];
    igS32 field484;         // +0x484
    igS32 field488;         // +0x488
    igU8 pad48C[0x518 - 0x48C];
    igU32 dirty;            // +0x518
    igU8 pad51C[0x558 - 0x51C];
    igU8 flag558;           // +0x558
};

extern "C" {
extern igF32 lbl_801E74E8;  // 0.5f
extern igF32 lbl_801E74EC;  // 0.0f
extern igF32 lbl_801E74F0;  // 0.0f
extern igF32 lbl_801E74F4;  // 1.0f
extern igS8 lbl_8023B4D1;
extern igU8 lbl_8023B4D0;
extern igU8 lbl_8023B4D8;
extern igU8 lbl_8023B4D9;

extern void GXLoadPosMtxImm(Mtx34 mtx, igU32 id);
extern void GXLoadNrmMtxImm(Mtx34 mtx, igU32 id);
extern void GXLoadTexMtxImm(Mtx34 mtx, igU32 id, igS32 type);
extern void PSMTXIdentity(Mtx34 mtx);
extern igU32 PSMTXInverse(const Mtx34 src, Mtx34 inv);
extern void PSMTXTranspose(const Mtx34 src, Mtx34 dst);

extern void fn_800282F4(MatrixStack* stack, igS32 count, igS32 size);
extern void fn_800A6E3C(M44* dst, M44* src);
extern void fn_800DF858(void*, void*);
extern void fn_8013ED60(MatrixStack* stack, igS32 value);
extern void fn_8013EE54(MatrixStack* stack, igS32 value);
extern void GXSetProjection(M44* mtx, igS32 id);
extern void GXSetCurrentMtx(igS32 id);
extern void fn_800B33CC(MatrixState* self, igS32 value);
extern void fn_800E9928(MatrixState* self, igS32 index, igS32 value);
extern void fn_800E205C(MatrixState* self);
extern void fn_800E3190(MatrixState* self);
extern void fn_800E4148(MatrixState* self);
extern void fn_800E4254(MatrixState* self);
extern void fn_800E43A8(MatrixState* self, igS32 value);
extern void fn_800E43E0(MatrixState* self);
extern void fn_800E46A0(MatrixState* self);
extern void fn_800E4764(MatrixState* self);
extern void fn_800E48C0(MatrixState* self);
extern void fn_800E6248(MatrixState* self);
extern void fn_800E6308(MatrixState* self);
extern void fn_800E6714(MatrixState* self);
}

static inline void pushDuplicate(MatrixStack* stack) {
    igS32 count = stack->count;
    if (count == 0) {
        return;
    }
    if (count < stack->capacity) {
        stack->count = count + 1;
    } else {
        fn_800282F4(stack, count + 1, 0x40);
    }
    fn_800A6E3C(&stack->data[count], &stack->data[count - 1]);
}

static inline void pushMatrix(MatrixStack* stack, M44* src) {
    if (stack->count == 0) {
        igS32 count = stack->count;
        if (count < stack->capacity) {
            stack->count = count + 1;
        } else {
            fn_800282F4(stack, count + 1, 0x40);
        }
        fn_800A6E3C(&stack->data[count], src);
    } else {
        fn_800A6E3C(&stack->data[stack->count - 1], src);
    }
}

static inline void popStack(MatrixStack* stack, M44* out) {
    stack->count--;
    fn_800A6E3C(out, &stack->data[stack->count]);
}

static inline void copyTop(MatrixStack* stack, M44* out) {
    fn_800A6E3C(out, &stack->data[stack->count - 1]);
}

extern "C" igS32 fn_800E327C(MatrixState* self, igS32 index) {
    switch (index) {
    case 0:
        return self->stack0->capacity;
    case 1:
        return self->stack1->capacity;
    default:
        if (index >= 2 && index < 10) {
            return self->stacks[index - 2]->capacity;
        }
        return 0;
    }
}

extern "C" void fn_800E32D8(MatrixState* self, igS32 index) {
    switch (index) {
    case 0:
        pushDuplicate(self->stack0);
        break;
    case 1:
        pushDuplicate(self->stack1);
        break;
    default:
        if (index >= 2 && index < 10) {
            pushDuplicate(self->stacks[index - 2]);
        }
        break;
    }
}

// Loads the (0..2, 4..6, 8..10, 12..14) elements of a 4x4 matrix as a
// 3x4 GX matrix, loads it as the position matrix, then loads the
// transposed inverse as the normal matrix when the inverse exists.
extern "C" void fn_800E3438(M44* src) {
    Mtx34 mtx;
    Mtx34 inv;
    Mtx34 invT;
    mtx[0][0] = src->m[0];
    mtx[0][1] = src->m[4];
    mtx[0][2] = src->m[8];
    mtx[0][3] = src->m[12];
    mtx[1][0] = src->m[1];
    mtx[1][1] = src->m[5];
    mtx[1][2] = src->m[9];
    mtx[1][3] = src->m[13];
    mtx[2][0] = src->m[2];
    mtx[2][1] = src->m[6];
    mtx[2][2] = src->m[10];
    mtx[2][3] = src->m[14];
    GXLoadPosMtxImm(mtx, 0);
    GXSetCurrentMtx(0);
    if (PSMTXInverse(mtx, inv) == 1) {
        PSMTXTranspose(inv, invT);
        GXLoadNrmMtxImm(invT, 0);
    }
}

// Transposes the matrix, replaces its third row with half the
// difference of the third and fourth rows, and loads it through
// GXSetProjection with id 0 when the source's last element is zero,
// else id 1.
extern "C" void fn_800E34F4(M44* src) {
    M44 mtx;
    igS32 i;
    igS32 j;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            mtx.m[i * 4 + j] = src->m[j * 4 + i];
        }
    }
    for (i = 0; i < 4; i++) {
        mtx.m[8 + i] = (mtx.m[8 + i] - mtx.m[12 + i]) * lbl_801E74E8;
    }
    if (src->m[15] == lbl_801E74EC) {
        GXSetProjection(&mtx, 0);
    } else {
        GXSetProjection(&mtx, 1);
    }
}

extern "C" void fn_800E35FC(void* base, igS32 offset, igS8 value) {
    igU8* p = (igU8*)base + offset;
    p[0x503] = (igU8)value;
}

extern "C" igU8 fn_800E3608(void* base, igS32 offset) {
    igU8* p = (igU8*)base + offset;
    return p[0x503];
}

extern "C" void fn_800E3614(MatrixState* self, igS32 index) {
    switch (index) {
    case 0: {
        M44 tmp;
        popStack(self->stack0, &tmp);
        fn_800E34F4(&self->stack0->data[self->stack0->count - 1]);
        break;
    }
    case 1: {
        M44 tmp;
        popStack(self->stack1, &tmp);
        self->dirty |= 0x400;
        break;
    }
    default:
        if (index >= 2 && index < 10) {
            M44 tmp;
            popStack(self->stacks[index - 2], &tmp);
            self->dirty |= 0x40;
        }
        break;
    }
}

// Loads the identity matrix into every position and normal slot and
// the first ten texture slots.
extern "C" void fn_800E3720() {
    Mtx34 mtx;
    PSMTXIdentity(mtx);
    GXLoadPosMtxImm(mtx, 0);
    GXLoadPosMtxImm(mtx, 3);
    GXLoadPosMtxImm(mtx, 6);
    GXLoadPosMtxImm(mtx, 9);
    GXLoadPosMtxImm(mtx, 12);
    GXLoadPosMtxImm(mtx, 15);
    GXLoadPosMtxImm(mtx, 18);
    GXLoadPosMtxImm(mtx, 21);
    GXLoadPosMtxImm(mtx, 24);
    GXLoadPosMtxImm(mtx, 27);
    GXLoadNrmMtxImm(mtx, 0);
    GXLoadNrmMtxImm(mtx, 3);
    GXLoadNrmMtxImm(mtx, 6);
    GXLoadNrmMtxImm(mtx, 9);
    GXLoadNrmMtxImm(mtx, 12);
    GXLoadNrmMtxImm(mtx, 15);
    GXLoadNrmMtxImm(mtx, 18);
    GXLoadNrmMtxImm(mtx, 21);
    GXLoadNrmMtxImm(mtx, 24);
    GXLoadNrmMtxImm(mtx, 27);
    GXLoadTexMtxImm(mtx, 30, 0);
    GXLoadTexMtxImm(mtx, 33, 0);
    GXLoadTexMtxImm(mtx, 36, 0);
    GXLoadTexMtxImm(mtx, 39, 0);
    GXLoadTexMtxImm(mtx, 42, 0);
    GXLoadTexMtxImm(mtx, 45, 0);
    GXLoadTexMtxImm(mtx, 48, 0);
    GXLoadTexMtxImm(mtx, 51, 0);
    GXLoadTexMtxImm(mtx, 54, 0);
    GXLoadTexMtxImm(mtx, 57, 0);
}

extern "C" void fn_800E38D4(MatrixState* self) {
    if (self->flag558 != 0) {
        Mtx34 ident;
        PSMTXIdentity(ident);
        GXLoadPosMtxImm(ident, 0);
        GXLoadNrmMtxImm(ident, 0);
    } else {
        fn_800E3438(&self->stack1->data[self->stack1->count - 1]);
    }
    fn_800E34F4(&self->stack0->data[self->stack0->count - 1]);
    GXSetCurrentMtx(0);
    self->dirty &= ~0x400U;
}

extern "C" void fn_800E3978(MatrixState* self, igS32 index, M44* src) {
    if (lbl_8023B4D1 == 0) {
        lbl_8023B4D1 = 1;
        lbl_8023B4D0 = 1;
    }
    if (lbl_8023B4D0 != 0) {
        fn_800E3720();
        lbl_8023B4D0 = 0;
    }
    switch (index) {
    case 0:
        pushMatrix(self->stack0, src);
        self->dirty |= 0x400;
        break;
    case 1:
        pushMatrix(self->stack1, src);
        self->dirty |= 0x400;
        break;
    default:
        if (index >= 2 && index < 10) {
            pushMatrix(self->stacks[index - 2], src);
            self->dirty |= 0x40;
        }
        break;
    }
}

extern "C" void fn_800E3B9C(MatrixState* self, igS32 index, igS32 value) {
    switch (index) {
    case 0:
        fn_8013ED60(self->stack0, value);
        fn_800E34F4(&self->stack0->data[self->stack0->count - 1]);
        break;
    case 1:
        fn_8013ED60(self->stack1, value);
        self->dirty |= 0x400;
        break;
    default:
        if (index >= 2 && index < 10) {
            fn_8013ED60(self->stacks[index - 2], value);
            self->dirty |= 0x40;
        }
        break;
    }
}

extern "C" void fn_800E3C54(MatrixState* self, igS32 index, igS32 value) {
    switch (index) {
    case 0:
        fn_8013EE54(self->stack0, value);
        fn_800E34F4(&self->stack0->data[self->stack0->count - 1]);
        break;
    case 1:
        fn_8013EE54(self->stack1, value);
        self->dirty |= 0x400;
        break;
    default:
        if (index >= 2 && index < 10) {
            fn_8013EE54(self->stacks[index - 2], value);
            self->dirty |= 0x40;
        }
        break;
    }
}

extern "C" void fn_800E3D0C(MatrixState* self, igS32 index, M44* out) {
    switch (index) {
    case 0:
        copyTop(self->stack0, out);
        break;
    case 1:
        copyTop(self->stack1, out);
        break;
    default:
        if (index >= 2 && index < 10) {
            copyTop(self->stacks[index - 2], out);
        }
        break;
    }
}

extern "C" void fn_800E3DC0(MatrixState* self) {
    if ((self->dirty & 0x400) != 0) {
        self->dirty |= 0x40;
    }
    if ((self->dirty & 1) != 0) {
        fn_800E4764(self);
    }
    if ((self->dirty & 2) != 0) {
        fn_800E4148(self);
    }
    if ((self->dirty & 4) != 0) {
        fn_800E4254(self);
    }
    if ((self->dirty & 8) != 0) {
        fn_800E48C0(self);
    }
    if ((self->dirty & 0x10) != 0) {
        fn_800E43E0(self);
    }
    if ((self->dirty & 0x20) != 0) {
        fn_800E46A0(self);
    }
    if ((self->dirty & 0x400) != 0) {
        fn_800E38D4(self);
    }
    if ((self->dirty & 0x200) != 0) {
        fn_800E3190(self);
    }
    if ((self->dirty & 0x100) != 0) {
        fn_800E205C(self);
    }
    if ((self->dirty & 0x800) != 0) {
        fn_800E6308(self);
    }
    if ((self->dirty & 0x40) != 0) {
        fn_800E6714(self);
    }
    if ((self->dirty & 0x80) != 0) {
        fn_800E6248(self);
    }
    self->dirty = 0;
}

// Virtual slots are reached by byte offset into the vtable (the
// class vtable is far too large to model with dummies here).
static inline void vcall30C(MatrixState* self, igS32 a, igS32 b) {
    void** vt = *(void***)self;
    ((void (*)(MatrixState*, igS32, igS32))vt[0x30C / 4])(self, a, b);
}

static inline void vcall2D4(MatrixState* self, igS32 a, igS32 b, igS32 c, igS32 d, igF32 e, igF32 f) {
    void** vt = *(void***)self;
    ((void (*)(MatrixState*, igS32, igS32, igS32, igS32, igF32, igF32))vt[0x2D4 / 4])(self, a, b, c, d, e, f);
}

static inline void vcall2E0(MatrixState* self, igS32 a, igS32 b, igS32 c, igS32 d) {
    void** vt = *(void***)self;
    ((void (*)(MatrixState*, igS32, igS32, igS32, igS32))vt[0x2E0 / 4])(self, a, b, c, d);
}

static inline void vcall36C(MatrixState* self, igS32 a) {
    void** vt = *(void***)self;
    ((void (*)(MatrixState*, igS32))vt[0x36C / 4])(self, a);
}

static inline void vcall350(MatrixState* self, igS32 a) {
    void** vt = *(void***)self;
    ((void (*)(MatrixState*, igS32))vt[0x350 / 4])(self, a);
}

extern "C" void fn_800E3EF4(MatrixState* self) {
    vcall30C(self, 0, 4);
    vcall30C(self, 1, 4);
    vcall30C(self, 2, 4);
    vcall2D4(self, 0, 0, 0x280, 0x1E0, lbl_801E74F0, lbl_801E74F4);
    vcall2E0(self, 0, 0, 0x280, 0x1E0);
    vcall36C(self, 1);
    fn_800E43A8(self, 1);
    self->dirty = (igU32)-1;
    vcall350(self, -1);
}

extern "C" void fn_800E4010(MatrixState* self, void* arg) {
    igS32 i;
    fn_800DF858(self, arg);
    vcall36C(self, 1);
    for (i = 0; i < 0x10; i++) {
        fn_800E9928(self, i, 0);
    }
    fn_800B33CC(self, 1);
}

extern "C" void fn_800E4088(MatrixState* self, igU8 value) {
    igU8 v = value;
    if (lbl_8023B4D9 != 0) {
        v = 0;
    }
    if (self->flag45C != v) {
        self->flag45C = v;
        self->dirty |= 0x400;
    }
}

extern "C" igU8 fn_800E40C0(MatrixState* self) {
    return self->flag45C;
}

extern "C" void fn_800E40C8(MatrixState* self, igS8 value) {
    igS8 v = value;
    if (lbl_8023B4D8 != 0) {
        v = 0;
    }
    self->flag480 = (igU8)v;
    self->dirty |= 2;
}

extern "C" igU8 fn_800E40F0(MatrixState* self) {
    return self->flag480;
}

extern "C" void fn_800E40F8(MatrixState* self, igS32 value) {
    self->field484 = value;
    self->dirty |= 2;
}

extern "C" void fn_800E410C(MatrixState* self, igS32 value) {
    self->field488 = value;
    self->dirty |= 2;
}

extern "C" igS32 fn_800E4120(MatrixState* self) {
    return self->field484;
}

extern "C" igS32 fn_800E4128(MatrixState* self) {
    return self->field488;
}
