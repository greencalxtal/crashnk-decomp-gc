#ifndef _DOLPHIN_GX_INTERNAL_H_
#define _DOLPHIN_GX_INTERNAL_H_

#include <dolphin/gx.h>
#include <dolphin/os.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Release build: verification/assert code is compiled out. */
#ifndef DEBUG
#define ASSERTMSGLINE(line, exp, ...) ((void)0)
#define ASSERTMSGLINEV(line, exp, ...) ((void)0)
#define CHECK_GXBEGIN(line, name) ((void)0)
#endif

#define GX_WRITE_U8(v) (GXWGFifo.u8 = (v))
#define GX_WRITE_U16(v) (GXWGFifo.u16 = (v))
#define GX_WRITE_U32(v) (GXWGFifo.u32 = (v))
#define GX_WRITE_F32(v) (GXWGFifo.f32 = (v))

#define GX_WRITE_XF_REG(addr, value) \
    do { \
        GX_WRITE_U8(0x10); \
        GX_WRITE_U32(0x1000 + (addr)); \
        GX_WRITE_U32(value); \
    } while (0)
#define GX_WRITE_XF_REG_2(addr, value) GX_WRITE_U32(value)
#define GX_WRITE_XF_REG_F(addr, value) GX_WRITE_F32(value)
#define GX_WRITE_SOME_REG4(a, b, c, addr) \
    do { \
        GX_WRITE_U8(a); \
        GX_WRITE_U8(b); \
        GX_WRITE_U32(c); \
    } while (0)

#define GX_WRITE_RAS_REG(value) \
    do { \
        GX_WRITE_U8(0x61); \
        GX_WRITE_U32(value); \
    } while (0)

#define GX_WRITE_XF_REG(addr, value) \
    do { \
        GX_WRITE_U8(0x10); \
        GX_WRITE_U32(0x1000 + (addr)); \
        GX_WRITE_U32(value); \
    } while (0)

#define GX_WRITE_SOME_REG2(a, b, c, addr) \
    do { \
        long regAddr; \
        GX_WRITE_U8(a); \
        GX_WRITE_U8(b); \
        GX_WRITE_U32(c); \
        regAddr = addr; \
        if (regAddr >= 0 && regAddr < 4) { \
            gx->indexBase[regAddr] = c; \
        } \
    } while (0)
#define GX_WRITE_SOME_REG3(a, b, c, addr) \
    do { \
        long regAddr; \
        GX_WRITE_U8(a); \
        GX_WRITE_U8(b); \
        GX_WRITE_U32(c); \
        regAddr = addr; \
        if (regAddr >= 0 && regAddr < 4) { \
            gx->indexStride[regAddr] = c; \
        } \
    } while (0)

#define GET_REG_FIELD(reg, size, shift) (((reg) >> (shift)) & ((1 << (size)) - 1))
#define SET_REG_FIELD(line, reg, size, shift, val) \
    do { \
        (reg) = ((u32)(reg) & ~(((1 << (size)) - 1) << (shift))) | ((u32)(val) << (shift)); \
    } while (0)

/* GXData: field offsets are those of the 2003 SDK drop in this image
 * (vNumNot/bpSentNot head, matIdxB and tevTcEnab present, dirtyState
 * at 0x4F4). */
