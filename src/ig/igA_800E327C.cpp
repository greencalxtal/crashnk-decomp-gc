// Engine unit .text 0x800E327C..0x800E4130: matrix-stack helpers of the
// graphics context (the object whose matrix lists live at +0x450/+0x454 and
// the eight stack pointers at +0x458, dirty flags at +0x518) - stack
// capacity query, duplicate-top push, pop, set-top, load-top, reset of all
// GX matrices, the dirty-flag dispatcher, the reset sequence and the small
// field setters/getters at +0x45C/+0x480/+0x484/+0x488 (24 functions).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine (GC/2.7).

#include "ig/ig_types.h"

typedef igF32 f32;
typedef igS32 s32;
typedef igU32 u32;

struct M44 {
    f32 m[16];
};

// Matrix list header (igContainer shape): element count at +8, capacity at
// +0xC, element storage at +0x10; elements are 0x40-byte matrices.
struct MtxList {
    void* _00;
    s32 _04;
    s32 count;
    s32 capacity;
    M44* data;
};

struct GfxCtx {
    igU8 _00[0x450];
    MtxList* stack0;   // +0x450
    MtxList* stack1;   // +0x454
    MtxList** stacks;  // +0x458, eight more stacks
    igU8 field45C;     // +0x45C
    igU8 _45D[0x480 - 0x45D];
    igS8 field480;     // +0x480
    igU8 _481[0x484 - 0x481];
    s32 field484;      // +0x484
    s32 field488;      // +0x488
    igU8 _48C[0x503 - 0x48C];
    igU8 field503;     // +0x503
    igU8 _504[0x518 - 0x504];
    s32 dirty;         // +0x518, pending-update flags
    igU8 _51C[0x558 - 0x51C];
    igU8 field558;     // +0x558
};

// Element reached through a base + byte offset, byte field at +0x503.
struct ByteElem {
    igU8 _00[0x503];
    igU8 value;
};

extern "C" {
extern f32 lbl_801E74E8;  // 0.5f
extern f32 lbl_801E74EC;  // 0.0f
extern f32 lbl_801E74F0;  // 0.0f
extern f32 lbl_801E74F4;  // 1.0f
extern igU8 lbl_8023B4D0;
extern igS8 lbl_8023B4D1;
extern igU8 lbl_8023B4D8;
extern igU8 lbl_8023B4D9;

extern void fn_800282F4(MtxList* list, s32 count, s32 elementSize);
extern void fn_800A6E3C(M44* dst, M44* src);
extern void fn_800DF858(void* self, void* arg);
extern void fn_8013ED60(MtxList* list, void* arg);
extern void fn_8013EE54(MtxList* list, void* arg);
extern void GXSetProjection(M44* mtx, s32 mode);
extern void GXSetCurrentMtx(s32 arg);
extern void fn_800B33CC(void* self, s32 arg);
extern void fn_800E9928(void* self, s32 index, igU8 value);
extern void fn_800E4764(GfxCtx* self);
extern void fn_800E4148(GfxCtx* self);
extern void fn_800E4254(GfxCtx* self);
extern void fn_800E48C0(GfxCtx* self);
extern void fn_800E43E0(GfxCtx* self);
extern void fn_800E46A0(GfxCtx* self);
extern void fn_800E3190(GfxCtx* self);
extern void fn_800E205C(GfxCtx* self);
extern void fn_800E6308(GfxCtx* self);
extern void fn_800E6714(GfxCtx* self);
extern void fn_800E6248(GfxCtx* self);
extern void fn_800E43A8(GfxCtx* self, s32 arg);

extern void GXLoadPosMtxImm(f32* mtx, u32 id);
extern void GXLoadNrmMtxImm(f32* mtx, u32 id);
extern void GXLoadTexMtxImm(f32* mtx, u32 id, s32 type);
extern void PSMTXIdentity(f32* mtx);
extern u32 PSMTXInverse(const f32* src, f32* inv);
extern void PSMTXTranspose(const f32* src, f32* dst);
}

// Grow the list by one element (fn_800282F4 sets the new count itself).
static inline void growOne(MtxList* list, s32 count) {
    if (count < list->capacity)
        list->count = count + 1;
    else
        fn_800282F4(list, count + 1, 0x40);
}

// Capacity of the selected stack, 0 when there is no such stack.
extern "C" s32 fn_800E327C(GfxCtx* self, s32 which) {
    switch (which) {
    case 0:
        return self->stack0->capacity;
    case 1:
        return self->stack1->capacity;
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
        return self->stacks[which - 2]->capacity;
    default:
        return 0;
    }
}

