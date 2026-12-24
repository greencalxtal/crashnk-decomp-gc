// ig unit .text 0x800CF47C-0x800CFCFC: three one-field accessors and four
// "transform a strided array into an owner slot" loops (CF494, CF654, CF868, CFAC4).
// Each loop transforms src[i] (6 floats, stride from r6) by scale s into a
// 3-vector, then calls the owner's (or the object's) virtual and a setter.
#include "ig/ig_object.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))
#define VCALL(T, p, off) ((T)FLD(void*, FLD(void*, (p), 0), (off)))
#define ADDREF(p) do { void* _a = (void*)(p); if (_a) FLD(igU32, _a, 4) += 1; } while (0)
#define RELEASE(p) do { void* _r = (void*)(p); if (_r && !((FLD(igU32, _r, 4) -= 1) & 0x7FFFFF)) fn_800590E4((igObject*)_r); } while (0)

extern "C" void fn_800D6424(void* obj, igS32 idx, igF32 value);
extern "C" void fn_800D6454(void* obj, igS32 idx, void* buf);

typedef void (*FnIdxVec)(void* self, igU32 i, igF32* v);
typedef void (*FnIdxF)(void* self, igU32 i, igF32 f);
typedef void (*FnIdxBuf)(void* self, igU32 i, igF32* buf);

static igF32* srcAt(igU8* base, igU32 stride, igU32 i) {
    return (igF32*)(base + i * stride);
}

// v = (src[0]+src[3]*s, src[1]+src[4]*s, src[2]+src[5]*s), as the retail loops compute it.
static void xform3(igU8* base, igU32 stride, igU32 i, igF32 s, igF32* v) {
    igF32* src = srcAt(base, stride, i);
    v[0] = src[0] + src[3] * s;
    v[1] = src[1] + src[4] * s;
    v[2] = src[2] + src[5] * s;
}

extern "C" void fn_800CF47C(void* self, igF32 v) {
    FLD(igF32, self, 0x14) = v;
}

extern "C" void fn_800CF484(void* self, igF32 v) {
    FLD(igF32, self, 0x18) = v;
}

extern "C" igF32 fn_800CF48C(void* self) {
    return FLD(igF32, self, 0x14);
}

extern "C" void fn_800CF494(igU32 count, igU32 start, igU8* base, igU32 stride, void* obj, void* owner, igF32 s) {
    igU32 end = start + count;
    igU32 i;
    igF32 v[3];
    if (owner != 0) {
        ADDREF(obj);
        RELEASE(FLD(void*, owner, 0x18));
        FLD(void*, owner, 0x18) = obj;
        for (i = start; i < end; i++) {
            xform3(base, stride, i, s, v);
            VCALL(FnIdxVec, owner, 0x84)(owner, i, v);
        }
        RELEASE(FLD(void*, owner, 0x18));
        FLD(void*, owner, 0x18) = 0;
    } else {
        for (i = start; i < end; i++) {
            xform3(base, stride, i, s, v);
            VCALL(FnIdxVec, obj, 0x68)(obj, i, v);
        }
    }
}

extern "C" void fn_800CF654(igU32 count, igU32 start, igU8* base, igU32 stride, void* obj, void* owner, igF32 s) {
    igU32 end = start + count;
    igU32 i;
    igF32 v[3];
    if (owner != 0) {
        ADDREF(obj);
        RELEASE(FLD(void*, owner, 0x18));
        FLD(void*, owner, 0x18) = obj;
        for (i = start; i < end; i++) {
            igF32* src = srcAt(base, stride, i);
            igF32 t = src[21] + src[23] * s;
            xform3(base, stride, i, s, v);
            VCALL(FnIdxVec, owner, 0x84)(owner, i, v);
            fn_800D6424(owner, i, t);
        }
        RELEASE(FLD(void*, owner, 0x18));
        FLD(void*, owner, 0x18) = 0;
    } else {
        for (i = start; i < end; i++) {
            igF32* src = srcAt(base, stride, i);
            igF32 t = src[21] + src[23] * s;
            xform3(base, stride, i, s, v);
            VCALL(FnIdxVec, obj, 0x68)(obj, i, v);
            VCALL(FnIdxF, obj, 0xC8)(obj, i, t);
        }
    }
}

extern "C" void fn_800CF868(igU32 count, igU32 start, igU8* base, igU32 stride, void* obj, void* owner, igF32 s) {
    igU32 end = start + count;
    igU32 i;
    igF32 v[3];
    igF32 buf[2];
    if (owner != 0) {
        ADDREF(obj);
        RELEASE(FLD(void*, owner, 0x18));
        FLD(void*, owner, 0x18) = obj;
        for (i = start; i < end; i++) {
            igF32* src = srcAt(base, stride, i);
            buf[0] = src[21] + src[23] * s;
            buf[1] = src[22] + src[24] * s;
            xform3(base, stride, i, s, v);
            VCALL(FnIdxVec, owner, 0x84)(owner, i, v);
            fn_800D6454(owner, i, buf);
        }
        RELEASE(FLD(void*, owner, 0x18));
        FLD(void*, owner, 0x18) = 0;
    } else {
        for (i = start; i < end; i++) {
            igF32* src = srcAt(base, stride, i);
            buf[0] = src[21] + src[23] * s;
            buf[1] = src[22] + src[24] * s;
            xform3(base, stride, i, s, v);
            VCALL(FnIdxVec, obj, 0x68)(obj, i, v);
            VCALL(FnIdxBuf, obj, 0xD0)(obj, i, buf);
        }
    }
}

extern "C" void fn_800CFAC4(igU32 count, igU32 start, igU8* base, igU32 stride, void* obj, void* owner, igF32 s) {
    igU32 end = start + count;
    igU32 i;
    igF32 v[3];
    igF32 s2 = s * s;
    if (owner != 0) {
        ADDREF(obj);
        RELEASE(FLD(void*, owner, 0x18));
        FLD(void*, owner, 0x18) = obj;
        for (i = start; i < end; i++) {
            igF32* src = srcAt(base, stride, i);
            igF32 t = src[21] + src[23] * s + src[25] * s2;
            xform3(base, stride, i, s, v);
            VCALL(FnIdxVec, owner, 0x84)(owner, i, v);
            fn_800D6424(owner, i, t);
        }
        RELEASE(FLD(void*, owner, 0x18));
        FLD(void*, owner, 0x18) = 0;
    } else {
        for (i = start; i < end; i++) {
            igF32* src = srcAt(base, stride, i);
            igF32 t = src[21] + src[23] * s + src[25] * s2;
            xform3(base, stride, i, s, v);
            VCALL(FnIdxVec, obj, 0x68)(obj, i, v);
            VCALL(FnIdxF, obj, 0xC8)(obj, i, t);
        }
    }
}
