// Engine unit .text 0x800E790C..0x800E8744: texture entry allocation, channel
// depth classes, the fixed intensity palettes and the upload of a dirty entry
// to GX (5 functions).
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_tex_state.h"
#include "ig/ig_vtable.h"

/* Palette object hung off an image (+0x44) and an entry (+0x8C). */
class TexPalette : public igObject {
public:
    igU8 _008[4];
    igS32 count;     // +0x0C
    igU8 _010[4];
    igU8* colors;    // +0x14, count * 4 bytes, r g b a
    igU8 _018[4];
    igU8 used;       // +0x1C
};

#define IMAGE_PALETTE(img) (*(TexPalette**)((char*)(img) + 0x44))

struct FixedPalette {
    void* data;
    igS32 format;
    igS32 count;
};

extern "C" {
extern TexFormatInfo lbl_80212A58[];
extern igU32 lbl_80212CD4[];  // bits per pixel
extern igU32 lbl_80212D18[];  // half-bytes per pixel, formats from 0x10000
extern igS32 lbl_80212D24[];  // GX wrap modes
extern char lbl_80212EE0[];   // "Image data must be aligned ..."
extern const igS32 lbl_801E7588[];  // GX min filters
extern const igS32 lbl_801E75A0[];  // GX mag filters
extern const igF32 lbl_801E75D0;    // 0.0f
extern FixedPalette lbl_8023E174[];
extern igU8 lbl_8023E161;     // drop the image after the upload
extern igS64 lbl_8023E168;    // texture bytes in use

void* fn_8004B15C(igU32 size, igU32 align);
void* fn_8004B2C0(void* block, igS32 size);
void* fn_8004B38C(void* ptr);
void* fn_8005A6D8(void* object, igS32 size, igS32 align);
void* fn_8005A8B4(void* object);
int fn_80064468(const char* fmt, ...);
void fn_800C93D8(TexImage* dst, igS32 format, TexImage* src);
void fn_800CC3D0(TexImage* image, void* dst);
TexImage* fn_800CC6E4(void* pool);
igS32 fn_800E5CD0(igS32 format);
void fn_800E5D10(TexEntry* tex);
igS32 fn_800E967C(igS32 width, igS32 height, igS32 gxFormat);
igS32 fn_800E9798(TexEntry* tex);
void* memset(void* dst, int value, unsigned long size);
void DCStoreRange(void* addr, igU32 size);
void DCStoreRangeNoSync(void* addr, igU32 size);
void PPCSync(void);
void GXInvalidateTexAll(void);
void GXInitTexObj(void* obj, const void* data, igU16 width, igU16 height, igS32 format, igS32 wrapS, igS32 wrapT,
                  igU8 mipmap);
void GXInitTexObjLOD(void* obj, igS32 minFilter, igS32 magFilter, igF32 minLod, igF32 maxLod, igF32 lodBias,
                     igU8 biasClamp, igU8 edgeLod, igS32 maxAniso);
void GXInitTlutObj(void* obj, const void* data, igS32 format, igU16 entries);
}

/* Byte after the three fixed palettes (0x8023E198): alignment warning muted. */
#define ALIGN_WARNING_MUTED (*(igU8*)&lbl_8023E174[3])

/* Reference returned by the image factory: owned without another addRef. */
struct TexImageTemp {
    TexImage* _p;
    TexImageTemp(TexImage* p) : _p(p) {}
    ~TexImageTemp() {
        if (_p)
            _p->release();
    }
};

static inline void* poolAlloc(void* pool, igS32 size) {
    return ((igObjectVt2*)pool)->v0x0B8((void*)size, (void*)0x20);
}

