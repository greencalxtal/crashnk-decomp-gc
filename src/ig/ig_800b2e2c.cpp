// Engine unit .text 0x800B2E2C..0x800B3308: the display setup. It picks an
// entry of the list at 0x3E8 (state 0..2 is free), allocates two 32-byte
// aligned frame buffers, configures VI, GX and the copy/filter state from the
// render mode table at lbl_801E71A0 and finishes with the copy-out and the
// VI flip. Reconstructed from the retail disassembly; every call's arguments
// were traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
extern igU32 lbl_801E7204;
extern igU32 lbl_801E7208;
extern void* lbl_801E71A0[];

void fn_800E5B8C(void);
void fn_800E3EF4(void* self);
void* fn_8005A648(void* self, igU32 size);
void* fn_8005A8B4(void* self);
void VIInit(void);
void VIFlush(void);
void VIWaitForRetrace(void);
void VIConfigure(const void* rm);
void VISetNextFrameBuffer(void* fb);
void VISetBlack(igS32 black);
igU32 VIGetTvFormat(void);
void DCFlushRange(void* addr, igU32 nBytes);
void* GXInit(void* base, igU32 size);
void GXSetMisc(igU32 token, igU32 val);
void GXInvalidateVtxCache(void);
void GXInvalidateTexAll(void);
void GXDrawDone(void);
void GXSetScissor(igU32 left, igU32 top, igU32 wd, igU32 ht);
void GXSetDispCopySrc(igU32 left, igU32 top, igU32 wd, igU32 ht);
igF32 GXGetYScaleFactor(igU16 efbHeight, igU16 xfbHeight);
igU32 GXSetDispCopyYScale(igF32 vscale);
void GXSetDispCopyDst(igU32 wd, igU32 ht);
void GXSetCopyFilter(igU32 aa, const void* pattern, igU32 vf, const void* vfilter);
void GXSetPixelFmt(igU32 pix_fmt, igU32 z_fmt);
void GXSetFieldMode(igU32 field, igU32 half);
void GXSetDispCopyGamma(igU32 gamma);
void GXSetCopyClear(const void* clr, igU32 z);
void GXCopyDisp(void* dest, igU32 clear);
}

// Render mode object (the SDK GXRenderModeObj layout as the asm reads it).
struct RenderMode {
    igU32 viTVmode;      // 0x0
    igU16 fbWidth;       // 0x4
    igU16 efbHeight;     // 0x6
    igU16 xfbHeight;     // 0x8
    igU16 viXOrigin;     // 0xA
    igU16 viYOrigin;     // 0xC
    igU16 viWidth;       // 0xE
    igU16 viHeight;      // 0x10
    igU32 xfbMode;       // 0x14
    igU8 fieldRendering; // 0x18
    igU8 aa;             // 0x19
    igU8 samplePattern[12][2];  // 0x1A
    igU8 vfilter[7];     // 0x32
};

// One entry of the list at 0x3E8 (size 0x2C; the state is at 0x1C).
struct Entry {
    igU8 _00[8];
    igS32 f08;
    igS32 f0C;
    igS32 f10;
    igS32 f14;
    igU8 _18[4];
    igS32 f1C;  // state: 0, 1 or 2 is free
    igU8 _20[0xC];
};

struct EntryList {
    igU16 f00;
    igU8 _02[2];
    igU16 f04;
    igU8 _06[6];
    Entry* f0C;
};

struct Self {
    void** vtbl;  // 0x0
    igU8 _04[0x139 - 4];
    igU8 f139;
    igU8 _13A[0x3E8 - 0x13A];
    EntryList* f3E8;
    igS32 f3EC;
    igU8 _3F0[0x428 - 0x3F0];
    igU16 f428;
    igU16 f42A;
    igU8 _42C[0x4F8 - 0x42C];
    igS32 f4F8;
    igS32 f4FC;
    igU8 f500;
    igS8 f501;
    igU8 _502[0x51C - 0x502];
    void* f51C;
    void* f520;
    void* f524;
};

// Virtual slot `off` of obj (the retail code loads the vtable at 0 and calls
// through it with bctrl).
static inline void* vslot(void* obj, igU32 off) {
    return (*(void***)obj)[off / 4];
}

// Round up to 32 bytes (the frame buffers are 32-byte aligned).
static inline void* align32(void* p) {
    return (void*)(((igU32)p + 0x1F) & ~0x1FU);
}

