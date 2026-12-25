// Engine unit .text 0x800BB7DC..0x800BC460: PNG image loading (libpng 1.0.8):
// clean-up, pixel format selection and the loader itself.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

#pragma auto_inline off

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
};

/* owns the creation reference */
struct ConverterHandle {
    Converter* p;
    ~ConverterHandle() {
        if (p != 0)
            p->release();
    }
};

class Clut : public igObject {
public:
    virtual void v50();
    virtual void set(igS32 fmt, igS32 numEntries, void* data); /* +0x54 */
};

struct Image {
    void* vtable;
    igU32 refCount;
    igU32 width;   /* +0x08 */
    igU32 height;  /* +0x0C */
    igS32 _10;
    igS32 _14;
    igS32 _18;
    igS32 _1C;
    igS32 _20;
    igS32 _24;
    igS32 _28;
    igS32 fmt;     /* +0x2C */
    igS32 size;    /* +0x30 */
    char* data;    /* +0x34 */
    igS32 _38;
    igU8 ownsData; /* +0x3C */
    igS32 _40;
    Clut* clut;    /* +0x44 */
    igS32 _48;
    igS32 stride;  /* +0x4C */
    igS32 _50;
    igS32 _54;
    igS32 _58;
    File* file;    /* +0x5C */
};

/* png_color_8 */
struct SignificantBits {
    igU8 red;
    igU8 green;
    igU8 blue;
    igU8 gray;
    igU8 alpha;
};

struct PngColor {
    igU8 red;
    igU8 green;
    igU8 blue;
};

extern "C" {
void* fn_8005A8B4(void* self);
void* fn_8005A688(void* self, igU32 size, igU32 align);
void fn_8005A814(void* self, void* block);
File* fn_80039850(void* pool);
void fn_8004B2E0(void* p);
Clut* fn_800B9F00(void* pool);
Converter* fn_800CD18C(void* pool);
igU8 fn_800CBB7C(igS32 id);
igU8 fn_800CBBC0(igS32 fmt);
void fn_800CB130(Image* self, igS32 fmt, igU32 width, igU32 height, igS32* size, igS32* out10, igS32* stride);
void fn_800CA3B0(void* obj);
void fn_800CB780(igS32 fmt, igS32* a, igS32* b, igS32* c, igS32* d, igS32* e, igS32* f, igS32* g);
void fn_800C85F0(void* obj, char** name);
void* fn_8004679C(void* memory);
char* fn_800468DC(void* pool, const char* text);
igU32 fn_80046988(igS32 size);
extern void* lbl_802333A8; /* string pool */
extern Image* lbl_8023A308; /* image being decoded, for the libpng callbacks */
extern char lbl_80209518[]; /* "rb" */
extern char lbl_8020951C[]; /* "1.0.8" */

/* libpng */
int fn_8015262C(const igU8* sig, igU32 start, igU32 num); /* png_sig_cmp */
void fn_801525D8(void* png, int numBytes);                /* png_set_sig_bytes */
void* fn_8015362C(const char* version, void* errorPtr, void* errorFn, void* warnFn, void* memPtr,
                  void* mallocFn, void* freeFn);          /* png_create_read_struct_2 */
void fn_8015361C(void* png, void* memPtr, void* mallocFn, void* freeFn); /* png_set_mem_fn */
void* fn_801527F8(void* png);                             /* png_create_info_struct */
void fn_80152848(void* png, void** info);                 /* png_destroy_info_struct */
void fn_801546AC(void** png, void** info, void** endInfo); /* png_destroy_read_struct */
void fn_80161E20(void** png, void** info);                /* png_destroy_write_struct */
void png_set_read_fn(void* png, void* io, void* readFn);
void png_read_info(void* png, void* info);
void png_get_IHDR(void* png, void* info, igU32* width, igU32* height, int* bitDepth, int* colorType,
                  int* interlace, int* compression, int* filter);
void fn_80153F10(void* png, void* info);                  /* png_read_update_info */
igU32 fn_801530D0(void* png, void* info, igU32 flag);     /* png_get_valid */
void fn_8015326C(void* png, void* info, SignificantBits** sbit); /* png_get_sBIT */
void fn_80153228(void* png, void* info, PngColor** palette, int* num); /* png_get_PLTE */
void fn_801532A8(void* png, void* info, igU8** trans, int* num, void** values); /* png_get_tRNS */
igS32 fn_801530F4(void* png, void* info);                 /* png_get_rowbytes */
void fn_80153F60(void* png, void* row, void* displayRow); /* png_read_row */
void png_read_end(void* png, void* info);

/* callbacks */
void fn_800BB6D8(void);
void fn_800BB704(void);
void fn_800BB730(void);
void fn_800BB784(void);
void fn_800BB788(void);

igU8 fn_800BC460(Image* self, void* png, void* info);
}

