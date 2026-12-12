// REL unit .text 0x169D44..0x16A190: fn_1_169D44 is a float
// attenuation curve between two points (byte flag at arg0+0xC
// forces 1.0; null arg1 compares the squared distance against
// arg0+0x1C squared; time delta >= 0x7D0 also forces 1.0), returning
// (1 - clamp01(distSq / r0Sq)) * clamp01(pointDistSq / r1Sq).
// fn_1_169E50 bit-copies arg1's stream into the current stream at
// arg0+0x28 when the tag at arg0+0x2C matches, else resets that
// stream through slot 0xC of arg0+4, retags, and copies; a null
// current stream only calls slot 0xC.
// Names are placeholders: only offsets, symbols and callees are verified
// from the retail code.
typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;
typedef float f32;

struct Rel169D44Stream {
    u8 pad0[4];
    u8* f4;
    u32 f8;
    u32 fC;
    u32 f10;
};

struct Rel169D44Obj {
    u8 pad0[0xC];
    u8 fC;
    u8 padD[2];
    f32 f10;         // 0x10? (see below)
    f32 f14;         // 0x14
    f32 f18;         // 0x18
    f32 f1C;         // 0x1C
    f32 f20;         // 0x20
    u8 pad24[4];
    Rel169D44Stream* f28;   // 0x28
    u32 f2C;                // 0x2C
    u8 pad30[0x1C];
    void* f4C_holder;
};

struct Rel169D44Point {
    u8 pad0[0xC];
    f32 fC;          // 0x0C
    f32 f10;         // 0x10
    f32 f14;         // 0x14
    s32 f18;         // 0x18
};

typedef void (*Rel169D44SlotC)(void* obj, void* arg);
typedef void (*Rel169D44SlotC1)(void* obj);

#define RELCOPYBITS(dst, src) do { \
    u32 count = src->f10 - src->fC;\
    u32 dstPos;\
    u32 srcPos;\
    u32 remaining;\
    if ((dst->f10 + count) > dst->f8) {\
        return;\
    }\
    dstPos = dst->f10;\
    srcPos = src->fC & 7;\
    remaining = count;\
    if ((dstPos & 7) == 0 && (srcPos & 7) == 0 && (count >> 3) != 0) {\
        u32 nbytes = count >> 3;\
        u32 i;\
        u8* dstBytes = dst->f4 + (dstPos >> 3);\
        u8* srcBytes = src->f4 + (src->fC >> 3);\
        for (i = 0; i < nbytes; i++) {\
            *dstBytes++ = *srcBytes++;\
        }\
        dstPos += nbytes * 8;\
        srcPos += nbytes * 8;\
        remaining = count & 7;\
    }\
    while (remaining != 0) {\
        u32 srcOff = srcPos & 7;\
        u32 dstOff = dstPos & 7;\
        u32 srcRoom = 8 - srcOff;\
        u32 dstRoom = 8 - dstOff;\
        u32 chunk = dstRoom;\
        u32 dstIdx;\
        u8 dstByte;\
        u8 srcByte;\
        if (remaining < srcRoom) {\
            srcRoom = remaining;\
        }\
        if (srcRoom < chunk) {\
            chunk = srcRoom;\
        }\
        dstIdx = dstPos >> 3;\
        if (chunk == 8) {\
            dst->f4[dstIdx] = 0;\
        } else {\
            dst->f4[dstIdx] = (u8)(dst->f4[dstIdx] & ~(((1 << chunk) - 1) << dstOff));\
        }\
        if (chunk == 8) {\
            srcByte = src->f4[(src->fC >> 3) + (srcPos >> 3)];\
        } else {\
            srcByte = (u8)(((1 << chunk) - 1) & (src->f4[(src->fC >> 3) + (srcPos >> 3)] >> srcOff));\
        }\
        srcPos += chunk;\
        dstPos += chunk;\
        dst->f4[dstIdx] = (u8)(dst->f4[dstIdx] | (srcByte << dstOff));\
        remaining -= chunk;\
    }\
    dst->f10 += count; \
} while (0)


extern "C" f32 fn_1_169D44(Rel169D44Obj* self, Rel169D44Point* arg1, s32 arg2, f32 farg0) {
    f32 t;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 a;
    f32 b;
    if (self->fC != 0) {
        return 1.0f;
    }
    if (arg1 == 0) {
        t = self->f1C;
        if (farg0 < t * t) {
            return 1.0f;
        }
        return 0.0f;
    }
    if (farg0 < 0.0001f) {
        return 1.0f;
    }
    if ((u32)(arg2 - arg1->f18) >= 0x7D0) {
        return 1.0f;
    }
    a = farg0 / (self->f1C * self->f1C);
    dx = self->f10 - arg1->fC;
    dy = self->f18 - arg1->f14;
    dz = self->f14 - arg1->f10;
    if (a < 1.0f) {
    } else {
        a = 1.0f;
    }
    b = ((dy * dy) + ((dx * dx) + (dz * dz))) / (self->f20 * self->f20);
    if (b < 1.0f) {
    } else {
        b = 1.0f;
    }
    return (1.0f - a) * b;
}

extern "C" void fn_1_169E50(void* selfVoid, Rel169D44Stream* arg1, u32 arg2) {
    Rel169D44Obj* self = (Rel169D44Obj*)selfVoid;
    void* holder;
    Rel169D44Stream* cur = self->f28;
    if (cur != 0) {
        if (arg2 == self->f2C) {
            RELCOPYBITS(arg1, cur);
        } else {
            cur->f10 = 0;
            cur->fC = 0;
            holder = *(void**)((char*)self + 4);
            ((Rel169D44SlotC)(*(void***)holder)[0xC / 4])(holder, cur);
            self->f2C = arg2;
            RELCOPYBITS(arg1, cur);
        }
    } else {
        holder = *(void**)((char*)self + 4);
        ((Rel169D44SlotC1)(*(void***)holder)[0xC / 4])(holder);
    }
}
