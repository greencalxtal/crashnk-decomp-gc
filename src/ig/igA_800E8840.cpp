// Engine unit .text 0x800E8840..0x800E914C: texture entries of the GX render
// context - free, image upload, render-target textures, sampler state and
// texcoord modes (16 functions).
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_tex_state.h"
#include "ig/ig_vtable.h"

struct TexFormatInfo {
    igS32 format;       // +0x00
    igS32 imageFormat;  // +0x04
    igS32 gxFormat;     // +0x08
    igU8 indexed;       // +0x0C
    igU8 native;        // +0x0D
    igS32 _10;
};


extern "C" {
extern TexFormatInfo lbl_80212A58[];
extern igU32 lbl_80212CD4[];  // bits per pixel
extern igU32 lbl_80212D18[];  // half-bytes per pixel, formats from 0x10000
extern igS64 lbl_8023E168;    // texture bytes in use
void* fn_8004B15C(igU32 size, igU32 align);
void fn_8004B2E0(void* ptr);
void* fn_8004B38C(void* ptr);
void* fn_8005A688(void* object, igU32 size, igU32 align);
void* fn_8005A8B4(void* object);
igU8 fn_800C9314(TexImage* image, igS32 format);
TexImage* fn_800CC6E4(void* pool);
igS32 fn_800E5CD0(igS32 format);
void fn_800E5DD8(TexEntry* tex);
igU32 GXGetTexBufferSize(igU16 width, igU16 height, igU32 format, igU8 mipmap, igU8 maxLod);
}

static inline igS32 imageFormatFor(igS32 format) {
    igS32 i = fn_800E5CD0(format);
    return lbl_80212A58[i].imageFormat;
}

extern "C" void fn_800E8840(TexState* self, igS32 idx) {
    TexEntry* tex = &self->texPool->tex[idx];
    if (tex->format < 0x10000)
        lbl_8023E168 += -(igS32)(lbl_80212CD4[tex->format] * (tex->width * tex->height) >> 3);
    if (tex->format >= 0x10000)
        lbl_8023E168 += -(igS32)(lbl_80212D18[tex->format - 0x10000] * (tex->width * tex->height) >> 1);

    if (tex->palette != 0) {
        if (tex->paletteData != 0)
            fn_8004B2E0(tex->paletteData);
        if (tex->ownsPalette != 0) {
            tex->palette->release();
            tex->palette = 0;
            tex->ownsPalette = 0;
        }
    }

    self->releaseEntry(idx);
    tex->mapId = -1;
    fn_800E5DD8(tex);

    TexEntryPool* pool = self->texPool;
    if (idx < pool->count && idx >= 0) {
        if (pool->freeCount >= pool->freeCap) {
            void* mem = fn_8004B38C(pool);
            pool->freeCap += 8;
            pool->freeList = (igU16*)((igObjectVt2*)mem)->v0x0C4(pool->freeList, (void*)(pool->freeCap * sizeof(igU16)));
        }
        pool->freeList[pool->freeCount] = idx;
        pool->freeCount++;
    }
}

extern "C" igS32 fn_800E8A34(TexState* self, igS32 idx, TexImage* image) {
    return self->setImage(idx, image, 0);
}

extern "C" igS32 fn_800E8A64(TexState* self, igS32 idx, TexImage* src, igU32 level) {
    TexEntry* tex = &self->texPool->tex[idx];
    TexImageRef image(src);
    igS32 format = imageFormatFor(src->format);

    if (src->pixelType != 0x67) {
        void* pool = fn_8005A8B4(self);
        if (image._p)
            image._p->release();
        image._p = fn_800CC6E4(pool);
        image._p->copyFrom(src, 1);
        image._p->v0x07C();
    }
    if (!fn_800C9314(image._p, format))
        return 0;

    if (level == 0) {
        tex->image.set(image._p);
        tex->dirty |= 0x400;
    } else {
        tex->dirty |= 1 << level;
    }

    if (tex->width < 0)
        tex->width = image._p->width;
    if (tex->height < 0)
        tex->height = image._p->height;
    if (tex->depth < 0)
        tex->depth = image._p->depth;

    if (level == 0 && (tex->width != src->width || tex->height != src->height)) {
        image._p->scaleFrom(tex->width, tex->height, image._p);
        tex->image.set(image._p);
    }
    if (level != 0)
        tex->mips[level - 1].set(image._p);
    return 1;
}

