// Engine unit .text 0x800C9ACC..0x800CB780: igImage set-up, mip downsample,
// pixel access, upload and loading from file.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

#pragma auto_inline off

struct Image;

class File : public igObject {
public:
    virtual void v50();
    virtual void v54();
    virtual igU32 open(const char* name, const char* mode); /* +0x58 */
    virtual void close();                                   /* +0x5C */
    virtual void read(void* dst, igS32 size, igS32 count);  /* +0x60 */
};

typedef void (*ConvertRow)(void* dst, void* src, igU32 width, igS32 arg);

class Converter : public igObject {
public:
    virtual ConvertRow getRowFunction(igS32 from, igS32 to, igS32 arg); /* +0x50 */
    virtual void v54();
    virtual void upload7(void* data, igS32 size, igS32* state);  /* +0x58 */
    virtual void upload5(void* row, igS32 width, igS32* state);  /* +0x5C */
    virtual void upload8(void* data, igS32 size, igS32* state);  /* +0x60 */
    virtual void upload9(void* data, igS32 size, igS32* state);  /* +0x64 */
    virtual void upload10(void* data, igS32 size, igS32* state); /* +0x68 */
    virtual void upload4(void* data, igS32 size, igS32* state);  /* +0x6C */
    virtual void upload3(void* data, igS32 size, igS32* state);  /* +0x70 */
    virtual void upload6(void* data, igS32 size, igS32* state);  /* +0x74 */
    virtual void upload2(void* data, igS32 size, igS32* state);  /* +0x78 */
    virtual void upload11(void* data, igS32 size, igS32* state); /* +0x7C */
};

/* owns the creation reference */
struct ConverterHandle {
    Converter* p;
    ConverterHandle(Converter* c) : p(c) {}
    ~ConverterHandle() {
        if (p != 0)
            p->release();
    }
};

struct FileHandle {
    File* p;
    FileHandle(File* f) : p(f) {}
    ~FileHandle() {
        if (p != 0)
            p->release();
    }
};

struct Image : public igObject {
    virtual void copyFrom(Image* src, igS32 arg); /* +0x50 */
    virtual void v54();
    virtual void v58();
    virtual void v5C();
    virtual void v60();
    virtual void v64();
    virtual void v68();
    virtual void v6C();
    virtual void v70();
    virtual void v74();
    virtual void v78();
    virtual void v7C();
    virtual void v80();
    virtual void v84();
    virtual void v88();
    virtual void downsample(Image* src, igS32 point); /* +0x8C */
    virtual igU8 loadNamed(const char* name);         /* +0x90 */
    virtual igU8 loadHeader(File* file);              /* +0x94 */
    virtual void v98();
    virtual void v9C();
    virtual void adjustStride(igS32* stride);         /* +0xA0 */
    virtual igU8 load(File* file);                    /* +0xA4 */
    virtual igU8 uploaded();                          /* +0xA8 */

    igU32 width;   /* +0x08 */
    igU32 height;  /* +0x0C */
    igU32 comps;   /* +0x10 */
    igS32 _14;
    igS32 state;   /* +0x18 */
    igS32 _1C;
    igS32 _20;
    igS32 _24;
    igS32 _28;
    igS32 fmt;     /* +0x2C */
    igS32 size;    /* +0x30 */
    igU8* data;    /* +0x34 */
    void* _38;
    igU8 ownsData; /* +0x3C */
    igS32 _40;
    void* clut;    /* +0x44 */
    igS32 _48;
    igS32 stride;  /* +0x4C */
    igU8 _50;
    igS32 _54;
};