extern "C" void fn_800B2E2C(igU32* out, Self* self) {
    // Virtual slot 0x70 (no arguments beyond self), then fn_800E5B8C.
    ((void (*)(void*))vslot(self, 0x70))(self);
    fn_800E5B8C();

    EntryList* list = self->f3E8;
    Entry* base = list->f0C;
    Entry* sel = (Entry*)((igU8*)base + self->f3EC * 0x2C);
    if (sel->f1C != 0 && sel->f1C != 1 && sel->f1C != 2) {
        // Search for a free entry; sel ends on the last one looked at.
        sel = 0;
        igS32 i = 0;
        igS32 off = 0;
        while (i < (igS32)list->f00 - (igS32)list->f04) {
            sel = (Entry*)((igU8*)base + off);
            if (sel->f1C == 0 || sel->f1C == 1 || sel->f1C == 2) {
                self->f3EC = i;
                break;
            }
            i += 1;
            off += 0x2C;
        }
    }
    if (sel == 0) {
        *out = lbl_802339DC.value;
        return;
    }

    ((void (*)(void*, igU32))vslot(self, 0xCC))(self, self->f3EC);
    igS32 n = ((igS32 (*)(void*, igU32))vslot(self, 0xD0))(self, self->f3EC);
    ((void (*)(void*, igU32))vslot(self, 0xD4))(self, self->f3EC);

    igS32 r30;  // 1 when the first copy case applies
    if (n > 0) {
        sel->f08 = 0x12;
        r30 = 1;
        sel->f10 = 6;
        sel->f0C = 0x18;
    } else {
        sel->f08 = 0x18;
        r30 = 0;
        sel->f10 = 0;
        sel->f0C = 0x18;
    }
    sel->f14 = 0;

    void* obj = fn_8005A8B4(self);
    void* fb = ((void* (*)(void*, igU32, igU32))vslot(obj, 0xB8))(obj, 0x10000, 0x20);
    VIInit();

    // Pick the table index from the mode byte, or from the TV format.
    igS32 idx;
    switch (self->f501) {
    case 0:
        idx = 0;
        break;
    case 1:
        idx = 5;
        break;
    case 4:
        idx = 0xA;
        break;
    case 5:
        idx = 0xF;
        break;
    case 6:
        idx = 0x14;
        break;
    default:
        switch ((igS32)VIGetTvFormat()) {
        case 1:
            idx = 5;
            break;
        case 2:
            idx = 0xA;
            break;
        case 5:
            idx = 0xF;
            break;
        default:
            idx = 0;
            break;
        }
        break;
    }
    if (self->f500 != 0) {
        if (self->f4FC == 1)
            idx += 2;
        else if (self->f4F8 != 2)
            idx += 3;
    } else {
        idx += 1;
    }

    RenderMode* rm = (RenderMode*)lbl_801E71A0[idx];
    VIConfigure(rm);
    VIFlush();
    DCFlushRange(fb, 0x10000);
    GXInit(fb, 0x10000);
    GXSetMisc(1, 8);
    GXInvalidateVtxCache();
    VIWaitForRetrace();

    igU32 size = (((igU32)rm->fbWidth + 0xF) & 0xFFF0) * rm->xfbHeight * 2;
    self->f51C = align32(fn_8005A648(self, size + 0x20));
    self->f520 = align32(fn_8005A648(self, size + 0x20));
    DCFlushRange(self->f51C, size);
    DCFlushRange(self->f520, size);
    self->f524 = self->f520;

    GXSetScissor(0, 0, rm->fbWidth, rm->efbHeight);
    GXSetDispCopySrc(0, 0, rm->fbWidth, rm->efbHeight);
    igU16 yv = (self->f501 == -1) ? 0x1E0 : rm->efbHeight;
    igU32 yscale = GXSetDispCopyYScale(GXGetYScaleFactor(yv, rm->xfbHeight));
    self->f428 = rm->fbWidth;
    self->f42A = (igU16)yscale;
    GXSetDispCopyDst(rm->fbWidth, (igU16)yscale);
    GXSetCopyFilter(rm->aa, rm->samplePattern, 1, rm->vfilter);
    if (rm->aa != 0) {
        GXSetPixelFmt(2, 0);
        sel->f08 = 0x10;
        sel->f10 = 0;
        sel->f0C = 0x10;
    } else {
        GXSetPixelFmt(r30, 0);
    }
    GXSetFieldMode(rm->fieldRendering, ((igU32)rm->xfbHeight - rm->viHeight) >> 31);
    GXSetDispCopyGamma(0);

    // Two clear colours, each copied out of the rodata word first.
    igU32 clr0 = lbl_801E7204;
    GXSetCopyClear(&clr0, 0xFFFFFF);
    igU32 clr1 = lbl_801E7208;
    GXSetCopyClear(&clr1, 0xFFFFFF);

    GXCopyDisp(self->f51C, 1);
    GXCopyDisp(self->f520, 1);
    GXDrawDone();
    VISetNextFrameBuffer(self->f520);
    self->f524 = self->f520;
    VIFlush();
    VIWaitForRetrace();
    VIFlush();
    GXInvalidateTexAll();
    fn_800E3EF4(self);
    self->f139 = 1;
    VISetBlack(0);
    VIFlush();
    *out = lbl_802339D8.value;
}