extern "C" igS32 fn_800E790C(TexState* self, igS32 width, igS32 height, igS32 format, igS32 kind, igS32 mipmap,
                             igU32 levels) {
    TexEntryPool* pool = self->texPool;
    if (pool->freeCount == 0) {
        pool->tex = (TexEntry*)fn_8004B2C0(pool->tex, (pool->count + 4) * sizeof(TexEntry));
        memset(pool->tex + pool->count, 0, 4 * sizeof(TexEntry));
        if (pool->freeCap < 4) {
            void* mem = fn_8004B38C(pool);
            pool->freeList = (igU16*)((igObjectVt2*)mem)->v0x0C4(pool->freeList, (void*)8);
            pool->freeCap = 4;
        }
        for (igS32 i = 0; i < 4; i++)
            pool->freeList[i] = pool->count + i;
        pool->freeCount = 4;
        pool->count += 4;
    }
    igU32 mips = levels ? levels - 1 : 0;
    igU16 idx = pool->freeList[pool->freeCount - 1];
    pool->freeCount--;
    TexEntry* tex = &self->texPool->tex[idx];
    fn_800E5D10(tex);
    tex->width = width;
    tex->height = height;
    tex->format = format;
    tex->kind = kind;
    tex->mipmap = mipmap;
    tex->image.set(0);
    tex->data = 0;
    tex->mapId = -1;
    tex->depth = -1;
    tex->levels = mips;
    tex->mips = 0;
    tex->palette = 0;
    tex->paletteData = 0;
    tex->ownsPalette = 0;
    tex->dirty = 0x1C00;
    tex->indexed = 0;
    if (format < 0x10000)
        lbl_8023E168 += (lbl_80212CD4[format] * (width * height)) >> 3;
    if (format >= 0x10000)
        lbl_8023E168 += (lbl_80212D18[format - 0x10000] * (width * height)) >> 1;
    if (mipmap == 1 && mips == 0) {
        igS32 size = width < height ? width : height;
        igS32 n = 0;
        while (size >>= 1)
            n++;
        tex->levels = n;
    }
    if (tex->levels != 0) {
        tex->dirty |= 0x3FF;
        tex->mips = (TexImageRef*)fn_8005A6D8(self, 0x20, 1);
    }
    TexFormatInfo* info = &lbl_80212A58[fn_800E5CD0(format)];
    tex->gxFormat = info->gxFormat;
    tex->indexed = info->indexed;
    return idx;
}

extern "C" igS32 fn_800E7BF0(TexState* self, igS32 idx, igU32 r, igU32 g, igU32 b, igU32 a) {
    TexEntry* tex = &self->texPool->tex[idx];
    igS32 type;
    igU32 bits;
    tex->channelBits[0] = r;
    tex->channelBits[1] = g;
    tex->channelBits[2] = b;
    tex->channelBits[3] = a;
    if (r == 0 && g == 0 && b == 0 && a != 0) {
        type = 4;
        bits = a;
    } else if (a == 0) {
        if (r == 0 || g == 0 || b == 0) {
            type = 2;
            bits = r ? r : g ? g : b;
        } else {
            type = 1;
            bits = r + (g + b);
        }
    } else {
        if (r == 0 || g == 0 || b == 0) {
            type = 3;
            bits = (r ? r : g ? g : b) + a;
        } else {
            type = 0;
            bits = r + (g + b + a);
        }
    }
    switch (type) {
    case 0:
        if (bits <= 8)
            tex->channelFormat = 1;
        else if (bits <= 16)
            tex->channelFormat = 5;
        else
            tex->channelFormat = 6;
        break;
    case 1:
        if (bits <= 4)
            tex->channelFormat = 0;
        else if (bits <= 8)
            tex->channelFormat = 1;
        else if (bits <= 16)
            tex->channelFormat = 4;
        else
            tex->channelFormat = 6;
        break;
    case 3:
        if (bits == 8)
            tex->channelFormat = 2;
        else
            tex->channelFormat = 3;
        break;
    case 2:
        if (bits == 4)
            tex->channelFormat = 0;
        else if (bits == 8)
            tex->channelFormat = 1;
        break;
    case 4:
        tex->channelFormat = 1;
        break;
    default:
        return 0;
    }
    return 1;
}

extern "C" void fn_800E7DF4(TexState* self, igS32 idx, igU32* r, igU32* g, igU32* b, igU32* a, igU8* flag) {
    TexEntry* tex = &self->texPool->tex[idx];
    *r = tex->channelBits[0];
    *g = tex->channelBits[1];
    *b = tex->channelBits[2];
    *a = tex->channelBits[3];
    *flag = 0;
}

/* Builds a 256-entry palette that shows index bytes as IA8 ramp (0), RGB332
 * (1) or RGBA2222 (2). Retail flushes 0x400 bytes for the 0x200 allocated. */