extern "C" void fn_800E32D8(GfxCtx* self, s32 which) {
    s32 count;
    MtxList* list;
    switch (which) {
    case 0:
        list = self->stack0;
        count = list->count;
        if (count != 0) {
            growOne(list, count);
            fn_800A6E3C(&list->data[count], &list->data[count - 1]);
        }
        break;
    case 1:
        list = self->stack1;
        count = list->count;
        if (count != 0) {
            growOne(list, count);
            fn_800A6E3C(&list->data[count], &list->data[count - 1]);
        }
        break;
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
        list = self->stacks[which - 2];
        count = list->count;
        if (count != 0) {
            growOne(list, count);
            fn_800A6E3C(&list->data[count], &list->data[count - 1]);
        }
        break;
    default:
        break;
    }
}

// Load matrix `src` (4x3 part) as position matrix 0 and its inverse
// transpose as normal matrix 0.
#pragma dont_inline on
extern "C" void fn_800E3438(M44* src) {
    f32 dst[12];
    f32 inv[12];
    f32 tmp[12];

    dst[0] = src->m[0];
    dst[4] = src->m[1];
    dst[8] = src->m[2];
    dst[1] = src->m[4];
    dst[5] = src->m[5];
    dst[9] = src->m[6];
    dst[2] = src->m[8];
    dst[6] = src->m[9];
    dst[10] = src->m[10];
    dst[3] = src->m[12];
    dst[7] = src->m[13];
    dst[11] = src->m[14];
    GXLoadPosMtxImm(dst, 0);
    GXSetCurrentMtx(0);
    if (PSMTXInverse(dst, inv) == 1) {
        PSMTXTranspose(inv, tmp);
        GXLoadNrmMtxImm(tmp, 0);
    }
}
#pragma dont_inline reset

// Transpose `src`, pull the last column halfway back, and load it.
#pragma dont_inline on
extern "C" void fn_800E34F4(M44* src) {
    M44 dst;
    s32 i;
    s32 j;
    f32 d0;
    f32 d1;
    f32 d2;
    f32 d3;

    for (i = 0; i < 4; i++) {
        f32* drow = &dst.m[i * 4];
        const f32* s = &src->m[i];
        for (j = 0; j < 4; j++) {
            *drow++ = *s;
            s += 4;
        }
    }
    {
        f32 half = lbl_801E74E8;
        d0 = dst.m[8] - dst.m[12];
        d1 = dst.m[9] - dst.m[13];
        dst.m[8] = d0;
        dst.m[9] = d1;
        d2 = dst.m[10] - dst.m[14];
        d3 = dst.m[11] - dst.m[15];
        dst.m[10] = d2;
        dst.m[11] = d3;
        dst.m[8] = d0 * half;
        dst.m[9] = d1 * half;
        dst.m[10] = d2 * half;
        dst.m[11] = d3 * half;
    }
    if (lbl_801E74EC == src->m[15])
        GXSetProjection(&dst, 0);
    else
        GXSetProjection(&dst, 1);
}
#pragma dont_inline reset

// Byte at base + offset + 0x503 (retail element accessors).
extern "C" void fn_800E35FC(char* base, s32 offset, igU8 value) {
    ByteElem* elem = (ByteElem*)(base + offset);
    elem->value = value;
}

extern "C" igU8 fn_800E3608(char* base, s32 offset) {
    ByteElem* elem = (ByteElem*)(base + offset);
    return elem->value;
}

extern "C" void fn_800E3614(GfxCtx* self, s32 which) {
    switch (which) {
    case 0: {
        M44 tmp;
        MtxList* list = self->stack0;
        list->count -= 1;
        fn_800A6E3C(&tmp, &list->data[list->count]);
        fn_800E34F4(&self->stack0->data[self->stack0->count - 1]);
        break;
    }
    case 1: {
        M44 tmp;
        MtxList* list = self->stack1;
        list->count -= 1;
        fn_800A6E3C(&tmp, &list->data[list->count]);
        self->dirty |= 0x400;
        break;
    }
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9: {
        M44 tmp;
        MtxList* list = self->stacks[which - 2];
        list->count -= 1;
        fn_800A6E3C(&tmp, &list->data[list->count]);
        self->dirty |= 0x40;
        break;
    }
    default:
        break;
    }
}

