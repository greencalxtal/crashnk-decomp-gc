// ig unit .text 0x800C8D40-0x800C9ACC: image resize (fn_800C8D40), vertical
// flip (fn_800C916C), "can convert to format" (fn_800C9250, fn_800C9314) and
// format conversion (fn_800C93D8). Field offsets are the retail ones.
#include "ig/ig_types.h"

extern "C" {
void fn_8004B2E0(void* p);
void fn_800542A0(void** out, void* map, igS32 id);
void fn_800590E4(void* p);
void* fn_8005A688(void* self, igU32 size, igU32 align);
void fn_8005A814(void* self, void* block);
void* fn_8005A8B4(void* self);
void fn_8006BD54(void* block, void* header);
void fn_800B9AB8(void* self, void* other, igS32 copyData);
void* fn_800B9F00(void* pool);
void* fn_800C7E14(void);
igS32 fn_800C8C80(igS32 x, igS32 n, float scale);
void fn_800C8CD0(void* self, void* clut);
void fn_800CA3BC(void* self);
void fn_800CB130(void* self, igS32 fmt, igU32 width, igU32 height, igS32* size, igS32* out10, igS32* stride);
void fn_800CB780(igS32 fmt, igS32* a, igS32* b, igS32* c, igS32* d, igS32* e, igS32* f, igS32* g);
igU8 fn_800CBB7C(igS32 mode);
igU8 fn_800CBBC0(igS32 fmt);
void fn_800CC3D0(void* image, void* dst);
igS32 fn_800CCE90(igS32 mode);
void* fn_800CD18C(void* pool);
void* memcpy(void*, const void*, unsigned long);
}

#define IG_W(p, off) (*(igU32*)((igU8*)(p) + (off)))
#define IG_S(p, off) (*(igS32*)((igU8*)(p) + (off)))
#define IG_B(p, off) (*((igU8*)(p) + (off)))
#define IG_P(p, off) (*(void**)((igU8*)(p) + (off)))
#define IG_VFN(p, off) ((*(void***)(p))[(off) / 4])

typedef void (*CopyFromFn)(void* self, void* src, igS32 flag);
typedef void (*RowFn)(void* dst, void* src, igU32 count, void* clut);
typedef RowFn (*RowCodecFn)(void* conv, igS32 kind, igS32 fmt, igS32 decode);
typedef RowFn (*ConvertFn)(void* conv, igS32 kind, igS32 srcFmt, igS32 dstFmt, igU32 width, igU32 height);
typedef igU8 (*SpecialFn)(void* self, igS32 fmt, void* src);

// Drops one reference of an engine object (count in the low 23 bits of +4).
static inline void releaseRef(void* o) {
    if (o) {
        igU32* r = (igU32*)o;
        r[1] = r[1] - 1;
        if (!(r[1] & 0x7FFFFF))
            fn_800590E4(o);
    }
}

// Same for a shared string: pool and count sit 8 bytes before the text.
static inline void releaseString(void* p) {
    if (p) {
        igU32* h = (igU32*)((igU8*)p - 8);
        if (--h[1] == 0)
            fn_8006BD54((void*)h[0], h);
    }
}

static inline void freeData(void* img) {
    if (IG_P(img, 0x34) != 0 && IG_B(img, 0x3C) != 0)
        fn_8004B2E0(IG_P(img, 0x34));
}