extern "C" {
void* fn_8005A8B4(void* self);
void* fn_8005A688(void* self, igU32 size, igU32 align);
void fn_8005A814(void* self, void* block);
File* fn_80039850(void* pool);
void fn_8004B2E0(void* p);
Converter* fn_800CD18C(void* pool);
void fn_800CB780(igS32 fmt, igS32* a, igS32* b, igS32* c, igS32* d, igS32* e, igS32* f, igS32* g);
igS32 fn_800CBB2C(igU32 comps);
igU8 fn_800CBB7C(igS32 fmt);
igU8 fn_800CBBC0(igS32 fmt);
igU8 fn_800CBF94(igS32 fmt);
igS32 fn_800CCE90(igS32 fmt);
void fn_800C85F0(void* obj, char** name);
void* fn_8004679C(void* memory);
char* fn_800468DC(void* pool, const char* text);
void* fn_80046988(igS32 size);
void* memcpy(void*, const void*, unsigned long);
extern void* lbl_802333A8;  /* string pool */
extern char lbl_8020FD64[]; /* "rb" */

void fn_800CA3BC(Image* self);
igS32 fn_800CB130(Image* self, igS32 fmt, igU32 width, igU32 height, igS32* size, igS32* comps, igS32* stride);
}

extern "C" void fn_800C9ACC(Image* self, igS32 fmt) {
    self->fmt = fmt;
    if (!fn_800CBF94(self->fmt)) {
        igS32 size, stride;
        igS32 a, b, c, d, e, f, g;
        igS32 comps;
        fn_800CB780(self->fmt, &a, &b, &c, &d, &e, &f, &g);
        self->_40 = a;
        self->_48 = b;
        self->_1C = c;
        self->_20 = d;
        self->_24 = e;
        self->_28 = f;
        self->_54 = g;
        fn_800CB130(self, self->fmt, self->width, self->height, &size, &comps, &stride);
        self->comps = comps;
    }
}

extern "C" void fn_800C9B8C(Image* self, Image* src) {
    if (!src)
        src = self;
    if (fn_800CBB7C(src->fmt))
        self->downsample(src, 1);
    else
        self->downsample(src, 0);
}

