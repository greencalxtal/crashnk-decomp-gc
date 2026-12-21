// Engine unit .text 0x800B2478..0x800B29EC: render-state setters of one
// object, the entry-table accessors (index * 0x2C + field) and the light
// parameter block (0x418..0x42A shorts/floats, color packed at 0x3F0 from the
// four floats at 0x3F8 scaled by lbl_801E7198, alpha at 0x408 scaled by
// lbl_801E719C, and the GX state updates behind the 0x410 mask bookkeeping)
// (19 functions, equivalent in docs/EQUIVALENT.md).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
extern igF32 lbl_801E7198;
extern igF32 lbl_801E719C;
extern igU8 lbl_80239D58[];
extern igU8 lbl_8023A278[];

void GXGetViewportv(void*, igF32, igF32, igF32, igF32);
igU32 __cvt_fp2unsigned(igF32);
void GXSetDispCopyDst(igU32, igU32);
void GXCopyDisp(void*, igU32);
void GXSetCopyClear(const void*, igU32);
void GXSetColorUpdate(igU8);
void GXSetAlphaUpdate(igU8);
void GXSetZMode(igU8, igU8, igU8);
void fn_800AE3C0(void*, igS32, igU32);
void fn_800AE070(void*, igS32);
}

struct Self {
    igU8 _00[0x60];
    void* f60;   // 0x60, non-null marks the object as already set up
    igU8 _64[0x3E8 - 0x64];
    void* f3E8;  // 0x3E8, entry owner
    void* f3EC;  // 0x3EC
    igU32 f3F0;  // 0x3F0, packed color
    igU32 f3F4;  // 0x3F4
    igF32 f3F8;  // 0x3F8
    igF32 f3FC;  // 0x3FC
    igF32 f400;  // 0x400
    igF32 f404;  // 0x404
    igF32 f408;  // 0x408, alpha factor
    igF32 f40C;  // 0x40C
    igU32 f410;  // 0x410, applied-flag mask
    igU32 f414;  // 0x414
    igS16 f418;  // 0x418
    igS16 f41A;  // 0x41A
    igS16 f41C;  // 0x41C
    igS16 f41E;  // 0x41E
    igF32 f420;  // 0x420
    igF32 f424;  // 0x424
    igS16 f428;  // 0x428
    igS16 f42A;  // 0x42A
    igU8 _42C[0x518 - 0x42C];
    igU32 f518;  // 0x518, dirty flags
};

// Publish the packed color at 0x3F0: the retail code stores the four bytes in
// big-endian order (R, R, G, A as it builds them) and hands them to
// GXSetCopyClear with the alpha factor at 0x408.
static void publishColor(Self* self) {
    igU32 packed = self->f3F0;
    igU8 rgba[4];
    rgba[0] = (igU8)packed;
    rgba[1] = (igU8)packed;
    rgba[2] = (igU8)(packed >> 8);
    rgba[3] = (igU8)(packed >> 24);
    GXSetCopyClear(rgba, __cvt_fp2unsigned(lbl_801E719C * self->f408));
}

extern "C" void fn_800B2478(Self* self, igS16 a, igS16 b, igS16 c, igS16 d,
                           igF32 f1, igF32 f2) {
    self->f418 = a;
    self->f41A = b;
    self->f41C = c;
    self->f41E = d;
    self->f420 = f1;
    self->f424 = f2;
    GXGetViewportv(self, (igF32)(igU32)a, (igF32)(igU32)b, (igF32)(igU32)c,
                (igF32)(igU32)d);
    if (self->f60 == 0)
        self->f518 |= 0x10;
}

extern "C" void fn_800B2538(Self* self, igS32* a, igS32* b, igS32* c,
                           igS32* d) {
    *a = self->f418;
    *b = self->f41A;
    *c = self->f41C;
    *d = self->f41E;
}

extern "C" void fn_800B255C(Self* self, igS32* a, igS32* b, igS32* c,
                           igS32* d, igF32* e, igF32* f) {
    *a = self->f418;
    *b = self->f41A;
    *c = self->f41C;
    *d = self->f41E;
    *e = self->f420;
    *f = self->f424;
}

extern "C" void* fn_800B2590(Self* self) {
    return self->f3EC;
}