// Nearest-neighbour resize of src (or self) into a new w x h buffer of self.
extern "C" void fn_800C8D40(void* self, igS32 w, igS32 h, void* src) {
    void* conv = fn_800CD18C(fn_8005A8B4(self));
    void* img = src;
    if (src == 0)
        img = self;
    else
        ((CopyFromFn)IG_VFN(self, 0x50))(self, src, 0);

    igS32 fmt = IG_S(img, 0x2C);
    RowFn decode = 0;
    RowFn encode = 0;
    igU8* srcRow = 0;
    igU8* dstRow = 0;
    igS32 srcStride = IG_S(img, 0x4C);
    igU32 srcW = IG_W(img, 0x08);
    igU32 srcH = IG_W(img, 0x0C);
    igS32 pixel = IG_S(img, 0x10);
    igS32 kind = IG_S(img, 0x18);
    igU8* data = (igU8*)IG_P(img, 0x34);
    igS32 size = IG_S(img, 0x30);
    igS32 out10 = pixel;
    igS32 stride = srcStride;
    if (fn_800CBBC0(IG_S(img, 0x2C))) {
        igS32 mode = fn_800CCE90(fmt);
        fn_800CB130(self, mode, srcW, srcH, &size, &out10, &stride);
        srcRow = (igU8*)fn_8005A688(self, stride, 0x80);
        decode = ((RowCodecFn)IG_VFN(conv, 0x50))(conv, kind, fmt, 1);
        encode = ((RowCodecFn)IG_VFN(conv, 0x50))(conv, kind, fmt, 0);
        igS32 size2, stride2;
        fn_800CB130(self, mode, w, h, &size2, &out10, &stride2);
        dstRow = (igU8*)fn_8005A688(self, stride2, 0x80);
    }

    float xScale = (float)srcW / (float)w;
    float yScale = (float)srcH / (float)h;
    IG_W(self, 0x08) = w;
    IG_W(self, 0x0C) = h;
    igS32 newSize, newOut10, newStride;
    fn_800CB130(self, fmt, IG_W(self, 0x08), IG_W(self, 0x0C), &newSize, &newOut10, &newStride);
    IG_W(self, 0x30) = newSize;
    IG_W(self, 0x10) = newOut10;
    IG_W(self, 0x4C) = newStride;
    igU8* buf = (igU8*)fn_8005A688(self, IG_W(self, 0x30), 0x80);

    igU8* out = buf;
    for (igS32 y = 0; y < h; y++) {
        igS32 sy = fn_800C8C80(y, srcH, yScale);
        if (decode) {
            decode(srcRow, data + sy * srcStride, srcW, 0);
        } else {
            dstRow = out;
            srcRow = data + sy * srcStride;
        }
        for (igS32 x = 0; x < w; x++) {
            igS32 sx = fn_800C8C80(x, srcW, xScale);
            memcpy(dstRow + x * pixel, srcRow + sx * pixel, pixel);
        }
        if (encode)
            encode(out, dstRow, w, 0);
        out += IG_S(self, 0x4C);
    }

    if (fn_800CBBC0(IG_S(img, 0x2C))) {
        fn_8005A814(self, dstRow);
        fn_8005A814(self, srcRow);
    }
    freeData(self);
    IG_P(self, 0x34) = buf;
    IG_B(self, 0x3C) = 1;
    if (fn_800CBB7C(IG_S(img, 0x2C)) && img != self && IG_P(img, 0x44) != 0) {
        void* clut = fn_800B9F00(fn_8005A8B4(self));
        fn_800B9AB8(clut, IG_P(img, 0x44), 1);
        fn_800C8CD0(self, clut);
        releaseRef(clut);
    }
    releaseRef(conv);
}

// Flips the rows of self (after copying src into it) upside down.
extern "C" void fn_800C916C(void* self, void* src) {
    if (src == 0)
        src = self;
    ((CopyFromFn)IG_VFN(self, 0x50))(self, src, 1);
    igS32 stride = IG_S(src, 0x4C);
    igU32 half = IG_W(src, 0x0C) >> 1;
    void* tmp = fn_8005A688(self, stride, 0x80);
    igU8* top = (igU8*)IG_P(self, 0x34);
    igU8* bottom = top + (IG_W(self, 0x0C) - 1) * stride;
    for (igU32 i = 0; i < half; i++) {
        memcpy(tmp, top, stride);
        memcpy(top, bottom, stride);
        memcpy(bottom, tmp, stride);
        top += stride;
        bottom -= stride;
    }
    fn_8004B2E0(tmp);
}

#pragma dont_inline on
extern "C" igU8 fn_800C9250(void* self, igS32 fmt, void** conv) {
    igU8 ok = 0;
    if (fmt == IG_S(self, 0x2C))
        return 1;
    if (((ConvertFn)IG_VFN(*conv, 0x54))(*conv, IG_S(self, 0x18), IG_S(self, 0x2C), fmt, IG_W(self, 0x08),
                                         IG_W(self, 0x0C))) {
        ok = 1;
        if (IG_S(self, 0x2C) == 0x10000 && fmt == 0x10001) {
            void* clut = IG_P(self, 0x44);
            if (clut == 0)
                ok = 0;
            else if (IG_S(clut, 0x0C) > 0x10)
                ok = 0;
        }
    }
    return ok;
}
#pragma dont_inline reset

extern "C" igU8 fn_800C9314(void* self, igS32 fmt) {
    void* conv = fn_800CD18C(fn_8005A8B4(self));
    void* arg = conv;
    if (conv)
        IG_W(conv, 4)++;
    igU8 ok = fn_800C9250(self, fmt, &arg);
    releaseRef(arg);
    releaseRef(conv);
    return ok;
}

