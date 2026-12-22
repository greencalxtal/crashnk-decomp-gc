// Key-framed transform sequence (.text 0x801079C0..0x801087B4).
#ifndef IG_A_801079C0_H
#define IG_A_801079C0_H

#include "ig/ig_types.h"

typedef igU8 u8;
typedef igS8 s8;
typedef igU16 u16;
typedef igS32 s32;
typedef igU32 u32;
typedef igS64 s64;
typedef igF32 f32;

struct Vec3f;
struct Vec4f;
struct IgMatrix;

struct IgDataList { // +0x08 element count, +0x10 elements
    u8 _00[8];
    s32 count;
    u8 _0C[4];
    void* data;
};

struct IgRefCounted {
    u8 _00[4];
    u32 refCount;
};

// Retail vtable: offset 0x80 getCount, 0x9C getTime, 0xAC..0xB4 samplers.
struct IgSequence {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual s32 getCount();
    virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36();
    virtual s64 getTime(s32 index);
    virtual void v38(); virtual void v39(); virtual void v40();
    virtual void getPosition(s32 index, Vec3f* out);
    virtual void samplePosition(f32 t, Vec3f* out, s32 i0, s32 i1);
    virtual void sampleRotation(f32 t, Vec4f* out, s32 i0, s32 i1);

    u8 _04[4];
    IgRefCounted* positions; // 0x08 (IgDataList of u16[3])
    IgDataList* rotations;   // 0x0C (u16[4])
    IgDataList* keys;        // 0x10 (u16 packed times)
    f32 positionBias;        // 0x14
    f32 positionScale;       // 0x18
    f32 rotationBias;        // 0x1C
    f32 rotationScale;       // 0x20
    u8 _24[4];
    s64 duration;            // 0x28
    s32 wrapMode;            // 0x30
    s32 cursor;              // 0x34
    u8 flags;                // 0x38: 1 position, 2 rotation
    u8 positionInterp;       // 0x39
    u8 rotationInterp;       // 0x3A
};

struct Vec3f { f32 x, y, z; };
struct Vec4f { f32 x, y, z, w; };

extern "C" void fn_80107AD4(IgSequence* self, s32 index, Vec4f* out);
extern "C" void fn_80107C54(IgSequence* self, u8* before, u8* after, s32* i0, s32* i1, f32* num, f32* den, s64 time);
extern "C" void fn_80108138(IgSequence* self, s64 time, s32* i0, s32* i1, f32* num, f32* den);

#endif
