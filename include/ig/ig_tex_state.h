#ifndef IG_TEX_STATE_H
#define IG_TEX_STATE_H

/* Texture entries and per-stage texture state of the GX render context, shared
 * by the units carved from 0x800E8744..0x800E94B0. Offsets come from the retail
 * code; src/ig/igA_800E61A4.cpp holds the wider view of the same context. */

#include "ig/ig_object.h"

/* Unused vtable slots, named by byte offset as in ig_vtable.h. */
#define IG_SLOTS4(p) \
    virtual void p##0(); virtual void p##4(); virtual void p##8(); virtual void p##C();
#define IG_SLOTS16(p) IG_SLOTS4(p##0) IG_SLOTS4(p##1) IG_SLOTS4(p##2) IG_SLOTS4(p##3)
#define IG_SLOTS16B(p) IG_SLOTS4(p##4) IG_SLOTS4(p##5) IG_SLOTS4(p##6) IG_SLOTS4(p##7)
#define IG_SLOTS16C(p) IG_SLOTS4(p##8) IG_SLOTS4(p##9) IG_SLOTS4(p##A) IG_SLOTS4(p##B)
#define IG_SLOTS16D(p) IG_SLOTS4(p##C) IG_SLOTS4(p##D) IG_SLOTS4(p##E) IG_SLOTS4(p##F)
#define IG_SLOTS64(p) IG_SLOTS16(p) IG_SLOTS16B(p) IG_SLOTS16C(p) IG_SLOTS16D(p)

/* igObject ends at slot 0x4C; both classes below only view retail objects. */
class TexImage : public igObject {
public:
    virtual void copyFrom(TexImage* src, igS32 deep);                      // 0x50
    virtual void v0x054();
    virtual void scaleFrom(igS32 width, igS32 height, TexImage* src);      // 0x58
    virtual void halveFrom(TexImage* src);                                 // 0x5C
    IG_SLOTS4(v0x06)
    virtual void v0x070();
    virtual void v0x074();
    virtual void v0x078();
    virtual void v0x07C();

    igS32 width;      // +0x08
    igS32 height;     // +0x0C
    igS32 depth;      // +0x10
    igS32 _14;
    igS32 pixelType;  // +0x18
    igU8 _1C[0x10];
    igS32 format;     // +0x2C, key of the lbl_80212A58 table
};

/* igRef with the assignment used by the texture code. */
class TexImageRef : public igRef<TexImage> {
public:
    TexImageRef(TexImage* p) : igRef<TexImage>(p) {}
    void set(TexImage* p) {
        if (p)
            p->addRef();
        if (_p)
            _p->release();
        _p = p;
    }
};

struct TexEntry {
    igS32 format;         // +0x00, >= 0x10000 for the second size table
    igS32 gxFormat;       // +0x04
    igS32 magFilter;      // +0x08
    igS32 minFilter;      // +0x0C
    igS32 wrapS;          // +0x10
    igS32 wrapT;          // +0x14
    igS32 kind;           // +0x18
    igS32 mipmap;         // +0x1C, nonzero: derive the level count
    igS32 width;          // +0x20
    igS32 height;         // +0x24
    igS32 depth;          // +0x28
    igU8 _2C[4];
    TexImageRef image;    // +0x30
    void* data;           // +0x34
    TexImageRef* mips;    // +0x38, levels 1..
    igU32 levels;         // +0x3C
    igU8 _40[8];
    igS32 mapId;          // +0x48
    igU8 texObj[0x20];    // +0x4C, GXTexObj
    igU8 tlutObj[0x1C];   // +0x6C, GXTlutObj
    igU32 dirty;          // +0x88, bit n = level n, 0x400 image, 0x800 sampler
    igObject* palette;    // +0x8C
    void* paletteData;    // +0x90
    igS32 channelFormat;  // +0x94, class of the channel bit depths
    igU32 stamp;          // +0x98
    igU8 channelBits[4];  // +0x9C, r g b a
    igU8 ownsPalette;     // +0xA0
    igU8 indexed;         // +0xA1
    igU8 _A2[2];
};

/* Row of the format table lbl_80212A58. */
struct TexFormatInfo {
    igS32 format;       // +0x00
    igS32 imageFormat;  // +0x04
    igS32 gxFormat;     // +0x08
    igU8 indexed;       // +0x0C
    igU8 native;        // +0x0D
    igS32 palette;      // +0x10, -1 or index of a fixed palette
};

struct TexEntryPool {
    igU16 count;       // +0x00
    igU16 freeCap;     // +0x02
    igU16 freeCount;   // +0x04
    igU16* freeList;   // +0x08
    TexEntry* tex;     // +0x0C
};