// Converts src (or self) to format fmt into self. Returns 0 when unsupported.
extern "C" igU8 fn_800C93D8(void* self, igS32 fmt, void* src) {
    void* conv = fn_800CD18C(fn_8005A8B4(self));
    if (src == 0)
        src = self;
    igS32 srcFmt = IG_S(src, 0x2C);
    if (srcFmt == fmt) {
        ((CopyFromFn)IG_VFN(self, 0x50))(self, src, 1);
        releaseRef(conv);
        return 1;
    }

    // Format names, held for the duration of the call and otherwise unused.
    void* map = fn_800C7E14();
    void* found;
    fn_800542A0(&found, map, IG_S(src, 0x2C));
    void* srcName = found;
    if (srcName)
        ((igU32*)srcName)[-1]++;
    releaseString(found);
    fn_800542A0(&found, map, fmt);
    void* dstName = found;
    if (dstName)
        ((igU32*)dstName)[-1]++;
    releaseString(found);

    void* arg = conv;
    if (conv)
        IG_W(conv, 4)++;
    igU8 ok = fn_800C9250(src, fmt, &arg);
    releaseRef(arg);
    if (!ok) {
        releaseString(dstName);
        releaseString(srcName);
        releaseRef(conv);
        return 0;
    }

    igU8 done = ((SpecialFn)IG_VFN(self, 0x9C))(self, fmt, src);
    if (done) {
        releaseString(dstName);
        releaseString(srcName);
        releaseRef(conv);
        return done;
    }

    RowFn convert = ((ConvertFn)IG_VFN(conv, 0x54))(conv, IG_S(src, 0x18), IG_S(src, 0x2C), fmt, IG_W(self, 0x08),
                                                    IG_W(self, 0x0C));
    if (src != self) {
        freeData(self);
        IG_P(self, 0x34) = 0;
        if (IG_P(self, 0x44) != 0) {
            releaseRef(IG_P(self, 0x44));
            IG_P(self, 0x44) = 0;
        }
    }
    igS32 srcStride = IG_S(src, 0x4C);
    IG_W(self, 0x08) = IG_W(src, 0x08);
    IG_W(self, 0x0C) = IG_W(src, 0x0C);
    IG_W(self, 0x18) = IG_W(src, 0x18);
    IG_S(self, 0x2C) = fmt;
    igS32 size, out10, stride;
    fn_800CB130(self, fmt, IG_W(self, 0x08), IG_W(self, 0x0C), &size, &out10, &stride);
    IG_S(self, 0x30) = size;
    IG_S(self, 0x10) = out10;
    IG_S(self, 0x4C) = stride;
    igS32 a, b, c, d, e, f, g;
    fn_800CB780(fmt, &a, &b, &c, &d, &e, &f, &g);
    IG_S(self, 0x40) = a;
    IG_S(self, 0x48) = b;
    IG_S(self, 0x1C) = c;
    IG_S(self, 0x20) = d;
    IG_S(self, 0x24) = e;
    IG_S(self, 0x28) = f;
    IG_S(self, 0x54) = g;
    igU8* buf = (igU8*)fn_8005A688(self, IG_W(self, 0x30), 0x80);

    void* clut = 0;
    if (src == self) {
        if (fn_800CBB7C(IG_S(src, 0x2C)) && fn_800CBB7C(fmt))
            clut = IG_P(self, 0x44);
    } else {
        if (fn_800CBB7C(IG_S(src, 0x2C)) && fn_800CBB7C(fmt) && IG_P(src, 0x44) != 0) {
            clut = fn_800B9F00(0);
            fn_800B9AB8(clut, IG_P(src, 0x44), 1);
        }
    }

    void* srcClut = IG_P(src, 0x44);
    if ((igU32)(fmt - 0xD) <= 3 || fmt == 0x22 || srcFmt == 0x22 || (igU32)(srcFmt - 0xD) <= 2 || srcFmt == 0x10) {
        // Block formats convert whole images: count is height << 16 | width.
        convert(buf, IG_P(src, 0x34), (IG_W(self, 0x0C) << 16) | (IG_W(self, 0x08) & 0xFFFF), srcClut);
        IG_B(self, 0x50) = 1;
    } else {
        igU8* in = (igU8*)IG_P(src, 0x34);
        igU8* out = buf;
        for (igU32 y = 0; y < IG_W(self, 0x0C); y++) {
            convert(out, in, IG_W(self, 0x08), srcClut);
            in += srcStride;
            out += IG_S(self, 0x4C);
        }
    }

    freeData(self);
    IG_P(self, 0x34) = buf;
    IG_B(self, 0x3C) = 1;
    if (fmt == 0x15 || fmt == 0x22 || (igU32)(fmt - 0x17) <= 2 || fmt == 0x16) {
        igS32 size2, out2, stride2;
        fn_800CB130(self, fmt, IG_W(self, 0x08), IG_W(self, 0x0C), &size2, &out2, &stride2);
        void* swapped = fn_8005A688(self, size2, 0x80);
        fn_800CC3D0(self, swapped);
        fn_8004B2E0(IG_P(self, 0x34));
        IG_P(self, 0x34) = swapped;
    }
    if (IG_P(self, 0x44) != clut) {
        if (clut)
            IG_W(clut, 4)++;
        releaseRef(IG_P(self, 0x44));
        IG_P(self, 0x44) = clut;
        releaseRef(IG_P(self, 0x44));
    }
    fn_800CA3BC(self);
    releaseString(dstName);
    releaseString(srcName);
    releaseRef(conv);
    return 1;
}