// Reset every GX matrix slot to the identity.
#pragma dont_inline on
extern "C" void fn_800E3720() {
    f32 mtx[12];

    PSMTXIdentity(mtx);
    GXLoadPosMtxImm(mtx, 0);
    GXLoadPosMtxImm(mtx, 3);
    GXLoadPosMtxImm(mtx, 6);
    GXLoadPosMtxImm(mtx, 9);
    GXLoadPosMtxImm(mtx, 0xC);
    GXLoadPosMtxImm(mtx, 0xF);
    GXLoadPosMtxImm(mtx, 0x12);
    GXLoadPosMtxImm(mtx, 0x15);
    GXLoadPosMtxImm(mtx, 0x18);
    GXLoadPosMtxImm(mtx, 0x1B);
    GXLoadNrmMtxImm(mtx, 0);
    GXLoadNrmMtxImm(mtx, 3);
    GXLoadNrmMtxImm(mtx, 6);
    GXLoadNrmMtxImm(mtx, 9);
    GXLoadNrmMtxImm(mtx, 0xC);
    GXLoadNrmMtxImm(mtx, 0xF);
    GXLoadNrmMtxImm(mtx, 0x12);
    GXLoadNrmMtxImm(mtx, 0x15);
    GXLoadNrmMtxImm(mtx, 0x18);
    GXLoadNrmMtxImm(mtx, 0x1B);
    GXLoadTexMtxImm(mtx, 0x1E, 0);
    GXLoadTexMtxImm(mtx, 0x21, 0);
    GXLoadTexMtxImm(mtx, 0x24, 0);
    GXLoadTexMtxImm(mtx, 0x27, 0);
    GXLoadTexMtxImm(mtx, 0x2A, 0);
    GXLoadTexMtxImm(mtx, 0x2D, 0);
    GXLoadTexMtxImm(mtx, 0x30, 0);
    GXLoadTexMtxImm(mtx, 0x33, 0);
    GXLoadTexMtxImm(mtx, 0x36, 0);
    GXLoadTexMtxImm(mtx, 0x39, 0);
}
#pragma dont_inline reset

#pragma dont_inline on
extern "C" void fn_800E38D4(GfxCtx* self) {
    f32 mtx[12];

    if (self->field558 != 0) {
        PSMTXIdentity(mtx);
        GXLoadPosMtxImm(mtx, 0);
        GXLoadNrmMtxImm(mtx, 0);
    } else {
        fn_800E3438(&self->stack1->data[self->stack1->count - 1]);
    }
    fn_800E34F4(&self->stack0->data[self->stack0->count - 1]);
    GXSetCurrentMtx(0);
    self->dirty &= ~0x400;
}
#pragma dont_inline reset

extern "C" void fn_800E3978(GfxCtx* self, s32 which, M44* mtx) {
    MtxList* list;
    s32 count;
    if (lbl_8023B4D1 == 0) {
        lbl_8023B4D1 = 1;
        lbl_8023B4D0 = 1;
    }
    if (lbl_8023B4D0 != 0) {
        fn_800E3720();
        lbl_8023B4D0 = 0;
    }
    switch (which) {
    case 0:
        list = self->stack0;
        if (list->count == 0) {
            count = list->count;
            growOne(list, count);
            fn_800A6E3C(&list->data[count], mtx);
        } else {
            fn_800A6E3C(&list->data[list->count - 1], mtx);
        }
        self->dirty |= 0x400;
        break;
    case 1:
        list = self->stack1;
        if (list->count == 0) {
            count = list->count;
            growOne(list, count);
            fn_800A6E3C(&list->data[count], mtx);
        } else {
            fn_800A6E3C(&list->data[list->count - 1], mtx);
        }
        self->dirty |= 0x400;
        break;
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
        list = self->stacks[which - 2];
        if (list->count == 0) {
            count = list->count;
            growOne(list, count);
            fn_800A6E3C(&list->data[count], mtx);
        } else {
            fn_800A6E3C(&list->data[list->count - 1], mtx);
        }
        self->dirty |= 0x40;
        break;
    default:
        break;
    }
}

extern "C" void fn_800E3B9C(GfxCtx* self, s32 which, void* arg) {
    switch (which) {
    case 0:
        fn_8013ED60(self->stack0, arg);
        fn_800E34F4(&self->stack0->data[self->stack0->count - 1]);
        break;
    case 1:
        fn_8013ED60(self->stack1, arg);
        self->dirty |= 0x400;
        break;
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
        fn_8013ED60(self->stacks[which - 2], arg);
        self->dirty |= 0x40;
        break;
    default:
        break;
    }
}