extern "C" TexImage* fn_800E8D60(TexState* self, igS32 idx) {
    return TEX_FIELD(TexImage*, self->texPool, idx, image);
}

extern "C" igS32 fn_800E8D78(TexState* self, igS32 idx, igS32 targetIdx) {
    TexEntry* tex = &self->texPool->tex[idx];
    RenderTarget* target = &self->targets->items[targetIdx];
    if (tex->width <= 0)
        tex->width = target->width;
    if (tex->height <= 0)
        tex->height = target->height;
    if (tex->data != 0)
        fn_8004B2E0(tex->data);

    igU32 size = GXGetTexBufferSize(tex->width, tex->height, tex->gxFormat, 0, 0);
    if (tex->image._p != 0)
        tex->data = fn_8005A688(tex->image._p, size, 0x20);
    else
        tex->data = fn_8004B15C(size, 0x20);
    tex->image.set(0);
    target->texIdx = idx;
    target->tex = tex;
    return 1;
}

extern "C" void fn_800E8E8C(TexState* self, igS32 idx, igS32 filter) {
    if (filter != self->texPool->tex[idx].magFilter) {
        self->texPool->tex[idx].magFilter = filter;
        TEX_FIELD(igU32, self->texPool, idx, dirty) |= 0x800;
        self->flags |= 0x800;
    }
}

extern "C" void fn_800E8ED4(TexState* self, igS32 idx, igS32 filter) {
    if (filter != self->texPool->tex[idx].minFilter) {
        self->texPool->tex[idx].minFilter = filter;
        TEX_FIELD(igU32, self->texPool, idx, dirty) |= 0x800;
        self->flags |= 0x800;
    }
}

extern "C" igS32 fn_800E8F1C(TexState* self, igS32 idx) {
    return TEX_FIELD(igS32, self->texPool, idx, magFilter);
}

extern "C" igS32 fn_800E8F34(TexState* self, igS32 idx) {
    return TEX_FIELD(igS32, self->texPool, idx, minFilter);
}

extern "C" void fn_800E8F4C(TexState* self, igS32 idx, igS32 wrapS, igS32 wrapT) {
    if (wrapS != self->texPool->tex[idx].wrapS) {
        self->texPool->tex[idx].wrapS = wrapS;
        TEX_FIELD(igU32, self->texPool, idx, dirty) |= 0x800;
    }
    if (wrapT != self->texPool->tex[idx].wrapT) {
        self->texPool->tex[idx].wrapT = wrapT;
        TEX_FIELD(igU32, self->texPool, idx, dirty) |= 0x800;
    }
}

extern "C" void fn_800E8FBC(TexState* self, igS32 idx, igS32* wrapS, igS32* wrapT) {
    TexEntryPool* pool = self->texPool;
    *wrapS = pool->tex[idx].wrapS;
    *wrapT = TEX_FIELD(igS32, pool, idx, wrapT);
}

// Retail runs 17 times over 16-entry arrays, so the last pass leaves
// genMode[0] = 1 and genSrc[0] = 0; both arrays are written by byte
// offset to keep that defined.
extern "C" void fn_800E8FE8(TexState* self) {
    for (igS32 i = 0; i < 17; i++) {
        *(igS32*)((char*)self + i * 4 + 0x1B4) = 1;
        *(igS32*)((char*)self + i * 4 + 0x1F4) = 0;
    }
    self->flags |= 0x40;
}

extern "C" void fn_800E9020(TexState* self, igS32 stage, igS32 mode) {
    self->coordMode[stage] = mode;
    switch (mode) {
    case 0:
        self->setCoordSource(stage, 0);
        break;
    case 1:
        self->setCoordSource(stage, 1);
        break;
    case 2:
        self->setCoordSource(stage, 4);
        break;
    }
}

extern "C" igS32 fn_800E90B0(TexState* self, igS32 stage) {
    if (stage > 16)
        return 1;
    switch (self->getCoordSource(stage)) {
    case 0:
        return 0;
    case 1:
        return 1;
    case 4:
        return 2;
    }
    return 0;
}

extern "C" void fn_800E912C(TexState* self, igS32 stage, igS32 mode, igS32 src) {
    self->genMode[stage] = mode;
    self->genSrc[stage] = src;
    self->flags |= 0x40;
}