/* Halves src into self (next mip level): box filter, or point sample. */
extern "C" void fn_800C9C14(Image* self, Image* src, igS32 point) {
    ConverterHandle converter(fn_800CD18C(fn_8005A8B4(self)));
    ConvertRow toLinear = 0;
    ConvertRow fromLinear = 0;
    igU8* row0 = 0;
    igU8* out = 0;
    igU8* row1 = 0;
    igU8* dst;

    if (!src)
        src = self;
    if (src != self) {
        self->copyFrom(src, 0);
        dst = 0;
    } else {
        dst = self->data;
    }

    igU8* srcRow = src->data;
    igU32 w = src->width;
    igU32 h = src->height;
    igU32 comps = src->comps;
    igS32 state = src->state;
    igS32 srcStride = src->stride;
    igS32 fmt = src->fmt;
    igS32 tmpSize = src->size;
    igS32 tmpComps = comps;
    igS32 tmpStride = srcStride;

    if (fn_800CBBC0(src->fmt)) {
        igS32 linear = fn_800CCE90(fmt);
        fn_800CB130(self, linear, w, h, &tmpSize, &tmpComps, &tmpStride);
        row0 = (igU8*)fn_8005A688(self, tmpStride, 0x80);
        row1 = (igU8*)fn_8005A688(self, tmpStride, 0x80);
        toLinear = converter.p->getRowFunction(state, fmt, 1);
        fromLinear = converter.p->getRowFunction(state, fmt, 0);
        igS32 halfStride, halfSize;
        fn_800CB130(self, linear, w, h >> 1, &halfSize, &tmpComps, &halfStride);
        out = (igU8*)fn_8005A688(self, halfStride, 0x80);
    }

    if (w == 1 && h == 1) {
        if (src != self) {
            dst = (igU8*)fn_8005A688(self, srcStride, 0x80);
            self->ownsData = 1;
            memcpy(dst, src->data, srcStride);
        }
    } else if (w == 1 && h > 1) {
        igS32 size, stride, newComps;
        self->width = 1;
        self->height = h >> 1;
        fn_800CB130(self, fmt, self->width, self->height, &size, &newComps, &stride);
        self->size = size;
        self->comps = newComps;
        self->stride = stride;
        if (src != self) {
            dst = (igU8*)fn_8005A688(self, self->size, 0x80);
            self->ownsData = 1;
        }
        igU8* dstRow = dst;
        for (igU32 y = 0; y < h - 1; y += 2) {
            if (toLinear) {
                toLinear(row0, srcRow, w, 0);
                toLinear(row1, srcRow + srcStride, w, 0);
            } else {
                row0 = srcRow;
                out = dstRow;
                row1 = srcRow + srcStride;
            }
            igU32 i = 0;
            if (point == 0) {
                for (; i < comps; i++)
                    out[i] = (row0[i] + row1[i]) >> 1;
            } else {
                for (; i < comps; i++)
                    out[i] = row0[i];
            }
            if (fromLinear)
                fromLinear(dstRow, out, w, 0);
            srcRow += srcStride << 1;
            dstRow += self->stride;
        }
    } else if (w > 1 && h == 1) {
        igS32 size, stride, newComps;
        igU32 halfW = w >> 1;
        self->width = halfW;
        self->height = h;
        fn_800CB130(self, fmt, self->width, self->height, &size, &newComps, &stride);
        self->size = size;
        self->comps = newComps;
        self->stride = stride;
        if (src != self) {
            dst = (igU8*)fn_8005A688(self, self->size, 0x80);
            self->ownsData = 1;
        }
        if (toLinear) {
            toLinear(row0, srcRow, w, 0);
        } else {
            row0 = srcRow;
            out = dst;
        }
        igU32 o = 0;
        for (igU32 x = 0; x < w - 1; x += 2) {
            igU32 a = x * comps;
            igU32 b = (x + 1) * comps;
            igU32 i = 0;
            if (point == 0) {
                for (; i < comps; i++)
                    out[o + i] = (row0[a + i] + row0[b + i]) >> 1;
            } else {
                for (; i < comps; i++)
                    out[o + i] = row0[a + i];
            }
            o += comps;
        }
        if (fromLinear)
            fromLinear(dst, out, halfW, 0);
    } else {
        igS32 size, stride, newComps;
        igU32 halfW = w >> 1;
        self->width = halfW;
        self->height = h >> 1;
        fn_800CB130(self, fmt, self->width, self->height, &size, &newComps, &stride);
        self->size = size;
        self->comps = newComps;
        self->stride = stride;
        if (src != self) {
            dst = (igU8*)fn_8005A688(self, self->size, 0x80);
            self->ownsData = 1;
        }
        igU8* dstRow = dst;
        for (igU32 y = 0; y < h - 1; y += 2) {
            if (toLinear) {
                toLinear(row0, srcRow, w, 0);
                toLinear(row1, srcRow + srcStride, w, 0);
            } else {
                row0 = srcRow;
                out = dstRow;
                row1 = srcRow + srcStride;
            }
            igU32 o = 0;
            for (igU32 x = 0; x < w - 1; x += 2) {
                igU32 a = x * comps;
                igU32 b = (x + 1) * comps;
                igU8* d = out + o;
                igU8* p00 = row0 + a;
                igU8* p10 = row1 + a;
                igU8* p01 = row0 + b;
                igU8* p11 = row1 + b;
                igU32 i = 0;
                if (point == 0) {
                    for (; i < comps; i++)
                        d[i] = (p00[i] + p01[i] + p10[i] + p11[i]) >> 2;
                } else {
                    for (; i < comps; i++)
                        d[i] = p00[i];
                }
                o += comps;
            }
            if (fromLinear)
                fromLinear(dstRow, out, halfW, 0);
            dstRow += self->stride;
            srcRow += srcStride << 1;
        }
    }

    self->data = dst;
#ifdef PORT
    // Without a converter the rows point into the images. Retail frees them
    // anyway and its allocator survives it; the host one aborts.
    if (toLinear && fn_800CBBC0(src->fmt)) {
#else
    if (fn_800CBBC0(src->fmt)) {
#endif
        fn_8005A814(self, row0);
        fn_8005A814(self, out);
        fn_8005A814(self, row1);
    }
}

extern "C" void fn_800CA344(Image* self, igU8* data, igS32 size) {
    if (self->data != 0 && self->ownsData)
        fn_8004B2E0(self->data);
    self->data = data;
    self->ownsData = 0;
    fn_800CA3BC(self);
    self->size = size;
}

extern "C" void fn_800CA3B0(Image* self) {
    self->state = 0x67;
}

extern "C" void fn_800CA3BC(Image* self) {
    if (!fn_800CBF94(self->fmt)) {
        if (self->fmt < 0 && self->comps != 0 && self->comps < 5)
            self->fmt = fn_800CBB2C(self->comps);
        switch (self->fmt) {
        case 0xd:
        case 0xe:
        case 0xf:
        case 0x10:
        case 0x22:
            self->_50 = 1;
            break;
        }
        igS32 fmt = self->fmt;
        igS32 comps, size, stride;
        fn_800CB130(self, fmt, self->width, self->height, &size, &comps, &stride);
        self->size = size;
        self->stride = stride;
        igS32 a, b, c, d, e, f, g;
        fn_800CB780(fmt, &a, &b, &c, &d, &e, &f, &g);
        self->_40 = a;
        self->_48 = b;
        self->_1C = c;
        self->_20 = d;
        self->_24 = e;
        self->_28 = f;
        self->_54 = g;
        self->comps = comps;
    }
}

extern "C" void fn_800CA4E8(Image* self) {
    if (self->data != 0 && self->ownsData) {
        fn_8004B2E0(self->data);
        self->data = 0;
    }
    fn_800CA3BC(self);
    self->data = (igU8*)fn_8005A688(self, self->size, 0x80);
    self->ownsData = 1;
}

/* set one pixel */
extern "C" void fn_800CA558(Image* self, igS32 x, igS32 y, const void* pixel) {
    igS32 bytes = (self->_1C + self->_20 + self->_24 + self->_28 + self->_48 + self->_40 + self->_54) >> 3;
    memcpy(self->data + x * bytes + y * self->stride, pixel, bytes);
}

/* hands the pixels to the platform converter */
extern "C" igU8 fn_800CA5D0(Image* self) {
    igU8 result = 1;
    ConverterHandle converter(fn_800CD18C(fn_8005A8B4(self)));

    switch (self->fmt) {
    case 7:
        converter.p->upload7(self->data, self->width * self->height, &self->state);
        break;
    case 5: {
        igU8* row = self->data;
        for (igU32 n = self->height; n != 0; n--) {
            converter.p->upload5(row, self->width, &self->state);
            row += self->stride;
        }
        break;
    }
    case 8:
        converter.p->upload8(self->data, (self->stride >> 1) * self->height, &self->state);
        break;
    case 9:
        converter.p->upload9(self->data, (self->stride >> 1) * self->height, &self->state);
        break;
    case 4:
        converter.p->upload4(self->data, self->size, &self->state);
        break;
    case 0xb:
        converter.p->upload11(self->data, (self->stride >> 1) * self->height, &self->state);
        break;
    case 0xa:
        converter.p->upload10(self->data, (self->stride >> 1) * self->height, &self->state);
        break;
    case 3:
        converter.p->upload3(self->data, (self->stride >> 1) * self->height, &self->state);
        break;
    case 6:
        converter.p->upload6(self->data, self->size, &self->state);
        break;
    case 2:
        converter.p->upload2(self->data, self->size, &self->state);
        break;
    case 0xc:
    case 0x15:
    case 0x16:
    case 0x17:
    case 0x18:
    case 0x19:
    case 0x22:
        fn_800CA3B0(self);
        return 1;
    case 0:
    case 1:
    case 0xd:
    case 0xe:
    case 0xf:
    case 0x10:
    case 0x8001:
    case 0x10000:
    case 0x10001:
        break;
    default:
        result = 0;
        break;
    }
    if (result)
        result = self->uploaded();
    return result;
}

/* loader for the headerless-format file: size, components, width, height, pixels */
extern "C" igU8 fn_800CA904(Image* self, File* file) {
    file->read(&self->size, 4, 1);
    file->read(&self->comps, 4, 1);
    file->read(&self->width, 4, 1);
    file->read(&self->height, 4, 1);
    self->_14 = 1;
    self->data = (igU8*)fn_8005A688(self, self->size, 0x80);
    self->ownsData = 1;
    file->read(self->data, 1, self->size);
    file->close();
    switch (self->comps) {
    case 1:
        self->fmt = 0;
        break;
    case 2:
        self->fmt = 3;
        break;
    case 3:
        self->fmt = 5;
        break;
    case 4:
        self->fmt = 7;
        break;
    default:
        self->fmt = 5;
        self->comps = 3;
        break;
    }
    igS32 fmt = self->fmt;
    igS32 size, comps, stride;
    fn_800CB130(self, fmt, self->width, self->height, &size, &comps, &stride);
    self->stride = stride;
    igS32 a, b, c, d, e, f, g;
    fn_800CB780(fmt, &a, &b, &c, &d, &e, &f, &g);
    self->_40 = a;
    self->_48 = b;
    self->_1C = c;
    self->_20 = d;
    self->_24 = e;
    self->_28 = f;
    self->_54 = g;
    self->state = 0x64;
    return 1;
}

extern "C" igU8 fn_800CAB10(Image* self, File* file) {
    if (!self->loadHeader(file)) {
        igS32 unused;
        igU32 bits;
        file->read(&self->size, 4, 1);
        file->read(&self->width, 4, 1);
        file->read(&self->height, 4, 1);
        file->read(&self->comps, 4, 1);
        file->read(&self->_14, 4, 1);
        file->read(&bits, 4, 1);
        self->_1C = bits >> 24;
        self->_20 = (bits >> 16) & 0xFF;
        self->_24 = (bits >> 8) & 0xFF;
        self->_28 = bits & 0xFF;
        self->_54 = 0;
        self->_48 = 0;
        self->_40 = 0;
        file->read(&unused, 4, 1);
        file->read(&unused, 4, 1);
        self->data = (igU8*)fn_8005A688(self, self->size, 0x80);
        self->ownsData = 1;
        file->read(self->data, 1, self->size);
        file->close();
        self->fmt = fn_800CBB2C(self->comps);
    }
    igS32 fmt = self->fmt;
    igS32 size, comps, stride;
    fn_800CB130(self, fmt, self->width, self->height, &size, &comps, &stride);
    self->stride = stride;
    igS32 a, b, c, d, e, f, g;
    fn_800CB780(fmt, &a, &b, &c, &d, &e, &f, &g);
    self->_40 = a;
    self->_48 = b;
    self->_1C = c;
    self->_20 = d;
    self->_24 = e;
    self->_28 = f;
    self->_54 = g;
    self->state = 0x64;
    return 1;
}

/* The string table singleton is created on first use. */
inline char* internString(const char* s) {
    if (s == 0)
        return 0;
    if (!lbl_802333A8) {
        void* table = fn_80046988(16);
        if (table)
            table = fn_8004679C(table);
        lbl_802333A8 = table;
    }
    return fn_800468DC(lbl_802333A8, s);
}

/* adopts the interned string's reference */
struct NameRef {
    char* _p;
    NameRef(char* p) : _p(p) {}
    ~NameRef() {
        if (_p) {
            igStringHeader* h = (igStringHeader*)(_p - 8);
            if (--h->count == 0)
                fn_8006BD54(h->block, h);
        }
    }
};

inline void setName(Image* self, const char* name) {
    NameRef ref(internString(name));
    fn_800C85F0(self, &ref._p);
}

extern "C" igU8 fn_800CAD8C(Image* self, const char* name) {
    if (self->data != 0 && self->ownsData)
        fn_8004B2E0(self->data);
    self->data = 0;
    self->_40 = 0;
    self->_48 = 0;
    self->_1C = 0;
    self->_20 = 0;
    self->_24 = 0;
    self->_28 = 0;
    self->_54 = 0;
    setName(self, name);
    if (self->loadNamed(name) == 1) {
        if (self->fmt < 0) {
            self->fmt = fn_800CBB2C(self->comps);
            igS32 a, b, c, d, e, f, g;
            fn_800CB780(self->fmt, &a, &b, &c, &d, &e, &f, &g);
            self->_40 = a;
            self->_48 = b;
            self->_1C = c;
            self->_20 = d;
            self->_24 = e;
            self->_28 = f;
            self->_54 = g;
        }
        return 1;
    }

    FileHandle file(fn_80039850(fn_8005A8B4(self)));
    if (file.p->open(name, lbl_8020FD64) == 0)
        return 0;
    igS32 magic;
    file.p->read(&magic, 4, 1);
    switch (magic) {
    case 0x1F295FF4:
    case (igS32)0xF45F291F:
        return self->load(file.p);
    case 0x312A57F2:
    case (igS32)0xF2572A31:
        return fn_800CAB10(self, file.p);
    default:
        file.p->close();
        return 0;
    }
}

extern "C" void fn_800CB0D4(Image* self) {
    if (self->_38 != 0)
        fn_8005A814(self, self->_38);
    if (self->data != 0 && self->ownsData) {
        fn_8004B2E0(self->data);
        self->data = 0;
    }
}

/* number of 4x4 (or 4x8) blocks along one side, at least 1 */
inline igS32 atLeast1(igS32 n) { return n > 1 ? n : 1; }

/* block formats: bytes per row of blocks is x << rowShift, size x * y << sizeShift */
#define BLOCKS(n, yShift, sizeShift, rowShift)     \
    {                                              \
        *comps = n;                                \
        igS32 w = width >> 2;                      \
        igS32 h = height >> yShift;                \
        igS32 x = atLeast1(w);                     \
        igS32 y = atLeast1(h);                     \
        *size = (x * y) << sizeShift;              \
        *stride = x << rowShift;                   \
        return *size;                              \
    }
/* same, the height only shifted after the width is clamped */
#define BLOCKS4(sizeShift, rowShift)               \
    {                                              \
        *comps = 4;                                \
        igS32 x = atLeast1(width >> 2);            \
        igS32 y = atLeast1(height >> 2);           \
        *size = (x * y) << sizeShift;              \
        *stride = x << rowShift;                   \
        return *size;                              \
    }
#define LINEAR(n, bytes) \
    *comps = n;          \
    *stride = bytes;     \
    break;

/* size, component count and row stride of an image of the given format */
extern "C" igS32 fn_800CB130(Image* self, igS32 fmt, igU32 width, igU32 height, igS32* size, igS32* comps,
                             igS32* stride) {
    if (fmt == 0x8000)
        return -1;
    switch (fmt) {
    case 0x0:
        LINEAR(1, width)
    case 0x1:
        LINEAR(1, width)
    case 0x2:
        LINEAR(2, width)
    case 0x3:
        LINEAR(2, width * 2)
    case 0x4:
        LINEAR(3, width)
    case 0x5:
        LINEAR(3, width * 3)
    case 0x11:
        LINEAR(1, width)
    case 0x12:
        LINEAR(2, width * 2)
    case 0x13:
        LINEAR(3, width * 3)
    case 0x14:
        LINEAR(4, width * 4)
    case 0x6:
        LINEAR(4, width)
    case 0x7:
        LINEAR(4, width * 4)
    case 0x8:
        LINEAR(4, width * 2)
    case 0xa:
        LINEAR(3, width * 2)
    case 0x9:
        LINEAR(4, width * 2)
    case 0xb:
        LINEAR(4, width * 2)
    case 0x10000:
        LINEAR(1, width)
    case 0x10001:
        LINEAR(1, (width + 1) >> 1)
    case 0x10002:
        LINEAR(2, width * 2)
    case 0xc:
    case 0x15:
        BLOCKS(4, 2, 5, 3)
    case 0x18:
        BLOCKS(2, 2, 5, 3)
    case 0x17:
        BLOCKS(1, 3, 5, 2)
    case 0x19:
        BLOCKS(2, 3, 5, 2)
    case 0x16:
        BLOCKS(3, 2, 5, 3)
    case 0x1a:
        BLOCKS(1, 3, 6, 2)
    case 0x1b:
        BLOCKS(1, 2, 5, 3)
    case 0x1c:
        BLOCKS(1, 2, 6, 4)
    case 0xd:
    case 0xe:
    case 0x22:
        BLOCKS4(3, 3)
    case 0xf:
    case 0x10:
        BLOCKS4(4, 4)
    case 0x1d:
        LINEAR(2, width * 2)
    case 0x1e:
        LINEAR(2, width * 4)
    case 0x1f:
        LINEAR(3, width * 2)
    case 0x20:
        LINEAR(4, width * 4)
    case 0x21:
        LINEAR(4, width * 4)
    default:
        return *size;
    }
    self->adjustStride(stride);
    *size = height * *stride;
    return *size;
}
