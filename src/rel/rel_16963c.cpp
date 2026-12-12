// REL unit .text 0x16963C..0x169810: fn_1_16963C stores a byte at
// self->0xC stream +0x10. fn_1_169648 resets the destination stream
// at self->0xC and bit-copies the source stream arg1 into it when it
// fits: aligned whole-byte bulk copy first, then masked partial
// bytes at the edges. The destination length advances by the copied
// bit count.
// Names are placeholders: only offsets and callees are verified from
// the retail code.
typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;
typedef signed char s8;

struct Rel16963CStream {
    u8 pad0[4];
    u8* f4;          // 0x04 byte buffer
    u32 f8;          // 0x08 capacity in bits
    u32 fC;          // 0x0C read bit position
    u32 f10;         // 0x10 write bit position
};

struct Rel16963CObj {
    u8 pad0[0xC];
    Rel16963CStream* fC;   // 0x0C
};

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
        s8 dstByte;\
        if (remaining < srcRoom) {\
            srcRoom = remaining;\
        }\
        if (srcRoom < chunk) {\
            chunk = srcRoom;\
        }\
        dstIdx = dstPos >> 3;\
        if (chunk == 8) {\
            dstByte = 0;\
        } else {\
            dstByte = (s8)(dst->f4[dstIdx] & ~(((1 << chunk) - 1) << dstOff));\
        }\
        dst->f4[dstIdx] = (u8)dstByte;\
        if (chunk == 8) {\
            dstByte = (s8)src->f4[(src->fC >> 3) + (srcPos >> 3)];\
        } else {\
            dstByte = (s8)(((1 << chunk) - 1) & (src->f4[(src->fC >> 3) + (srcPos >> 3)] >> srcOff));\
        }\
        srcPos += chunk;\
        dstPos += chunk;\
        dst->f4[dstIdx] = (u8)(dst->f4[dstIdx] | (dstByte << dstOff));\
        remaining -= chunk;\
    }\
    dst->f10 += count; \
} while (0)


extern "C" void fn_1_16963C(Rel16963CObj* self, s8 arg1) {
    *(u8*)((char*)self->fC + 0x10) = (u8)arg1;
}

extern "C" void fn_1_169648(Rel16963CObj* self, Rel16963CStream* src) {
    Rel16963CStream* dst = self->fC;
    dst->f10 = 0;
    dst->fC = 0;
    if (src != 0) {
        RELCOPYBITS(dst, src);
    }
}