extern "C" void fn_800E3C54(GfxCtx* self, s32 which, void* arg) {
    switch (which) {
    case 0:
        fn_8013EE54(self->stack0, arg);
        fn_800E34F4(&self->stack0->data[self->stack0->count - 1]);
        break;
    case 1:
        fn_8013EE54(self->stack1, arg);
        self->dirty |= 0x400;
        break;
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
        fn_8013EE54(self->stacks[which - 2], arg);
        self->dirty |= 0x40;
        break;
    default:
        break;
    }
}

extern "C" void fn_800E3D0C(GfxCtx* self, s32 which, M44* out) {
    switch (which) {
    case 0:
        fn_800A6E3C(out, &self->stack0->data[self->stack0->count - 1]);
        break;
    case 1:
        fn_800A6E3C(out, &self->stack1->data[self->stack1->count - 1]);
        break;
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
        fn_800A6E3C(out, &self->stacks[which - 2]->data[self->stacks[which - 2]->count - 1]);
        break;
    default:
        break;
    }
}

extern "C" void fn_800E3DC0(GfxCtx* self) {
    s32 dirty = self->dirty;

    if (dirty & 0x400)
        self->dirty = dirty | 0x40;
    if (self->dirty & 1)
        fn_800E4764(self);
    if (self->dirty & 2)
        fn_800E4148(self);
    if (self->dirty & 4)
        fn_800E4254(self);
    if (self->dirty & 8)
        fn_800E48C0(self);
    if (self->dirty & 0x10)
        fn_800E43E0(self);
    if (self->dirty & 0x20)
        fn_800E46A0(self);
    if (self->dirty & 0x400)
        fn_800E38D4(self);
    if (self->dirty & 0x200)
        fn_800E3190(self);
    if (self->dirty & 0x100)
        fn_800E205C(self);
    if (self->dirty & 0x800)
        fn_800E6308(self);
    if (self->dirty & 0x40)
        fn_800E6714(self);
    if (self->dirty & 0x80)
        fn_800E6248(self);
    self->dirty = 0;
}

typedef void (*VFunc2)(void* self, s32 a, s32 b);
typedef void (*VFunc4)(void* self, s32 a, s32 b, s32 c, s32 d);
typedef void (*VFunc6F)(void* self, s32 a, f32 e, s32 b, f32 f, s32 c, s32 d);
typedef void (*VFunc1)(void* self, s32 a);

#define VT(self, offset) (*(void***)self)[offset / 4]

extern "C" void fn_800E3EF4(GfxCtx* self) {
    ((VFunc2)VT(self, 0x30C))(self, 0, 4);
    ((VFunc2)VT(self, 0x30C))(self, 1, 4);
    ((VFunc2)VT(self, 0x30C))(self, 2, 4);
    ((VFunc6F)VT(self, 0x2D4))(self, 0, lbl_801E74F0, 0, lbl_801E74F4, 0x280, 0x1E0);
    ((VFunc4)VT(self, 0x2E0))(self, 0, 0, 0x280, 0x1E0);
    ((VFunc1)VT(self, 0x36C))(self, 1);
    fn_800E43A8(self, 1);
    self->dirty = -1;
    ((VFunc1)VT(self, 0x350))(self, -1);
}

extern "C" void fn_800E4010(GfxCtx* self, void* arg) {
    s32 i;

    fn_800DF858(self, arg);
    ((VFunc1)VT(self, 0x36C))(self, 1);
    for (i = 0; i < 0x10; i++)
        fn_800E9928(self, i, 0);
    fn_800B33CC(self, 1);
}

#undef VT

extern "C" void fn_800E4088(GfxCtx* self, igU8 value) {
    if (lbl_8023B4D9 != 0)
        value = 0;
    if (self->field45C != value) {
        self->field45C = value;
        self->dirty |= 0x400;
    }
}

extern "C" igU8 fn_800E40C0(GfxCtx* self) {
    return self->field45C;
}

extern "C" void fn_800E40C8(GfxCtx* self, igS8 value) {
    if (lbl_8023B4D8 != 0)
        value = 0;
    self->field480 = value;
    self->dirty |= 2;
}

extern "C" igU8 fn_800E40F0(GfxCtx* self) {
    return (igU8)self->field480;
}

extern "C" void fn_800E40F8(GfxCtx* self, s32 value) {
    self->field484 = value;
    self->dirty |= 2;
}

extern "C" void fn_800E410C(GfxCtx* self, s32 value) {
    self->field488 = value;
    self->dirty |= 2;
}

extern "C" s32 fn_800E4120(GfxCtx* self) {
    return self->field484;
}

extern "C" s32 fn_800E4128(GfxCtx* self) {
    return self->field488;
}