/* Field of an entry by byte offset: retail adds index * size + offset before
 * the base, which a plain tex[idx].field does not give. */
#define TEX_FIELD(T, pool, idx, field) \
    (*(T*)((char*)(pool)->tex + (idx) * (igS32)sizeof(TexEntry) + IG_OFFSETOF(TexEntry, field)))

struct RenderTarget {
    igS32 width;      // +0x00
    igS32 height;     // +0x04
    igU8 _08[0x1C];
    TexEntry* tex;    // +0x24
    igS32 texIdx;     // +0x28
};

struct RenderTargetList {
    igU8 _00[0x0C];
    RenderTarget* items;  // +0x0C
};

class TexState : public igObject {
public:
    IG_SLOTS4(v0x05) IG_SLOTS4(v0x06) IG_SLOTS4(v0x07)
    IG_SLOTS16C(v0x0) IG_SLOTS16D(v0x0)
    IG_SLOTS16(v0x1) IG_SLOTS16B(v0x1) IG_SLOTS16C(v0x1)
    IG_SLOTS4(v0x1C) IG_SLOTS4(v0x1D) IG_SLOTS4(v0x1E)
    virtual void v0x1F0();
    virtual void v0x1F4();
    virtual void releaseEntry(igS32 idx);                                  // 0x1F8
    virtual void v0x1FC();
    virtual void v0x200();
    virtual igS32 setImage(igS32 idx, TexImage* image, igU32 level);       // 0x204
    virtual void v0x208();
    virtual void v0x20C();
    IG_SLOTS4(v0x21) IG_SLOTS4(v0x22) IG_SLOTS4(v0x23)
    IG_SLOTS16B(v0x2) IG_SLOTS16C(v0x2) IG_SLOTS16D(v0x2)
    IG_SLOTS64(v0x3)
    IG_SLOTS4(v0x40) IG_SLOTS4(v0x41) IG_SLOTS4(v0x42)
    virtual void v0x430();
    virtual void v0x434();
    virtual void setCoordSource(igS32 stage, igS32 source);                // 0x438
    virtual igS32 getCoordSource(igS32 stage);                             // 0x43C
    virtual void setColorIn(igS32 stage, igS32 a, igS32 b, igS32 c, igS32 d);  // 0x440
    virtual void v0x444();
    virtual void v0x448();
    virtual void v0x44C();
    virtual void setColorOp(igS32 stage, igS32 bias, igS32 scale, igS32 op, igU8 clamp);  // 0x450
    virtual void v0x454();
    virtual void setAlphaIn(igS32 stage, igS32 a, igS32 b, igS32 c, igS32 d);  // 0x458
    virtual void v0x45C();
    virtual void setAlphaOp(igS32 stage, igS32 bias, igS32 scale, igS32 op, igU8 clamp);  // 0x460
    virtual void v0x464();
    virtual void setColorReg(igS32 stage, igS32 reg);                      // 0x468
    virtual void v0x46C();
    virtual void setAlphaReg(igS32 stage, igS32 reg);                      // 0x470

    igU8 _008[0x134];
    TexEntryPool* texPool;       // +0x13C
    igS32 texIdx[16];            // +0x140
    igU8 _180[0x34];
    igS32 coordMode[16];         // +0x1B4
    igS32 genMode[16];           // +0x1F4
    igS32 genSrc[16];            // +0x234
    igU8 _274[0x44];
    igS8 colInA[16];             // +0x2B8
    igS8 colInB[16];             // +0x2C8
    igS8 colInC[16];             // +0x2D8
    igS8 colInD[16];             // +0x2E8
    igS8 colOp[16];              // +0x2F8
    igS8 colBias[16];            // +0x308
    igS8 colClamp[16];           // +0x318
    igS8 colScale[16];           // +0x328
    igS8 colReg[16];             // +0x338
    igS8 chan[16];               // +0x348
    igS8 alphaInA[16];           // +0x358
    igS8 alphaInB[16];           // +0x368
    igS8 alphaInC[16];           // +0x378
    igS8 alphaInD[16];           // +0x388
    igS8 alphaOp[16];            // +0x398
    igS8 alphaBias[16];          // +0x3A8
    igS8 alphaClamp[16];         // +0x3B8
    igS8 alphaScale[16];         // +0x3C8
    igS8 alphaReg[16];           // +0x3D8
    RenderTargetList* targets;   // +0x3E8
    igU8 _3EC[0x518 - 0x3EC];
    igU32 flags;                 // +0x518, 0x40 tev, 0x800 textures
    igU8 _51C[0x658 - 0x51C];
    igS8 _658[0x40];             // +0x658
    igU8 _698[0x40];             // +0x698
};

#endif /* IG_TEX_STATE_H */