extern "C" igU16* fn_800E7E30(igS32 type, igS32* format, igS32* count) {
    igU16* pal = (igU16*)fn_8004B15C(0x200, 0x20);
    *count = 0x100;
    switch (type) {
    case 0:
        *format = 0;
        for (igS32 i = 0; i < 256; i++)
            pal[i] = (i << 8) | 0xFF;
        break;
    case 1:
        *format = 1;
        for (igS32 i = 0; i < 256; i++) {
            igU32 r = (i & 0xE0) | ((i >> 3) & 0x1C) | ((i >> 6) & 3);
            igU32 g = ((i << 3) & 0x1E0) | (i & 0x3C) | ((i >> 3) & 7);
            igU32 b = ((i << 6) & 0xC0) | ((i & 3) << 4) | ((i << 2) & 0xC) | (i & 3);
            pal[i] = ((r & 0xF8) << 8) | ((g << 3) & 0x7E0) | (b >> 3);
        }
        break;
    case 2:
        *format = 2;
        for (igS32 i = 0; i < 256; i++) {
            igU32 r = (i & 0xC0) | ((i >> 2) & 0x30) | ((i >> 4) & 0xC) | ((i >> 6) & 3);
            igU32 g = ((i << 2) & 0xC0) | (i & 0x30) | ((i >> 2) & 0xC) | ((i >> 4) & 3);
            igU32 b = ((i << 4) & 0xC0) | ((i << 2) & 0x30) | (i & 0xC) | ((i >> 2) & 3);
            igU32 a = ((i << 6) & 0xC0) | ((i & 3) << 4) | ((i << 2) & 0xC) | (i & 3);
            igU16 c = (g & 0xF0) | ((r & 0xF0) << 4) | (b >> 4) | ((a & 0xE0) << 7);
            if (a >= 0xE0)
                c = 0x8000 | ((r & 0xF8) << 7) | ((g & 0xF8) << 2) | (b >> 3);
            pal[i] = c;
        }
        break;
    }
    DCStoreRange(pal, 0x400);
    return pal;
}

/* Copies or converts one image into the entry's buffer at dst. */
static inline void storeImage(TexState* self, TexImage* image, igS32 format, void* dst) {
    if (image->format == format) {
        fn_800CC3D0(image, dst);
    } else {
        TexImageTemp tmp(fn_800CC6E4(fn_8005A8B4(self)));
        fn_800C93D8(tmp._p, format, image);
        fn_800CC3D0(tmp._p, dst);
    }
}