extern "C" igU8 fn_800BB7DC(Image* self, void* png, void* info, void* endInfo, void* rows, void* rowBuffer,
                            igU8 result, igU8 reading) {
    if (rows != 0)
        fn_8005A814(self, rows);
    if (rowBuffer != 0)
        fn_8005A814(self, rowBuffer);
    if (png != 0) {
        if (reading) {
            fn_801546AC(&png, &info, &endInfo);
        } else {
            fn_80152848(png, &endInfo);
            fn_80161E20(&png, &info);
        }
    }
    if (self->file != 0) {
        self->file->close();
        self->file->release();
    }
    if (self->file != 0)
        self->file->release();
    self->file = 0;
    return result;
}

/* Returns the destination pixel format for a PNG colour type and bit depth
 * (-1: unsupported) and stores the matching source format in *srcFmt. */
extern "C" igS32 fn_800BB8F4(Image* self, int bitDepth, int colorType, SignificantBits* sbit,
                             igS32* srcFmt) {
    *srcFmt = -1;
    igS32 result = -1;
    switch (colorType) {
    case 0: /* gray */
        switch (bitDepth) {
        case 1:
        case 2:
        case 4:
        case 8:
        case 16:
            *srcFmt = 0;
            result = *srcFmt;
            break;
        }
        break;
    case 2: /* RGB */
        switch (bitDepth) {
        case 8:
        case 16:
            *srcFmt = 5;
            result = *srcFmt;
            if (sbit != 0) {
                if (sbit->red == 3 && sbit->green == 3 && sbit->blue == 2)
                    result = 4;
                else if (sbit->red == 5 && sbit->green == 6 && sbit->blue == 5)
                    result = 0xA;
                else if (sbit->red == 8 && sbit->green == 8 && sbit->blue == 8)
                    result = 5;
            }
            break;
        }
        break;
    case 3: /* palette */
        switch (bitDepth) {
        case 8:
            *srcFmt = 0x10000;
            result = *srcFmt;
            break;
        case 1:
        case 2:
        case 4:
            *srcFmt = 0x10000;
            result = 0x10001;
            break;
        }
        break;
    case 4: /* gray + alpha */
        switch (bitDepth) {
        case 8:
        case 16:
            *srcFmt = 3;
            result = *srcFmt;
            if (sbit != 0) {
                if (sbit->gray == 4 && sbit->alpha == 4)
                    result = 2;
                else if (sbit->gray == 8 && sbit->alpha == 8)
                    result = 3;
            }
            break;
        }
        break;
    case 6: /* RGBA */
        switch (bitDepth) {
        case 8:
        case 16:
            *srcFmt = 7;
            result = *srcFmt;
            if (sbit != 0) {
                if (sbit->red == 5 && sbit->green == 5 && sbit->blue == 5 && sbit->alpha == 1)
                    result = 8;
                else if (sbit->red == 2 && sbit->green == 2 && sbit->blue == 2 && sbit->alpha == 2)
                    result = 6;
                else if (sbit->red == 4 && sbit->green == 4 && sbit->blue == 4 && sbit->alpha == 4)
                    result = 9;
                else if (sbit->red == 8 && sbit->green == 8 && sbit->blue == 8 && sbit->alpha == 8)
                    result = 7;
            }
            break;
        }
        break;
    }
    return result;
}

static inline char* internString(const char* text) {
    if (text == 0)
        return 0;
    if (lbl_802333A8 == 0) {
        void* memory = (void*)fn_80046988(0x10);
        if (memory != 0)
            memory = fn_8004679C(memory);
        lbl_802333A8 = memory;
    }
    return fn_800468DC(lbl_802333A8, text);
}