typedef struct __GXData_struct {
    u16 vNumNot;             /* 0x000 */
    u16 bpSentNot;           /* 0x002 */
    u16 vNum;                /* 0x004 */
    u16 vLim;                /* 0x006 */
    u32 cpEnable;            /* 0x008 */
    u32 cpStatus;            /* 0x00C */
    u32 cpClr;               /* 0x010 */
    u32 vcdLo;               /* 0x014 */
    u32 vcdHi;               /* 0x018 */
    u32 vatA[8];             /* 0x01C */
    u32 vatB[8];             /* 0x03C */
    u32 vatC[8];             /* 0x05C */
    u32 lpSize;              /* 0x07C */
    u32 matIdxA;             /* 0x080 */
    u32 matIdxB;             /* 0x084 */
    u32 indexBase[4];        /* 0x088 */
    u32 indexStride[4];      /* 0x098 */
    u32 ambColor[2];         /* 0x0A8 */
    u32 matColor[2];         /* 0x0B0 */
    u32 suTs0[8];            /* 0x0B8 */
    u32 suTs1[8];            /* 0x0D8 */
    u32 suScis0;             /* 0x0F8 */
    u32 suScis1;             /* 0x0FC */
    u32 tref[8];             /* 0x100 */
    u32 iref;                /* 0x120 */
    u32 bpMask;              /* 0x124 */
    u32 IndTexScale0;        /* 0x128 */
    u32 IndTexScale1;        /* 0x12C */
    u32 tevc[16];            /* 0x130 */
    u32 teva[16];            /* 0x170 */
    u32 tevKsel[8];          /* 0x1B0 */
    u32 cmode0;              /* 0x1D0 */
    u32 cmode1;              /* 0x1D4 */
    u32 zmode;               /* 0x1D8 */
    u32 peCtrl;              /* 0x1DC */
    u32 cpDispSrc;           /* 0x1E0 */
    u32 cpDispSize;          /* 0x1E4 */
    u32 cpDispStride;        /* 0x1E8 */
    u32 cpDisp;              /* 0x1EC */
    u32 cpTexSrc;            /* 0x1F0 */
    u32 cpTexSize;           /* 0x1F4 */
    u32 cpTexStride;         /* 0x1F8 */
    u32 cpTex;               /* 0x1FC */
    u8 cpTexZ;               /* 0x200 */
    u8 padding201[3];
    u32 genMode;             /* 0x204 */
    GXTexRegion TexRegions[8];       /* 0x208 */
    GXTexRegion TexRegionsCI[4];     /* 0x288 */
    u32 nextTexRgn;          /* 0x2C8 */
    u32 nextTexRgnCI;        /* 0x2CC */
    GXTlutRegion TlutRegions[20];    /* 0x2D0 */
    GXTexRegion* (*texRegionCallback)(GXTexObj*, GXTexMapID); /* 0x410 */
    GXTlutRegion* (*tlutRegionCallback)(u32);                  /* 0x414 */
    GXAttrType nrmType;      /* 0x418 */
    u8 hasNrms;              /* 0x41C */
    u8 hasBiNrms;            /* 0x41D */
    u8 padding41E[2];
    GXProjectionType projType;       /* 0x420 */
    f32 projMtx[6];          /* 0x424 */
    f32 vpLeft;              /* 0x43C */
    f32 vpTop;               /* 0x440 */
    f32 vpWd;                /* 0x444 */
    f32 vpHt;                /* 0x448 */
    f32 vpNearz;             /* 0x44C */
    f32 vpFarz;              /* 0x450 */
    u8 fgRange;              /* 0x454 */
    u8 padding455[3];
    f32 fgSideX;             /* 0x458 */
    u32 tImage0[8];          /* 0x45C */
    u32 tMode0[8];           /* 0x47C */
    u32 texmapId[16];        /* 0x49C */
    u32 tcsManEnab;          /* 0x4DC */
    u32 tevTcEnab;           /* 0x4E0 */
    GXPerf0 perf0;           /* 0x4E4 */
    GXPerf1 perf1;           /* 0x4E8 */
    u32 perfSel;             /* 0x4EC */
    u8 inDispList;           /* 0x4F0 */
    u8 dlSaveContext;        /* 0x4F1 */
    u8 dirtyVAT;             /* 0x4F2 (2003 drop: no abtWaitPECopy) */
    u8 padding4F3;
    u32 dirtyState;          /* 0x4F4 */
} GXData;

extern GXData* const gx;
#define __GXData gx
extern u16* __peReg;
extern u16* __cpReg;
extern u32* __piReg;

#define GX_GET_PE_REG(offset) (*(volatile u16*)((volatile u16*)(__peReg) + (offset)))
#define GX_SET_PE_REG(offset, val) (*(volatile u16*)((volatile u16*)(__peReg) + (offset)) = (val))
#define GX_GET_CP_REG(offset) (*(volatile u16*)((volatile u16*)(__cpReg) + (offset)))
#define GX_SET_CP_REG(offset, val) (*(volatile u16*)((volatile u16*)(__cpReg) + (offset)) = (val))
#define GX_GET_PI_REG(offset) (*(volatile u32*)((volatile u32*)(__piReg) + (offset)))

static inline u32 __GXReadPECounterU32(u32 regAddrL, u32 regAddrH) {
    u32 ctrH0;
    u32 ctrH1;
    u32 ctrL;

    ctrH0 = GX_GET_PE_REG(regAddrH);

    do {
        ctrH1 = ctrH0;
        ctrL = GX_GET_PE_REG(regAddrL);
        ctrH0 = GX_GET_PE_REG(regAddrH);
    } while (ctrH0 != ctrH1);

    return (ctrH0 << 0x10) | ctrL;
}

/* GXFifo */
typedef struct __GXFifoObj {
    u8* base;
    u8* top;
    u32 size;
    u32 hiWatermark;
    u32 loWatermark;
    void* rdPtr;
    void* wrPtr;
    s32 count;
    u8 bind_cpu;
    u8 bind_gp;
} __GXFifoObj;

void __GXSaveCPUFifoAux(__GXFifoObj* realFifo);

/* GXAttr */
void __GXSetMatrixIndex(GXAttr matIdxAttr);
void __GXCleanGPFifo(void);
extern u32* __piReg;
void __GXSetVCD(void);
void __GXSetVAT(void);
void __GXCalculateVLim(void);

/* GXBump */
void __GXUpdateBPMask(void);
void __GXFlushTextureState(void);

/* GXGeometry */
void __GXSetDirtyState(void);
void __GXSendFlushPrim(void);
void __GXSetGenMode(void);

/* GXMisc */
void GXTokenInterruptHandler(__OSInterrupt interrupt, OSContext* context);
void GXFinishInterruptHandler(__OSInterrupt interrupt, OSContext* context);
void __GXPEInit(void);

/* GXTexture */
void __GXSetSUTexRegs(void);
void __GXFlushTextureState(void);
void __GetImageTileCount(GXTexFmt fmt, u16 wd, u16 ht, u32* rowTiles, u32* colTiles, u32* cmpTiles);

#ifdef __cplusplus
}
#endif

#endif