extern "C" void fn_800E7FD8(TexState* self, TexEntry* tex) {
    igU8 flush = 0;
    igU8 keepImage = 0;

    if (tex->kind == 0 || tex->kind == 1) {
        if (tex->dirty & 0x400) {
            GXInvalidateTexAll();
            igS32 imageFormat = tex->image._p->format;
            TexFormatInfo* info = &lbl_80212A58[fn_800E5CD0(imageFormat)];
            tex->gxFormat = info->gxFormat;
            igS32 wanted = info->imageFormat;
            igS32 size = fn_800E9798(tex);
            if (info->indexed) {
                if (info->palette != -1) {
                    FixedPalette* fixed = &lbl_8023E174[info->palette];
                    GXInitTlutObj(tex->tlutObj, fixed->data, fixed->format, fixed->count);
                }
                tex->indexed = 1;
            }
            if (imageFormat == wanted) {
                if (info->native) {
                    keepImage = 1;
                    tex->data = *(void**)((char*)tex->image._p + 0x34);
                    if (((igU32)tex->data & 0x1F) && !ALIGN_WARNING_MUTED) {
                        switch (fn_80064468(lbl_80212EE0)) {
                        case 1:
                            break;
                        case 2:
                            ALIGN_WARNING_MUTED = 1;
                            break;
                        }
                    }
                } else {
                    if (!tex->data)
                        tex->data = poolAlloc(fn_8005A8B4(tex->image._p), size);
                    fn_800CC3D0(tex->image._p, tex->data);
                }
                if (tex->indexed)
                    tex->palette = IMAGE_PALETTE(tex->image._p);
            } else {
                if (!tex->data)
                    tex->data = poolAlloc(fn_8005A8B4(tex->image._p), size);
                TexImageTemp tmp(fn_800CC6E4(fn_8005A8B4(self)));
                fn_800C93D8(tmp._p, wanted, tex->image._p);
                if (tex->indexed)
                    tex->palette = IMAGE_PALETTE(tmp._p);
                fn_800CC3D0(tmp._p, tex->data);
            }
            DCStoreRangeNoSync(tex->data, size);
            flush = 1;
        }

        if (tex->levels != 0 && (tex->dirty & 0x3FF)) {
            TexImage* prev = tex->image._p;
            TexFormatInfo* info = &lbl_80212A58[fn_800E5CD0(prev->format)];
            igS32 gxFormat = info->gxFormat;
            igS32 wanted = info->imageFormat;
            igS32 offset = fn_800E967C(prev->width, prev->height, gxFormat);
            for (igS32 i = 0; i < 8; i++) {
                TexImage* mip = tex->mips[i]._p;
                igS32 size;
                if (mip) {
                    size = fn_800E967C(mip->width, mip->height, gxFormat);
                    if (tex->dirty & (1 << i)) {
                        tex->dirty &= ~(1 << i);
                        storeImage(self, mip, wanted, (char*)tex->data + offset);
                        DCStoreRangeNoSync((char*)tex->data + offset, size);
                        flush = 1;
                    }
                } else {
                    tex->dirty &= ~(1 << i);
                    void* pool = fn_8005A8B4(self);
                    TexImageRef* mips = tex->mips;
                    if (mips[i]._p)
                        mips[i]._p->release();
                    mips[i]._p = fn_800CC6E4(pool);
                    mip = mips[i]._p;
                    mip->halveFrom(prev);
                    size = fn_800E967C(mip->width, mip->height, gxFormat);
                    storeImage(self, mip, wanted, (char*)tex->data + offset);
                    DCStoreRangeNoSync((char*)tex->data + offset, size);
                    flush = 1;
                }
                prev = mip;
                offset += size;
            }
        }
    } else if (tex->kind == 3 || tex->kind == 4) {
        tex->gxFormat = lbl_80212A58[fn_800E5CD0(tex->format)].gxFormat;
        igS32 size = fn_800E9798(tex);
        if (!tex->data)
            tex->data = fn_8004B15C(size, 0x20);
    } else if (tex->kind == 2) {
        igS32 size = fn_800E9798(tex);
        GXInvalidateTexAll();
        DCStoreRangeNoSync(tex->data, size);
        flush = 1;
    }

    TexPalette* palette = (TexPalette*)tex->palette;
    if ((tex->dirty & 0x1000) && tex->indexed && palette) {
        palette->used = 1;
        const igU8* src = palette->colors;
        igU32 count = palette->count;
        if (!tex->paletteData) {
            if (tex->image._p)
                tex->paletteData = poolAlloc(fn_8005A8B4(tex->image._p), count * 2);
            else
                tex->paletteData = fn_8004B15C(count * 2, 0x20);
        }
        igU16* dst = (igU16*)tex->paletteData;
        for (igU32 i = 0; i < count; i++) {
            const igU8* c = src + i * 4;
            igU32 a = c[3] >> 5;
            if (a == 7)
                dst[i] = 0x8000 | ((c[0] & 0xF8) << 7) | ((c[1] & 0xF8) << 2) | (c[2] >> 3);
            else
                dst[i] = (a << 12) | ((c[0] & 0xF0) << 4) | (c[1] & 0xF0) | (c[2] >> 4);
        }
        DCStoreRangeNoSync(dst, count * 2);
        GXInitTlutObj(tex->tlutObj, dst, 2, count);
        flush = 1;
    }

    if (flush)
        PPCSync();

    if (tex->indexed)
        tex->stamp = 0;
    else
        GXInitTexObj(tex->texObj, tex->data, tex->width, tex->height, tex->gxFormat, lbl_80212D24[tex->wrapS],
                     lbl_80212D24[tex->wrapT], tex->levels != 0);

    if (tex->dirty & 0x800)
        GXInitTexObjLOD(tex->texObj, lbl_801E7588[tex->magFilter], lbl_801E75A0[tex->minFilter], lbl_801E75D0,
                        tex->levels, lbl_801E75D0, 0, 0, 0);
    tex->dirty = 0;

    if (lbl_8023E161 && !keepImage)
        tex->image.set(0);
}