extern "C" igU8 fn_800BBB9C(Image* self, const char* name) {
    igU8 isSmallPalette = 0;
    if (self->data != 0 && self->ownsData)
        fn_8004B2E0(self->data);
    self->data = 0;

    File* file = fn_80039850(fn_8005A8B4(self));
    if (file != 0)
        file->addRef();
    if (self->file != 0)
        self->file->release();
    self->file = file;

    if (!self->file->open(name, lbl_80209518))
        return fn_800BB7DC(self, 0, 0, 0, 0, 0, 0, 1);
    igU8 sig[8];
    self->file->read(sig, 1, 4);
    igU8 isPng = !fn_8015262C(sig, 0, 4);
    if (!isPng)
        return fn_800BB7DC(self, 0, 0, 0, 0, 0, 0, 1);

    lbl_8023A308 = self;
    void* png = fn_8015362C(lbl_8020951C, 0, (void*)fn_800BB784, (void*)fn_800BB788, 0, (void*)fn_800BB6D8,
                            (void*)fn_800BB704);
    if (png == 0)
        return fn_800BB7DC(self, 0, 0, 0, 0, 0, 0, 1);
    fn_801525D8(png, 4);
    lbl_8023A308 = self;
    fn_8015361C(png, 0, (void*)fn_800BB6D8, (void*)fn_800BB704);
    void* info = fn_801527F8(png);
    if (info == 0)
        return fn_800BB7DC(self, png, 0, 0, 0, 0, 0, 1);
    void* endInfo = fn_801527F8(png);
    if (endInfo == 0)
        return fn_800BB7DC(self, png, info, 0, 0, 0, 0, 1);
    png_set_read_fn(png, self->file, (void*)fn_800BB730);
    png_read_info(png, info);

    igU32 width, height;
    int bitDepth, colorType, interlace, compression, filter;
    png_get_IHDR(png, info, &width, &height, &bitDepth, &colorType, &interlace, &compression, &filter);
    if ((colorType & 1) && bitDepth <= 4)
        isSmallPalette = 1;
    igU8 ok = fn_800BC460(self, png, info);
    if (!ok)
        return fn_800BB7DC(self, png, info, endInfo, 0, 0, ok, 1);
    fn_80153F10(png, info);

    igU32 newWidth, newHeight;
    int newDepth, newType, newInterlace, newCompression, newFilter;
    png_get_IHDR(png, info, &newWidth, &newHeight, &newDepth, &newType, &newInterlace, &newCompression,
                 &newFilter);
    SignificantBits* sbit = 0;
    if (fn_801530D0(png, info, 2))
        fn_8015326C(png, info, &sbit);
    if (newInterlace != 0)
        return fn_800BB7DC(self, png, info, endInfo, 0, 0, 0, 1);

    int numPalette = 0;
    PngColor* palette = 0;
    fn_80153228(png, info, &palette, &numPalette);
    igU8* trans;
    int numTrans;
    void* transValues;
    fn_801532A8(png, info, &trans, &numTrans, &transValues);
    if (numPalette > 0 && newType == 3) {
        bool hasTrans = fn_801530D0(png, info, 0x10) != 0;
        if (isSmallPalette && numPalette > 16)
            numPalette = 16;
        igU8* colors = (igU8*)fn_8005A688(self, numPalette * 4, 0x80);
        for (int i = 0; i < numPalette; i++) {
            colors[i * 4 + 0] = palette[i].red;
            colors[i * 4 + 1] = palette[i].green;
            colors[i * 4 + 2] = palette[i].blue;
            colors[i * 4 + 3] = 0xFF;
            if (i < numTrans && hasTrans)
                colors[i * 4 + 3] = trans[i];
        }
        void* pool = fn_8005A8B4(self);
        if (self->clut != 0)
            self->clut->release();
        self->clut = fn_800B9F00(pool);
        self->clut->set(7, numPalette, colors);
        fn_8005A814(self, colors);
    }

    igS32 srcFmt;
    self->fmt = fn_800BB8F4(self, newDepth, newType, sbit, &srcFmt);
    if (self->fmt == -1)
        return fn_800BB7DC(self, png, info, endInfo, 0, 0, 0, 1);
    if (isSmallPalette && fn_800CBB7C(self->fmt))
        self->fmt = 0x10001;
    self->width = newWidth;
    self->height = newHeight;
    igS32 rowSize = fn_801530F4(png, info);

    igS32 size, out10, stride;
    fn_800CB130(self, self->fmt, newWidth, newHeight, &size, &out10, &stride);
    self->size = size;
    self->_10 = out10;
    self->stride = stride;
    self->data = (char*)fn_8005A688(self, self->size, 0x80);
    self->ownsData = 1;
    fn_800CA3B0(self);

    igS32 a, b, c, d, e, f, g;
    fn_800CB780(self->fmt, &a, &b, &c, &d, &e, &f, &g);
    char* rowBuffer = 0;
    ConvertRow convert = 0;
    self->_40 = a;
    self->_48 = b;
    self->_1C = c;
    self->_20 = d;
    self->_24 = e;
    self->_28 = f;
    self->_54 = g;

    if (fn_800CBBC0(self->fmt) || isSmallPalette) {
        ConverterHandle converter;
        converter.p = fn_800CD18C(fn_8005A8B4(self));
        igS32 srcSize, srcOut10;
        fn_800CB130(self, srcFmt, newWidth, newHeight, &srcSize, &srcOut10, &rowSize);
        rowBuffer = (char*)fn_8005A688(self, rowSize, 0x80);
        convert = converter.p->getRowFunction(self->_18, self->fmt, 0);
    }

    char** rows = (char**)fn_8005A688(self, newHeight * 4, 0x80);
    char* row = self->data + self->size - self->stride;
    for (igU32 i = 0; i < newHeight; i++) {
        rows[i] = row;
        row -= self->stride;
    }
    for (igU32 y = 0; y < self->height; y++) {
        if (fn_800CBBC0(self->fmt)) {
            fn_80153F60(png, rowBuffer, 0);
            convert(rows[y], rowBuffer, self->width, 0);
        } else {
            fn_80153F60(png, rows[y], 0);
        }
    }
    png_read_end(png, endInfo);

    {
        igStringRef ref;
        ref._p = internString(name);
        fn_800C85F0(self, &ref._p);
    }
    return fn_800BB7DC(self, png, info, endInfo, rows, rowBuffer, 1, 1);
}