extern "C" void* fn_800B2598(Self* self, igS32 index) {
    char* base = *(char**)((char*)self->f3E8 + 0x0C);
    return *(void**)(base + index * 0x2C + 0x1C);
}

// Apply the GX state for the flags in mask that are not applied yet, or whose
// cached value is stale; the applied mask is kept in 0x410 and the cached
// values in 0x3F4 (color) and 0x40C (alpha).
extern "C" void fn_800B25B0(Self* self, igU32 mask) {
    igS32 applied = 0;
    if ((mask & self->f410) == mask) {
        if (!(mask & 1))
            applied = 1;
        else
            applied = (self->f3F0 == self->f3F4);
        if (applied) {
            if (!(mask & 2))
                applied = 1;
            else
                applied = (self->f408 == self->f40C);
        }
    }
    if (applied)
        return;

    igU32* counter = (igU32*)(lbl_8023A278 + 0x20);
    *counter = *counter + 1;
    self->f410 |= mask;
    if (mask & 1)
        self->f3F4 = self->f3F0;
    if (mask & 2)
        self->f40C = self->f408;

    GXSetDispCopyDst(0, 0);
    GXSetColorUpdate((mask & 1) ? 1 : 0);
    GXSetAlphaUpdate((mask & 1) ? 1 : 0);
    GXSetZMode(1, 7, (mask & 2) ? 1 : 0);
    GXCopyDisp((void*)(((igU32)lbl_80239D58 + 31) & ~31u), 1);
    GXSetDispCopyDst((igU16)self->f428, (igU16)self->f42A);
    self->f518 |= 1;
    self->f518 |= 2;
}

extern "C" void fn_800B2710(Self* self, igF32* v) {
    self->f3F8 = v[0];
    self->f3FC = v[1];
    self->f400 = v[2];
    self->f404 = v[3];
    igU32 packed = ((igU32)(lbl_801E7198 * self->f3FC) & 0xFF) << 8;
    packed |= (igU32)(lbl_801E7198 * self->f3F8) & 0xFF;
    packed |= ((igU32)(lbl_801E7198 * self->f400) & 0xFF) << 16;
    packed |= ((igU32)(lbl_801E7198 * self->f404) & 0xFF) << 24;
    self->f3F0 = packed;
    publishColor(self);
}

extern "C" void fn_800B2818(Self* self, igU32 value) {
    fn_800AE3C0((char*)self + 0x3F8, 1, value);
    self->f3F0 = value;
    publishColor(self);
}

extern "C" void fn_800B28A8(Self* self) {
    fn_800AE070((char*)self + 0x3F8, 1);
}

extern "C" void fn_800B28D0(Self* self, igF32* out) {
    out[0] = self->f3F8;
    out[1] = self->f3FC;
    out[2] = self->f400;
    out[3] = self->f404;
}

extern "C" void fn_800B28F4(Self* self, igF32 alpha) {
    self->f408 = alpha;
    publishColor(self);
}

extern "C" igF32 fn_800B295C(Self* self) {
    return self->f408;
}

extern "C" void fn_800B2964(Self* self, igU32 value) {
    self->f414 = value;
}

extern "C" igU32 fn_800B296C(Self* self) {
    return self->f414;
}

extern "C" void* fn_800B2974(Self* self, igS32 index) {
    char* base = *(char**)((char*)self->f3E8 + 0x0C);
    return *(void**)(base + index * 0x2C + 0x08);
}

extern "C" void* fn_800B298C(Self* self, igS32 index) {
    char* base = *(char**)((char*)self->f3E8 + 0x0C);
    return *(void**)(base + index * 0x2C + 0x10);
}

extern "C" void* fn_800B29A4(Self* self, igS32 index) {
    char* base = *(char**)((char*)self->f3E8 + 0x0C);
    return *(void**)(base + index * 0x2C + 0x0C);
}

extern "C" void* fn_800B29BC(Self* self, igS32 index) {
    char* base = *(char**)((char*)self->f3E8 + 0x0C);
    return *(void**)(base + index * 0x2C + 0x14);
}

extern "C" igF32 fn_800B29D4(Self* self, igS32 index) {
    char* base = *(char**)((char*)self->f3E8 + 0x0C);
    return *(igF32*)(base + index * 0x2C + 0x18);
}
