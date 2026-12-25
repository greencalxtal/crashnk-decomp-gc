// ig unit .text 0x800D75B4-0x800D7EEC: TGA image loader on top of the run length
// reader of ig_800d7320.cpp (object: stream +0x8, palette +0xC, raw palette
// +0x10, row buffer +0x14, +0x18/+0x1C run state, +0x20 bytes per pixel,
// +0x2C bytes per row).
// lbl_80210EE0: +0x0 pixel kind [imageType][bytesPerPixel - 1], +0x30 kind
// flags, +0x40 5 bit to 8 bit table.
#include "ig/ig_object.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))
#define VFN(obj, off, type) ((type)((*(void***)(obj))[(off) / 4]))

extern "C" {
extern igU8 lbl_80210EE0[];
extern char lbl_80210F74[];  // "rb"
extern char* lbl_801FC674;
void* fn_80039850(void* pool);
void* fn_800D7320(void* self, void* result);
void fn_800D74CC(void* self, igU8* out);
void* fn_8005A688(void* self, igU32 size, igU32 align);
void fn_8005A814(void* self, void* block);
void* fn_800B9F00(void* pool);
void fn_800CCF78(void* unused, void* self, igS32 fmt, igU32 width, igU32 height, igS32* size, igS32* out10,
                 igS32* stride);
void fn_800CCF70(void* unused, void* self, igS32 v);
void fn_800CC1CC(void* image, void* src, igS32 format, igS32 width, igS32 height);
igU8 fn_800CBB7C(igS32 mode);
void fn_800C8CD0(void* self, void* clut);
void* fn_8004B0E8(igU32 size);
void fn_8004B2E0(void* p);
void* memcpy(void* dst, const void* src, unsigned long n);
void* memset(void* dst, int value, unsigned long n);
}

typedef void* (*OpenFn)(void*, const char*, const char*);
typedef igS32 (*ReadFn)(void*, void*, igU32, igS32);
typedef void (*SeekFn)(void*, igS32, igS32);
typedef void (*ClutFn)(void*, igS32, igS32, void*);

/* Output format of a pixel kind; `rowBytes` enters as the width. */
extern "C" igS32 fn_800D75B4(void* self, igU32 kind, igS32 width, igS32* format, igS32* rowBytes, igS32* quality,
                             igU8* indexed) {
    *rowBytes = width;
    *indexed = 0;
    *quality = 100;
    switch (kind) {
    case 1:
        *format = 0x10000;
        break;
    case 6:
        *format = 0;
        break;
    case 2:
        *format = 0x10000;
        *rowBytes <<= 1;
        break;
    case 3:
        *format = 8;
        *rowBytes <<= 1;
        break;
    case 4:
        *format = 5;
        *rowBytes *= 3;
        break;
    case 5:
        *format = 7;
        *rowBytes <<= 2;
        break;
    case 7:
        *format = 0x10000;
        *indexed = 1;
        *rowBytes = 0x400;
        break;
    case 8:
        *format = 0x10000;
        *indexed = 1;
        *rowBytes = 0x400;
        break;
    case 12:
        *format = 0;
        *indexed = 1;
        *rowBytes = 0x400;
        break;
    case 9:
        *format = 8;
        *indexed = 1;
        *rowBytes = 0x400;
        break;
    case 10:
        *format = 5;
        *indexed = 1;
        *rowBytes = 0x400;
        break;
    case 11:
        *format = 7;
        *indexed = 1;
        *rowBytes = 0x400;
        break;
    default:
        *format = -1;
        *rowBytes = -1;
        *quality = -1;
        break;
    }
    return *format;
}

/* Loads the TGA file named by `file` (+0x8) into `image`. */
extern "C" void* fn_800D7718(void* self, void* file, void* image) {
    igObject* stream = (igObject*)fn_80039850(0);
    if (stream)
        stream->addRef();
    if (FLD(igObject*, self, 8))
        FLD(igObject*, self, 8)->release();
    FLD(igObject*, self, 8) = stream;
    FLD(igObject*, self, 8)->release();

    igObject* clut = 0;
    const char* name = FLD(char*, file, 8);
    stream = FLD(igObject*, self, 8);
    if (name == 0)
        name = lbl_801FC674;
    if (VFN(stream, 0x58, OpenFn)(stream, name, lbl_80210F74) == 0)
        return fn_800D7320(self, 0);

    igU8 header[0x12];
    stream = FLD(igObject*, self, 8);
    VFN(stream, 0x60, ReadFn)(stream, header, 1, 0x12);
    igU8 bottomUp = ((header[17] >> 5) & 1) ^ 1;
    igS32 palFirst = header[3] | (header[4] << 8);
    igS32 palLength = header[5] | (header[6] << 8);
    igS32 palEntry = header[7] >> 3;
    igU8 hasPalette = header[1];
    igU16 width = header[12] | (header[13] << 8);
    igU16 height = header[14] | (header[15] << 8);
    if (header[16] == 15)
        header[16] = 16;
    FLD(igS32, self, 0x20) = header[16] >> 3;
    igS32 kind = lbl_80210EE0[header[2] * 4 + FLD(igS32, self, 0x20) - 1];
    if (kind == 0)
        return fn_800D7320(self, 0);
    igU8 kindFlags = lbl_80210EE0[0x30 + kind];
    if (kind > 6) {
        FLD(igS32, self, 0x18) = 0;
        FLD(igS32, self, 0x1C) = 0;
    }
    stream = FLD(igObject*, self, 8);
    VFN(stream, 0x8C, SeekFn)(stream, header[0] + 0x12, 0);

    if (hasPalette != 0 && palLength > 0) {
        FLD(void*, self, 0xC) = fn_8005A688(self, palLength << 2, 0x80);
        igS32 rawSize = palLength * palEntry;
        FLD(void*, self, 0x10) = fn_8005A688(self, rawSize, 0x80);
        if (palFirst > 0) {
            stream = FLD(igObject*, self, 8);
            VFN(stream, 0x8C, SeekFn)(stream, palFirst, 1);
        }
        stream = FLD(igObject*, self, 8);
        VFN(stream, 0x60, ReadFn)(stream, FLD(void*, self, 0x10), 1, rawSize);
        igU8* src = FLD(igU8*, self, 0x10);
        igU8* dst = FLD(igU8*, self, 0xC);
        if (kindFlags & 1) {
            igS32 i;
            switch (palEntry) {
            case 2: {
                const igU8* expand = lbl_80210EE0 + 0x40;
                for (i = 0; i < palLength; i++) {
                    igU32 v = (src[0] << 8) | src[1];
                    src += 2;
                    dst[0] = expand[(v >> 10) & 0x1F];
                    dst[1] = expand[(v >> 5) & 0x1F];
                    dst[2] = expand[v & 0x1F];
                    dst[3] = 0xFF;
                    dst += 4;
                }
                break;
            }
            case 3:
                for (i = 0; i < palLength; i++) {
                    dst[2] = src[0];
                    dst[1] = src[1];
                    dst[0] = src[2];
                    src += 3;
                    dst[3] = 0xFF;
                    dst += 4;
                }
                break;
            case 4:
                for (i = 0; i < palLength; i++) {
                    dst[2] = src[0];
                    dst[1] = src[1];
                    dst[0] = src[2];
                    dst[3] = src[3];
                    src += 4;
                    dst += 4;
                }
                break;
            default:
                return fn_800D7320(self, 0);
            }
        }
        fn_8005A814(self, FLD(void*, self, 0x10));
        FLD(void*, self, 0x10) = 0;
        if (dst != FLD(igU8*, self, 0xC)) {
            clut = (igObject*)fn_800B9F00(0);
            VFN(clut, 0x58, ClutFn)(clut, 7, palLength, FLD(void*, self, 0xC));
        }
    }

    igS32 format;
    igS32 rowBytes;
    igS32 quality;
    igU8 indexed;
    format = fn_800D75B4(self, kind, width, &format, &rowBytes, &quality, &indexed);
    FLD(igS32, self, 0x2C) = rowBytes;
    if (format < 0)
        return fn_800D7320(self, 0);
    FLD(void*, self, 0x14) = fn_8005A688(self, FLD(igS32, self, 0x2C), 0x80);

    igS32 size;
    igS32 out10;
    igS32 stride;
    fn_800CCF78(self, image, format, width, height, &size, &out10, &stride);
    igU8* pixels = (igU8*)fn_8005A688(self, size, 0x80);
    igU8 pixel[4];
    memset(pixel, 0, 4);

    igU8* row = pixels;
    for (igS32 y = 0; y < height; y++) {
        igS32 i;
        switch (kind) {
        case 1:
        case 6:
            stream = FLD(igObject*, self, 8);
            VFN(stream, 0x60, ReadFn)(stream, row, 1, width);
            break;
        case 2: {
            stream = FLD(igObject*, self, 8);
            VFN(stream, 0x60, ReadFn)(stream, FLD(void*, self, 0x14), 1, FLD(igS32, self, 0x2C));
            igU8* src = FLD(igU8*, self, 0x14);
            for (i = 0; i < width; i++)
                row[i] = src[i * 2];
            break;
        }
        case 3:
            stream = FLD(igObject*, self, 8);
            VFN(stream, 0x60, ReadFn)(stream, row, 1, FLD(igS32, self, 0x2C));
            /* toggles the top bit of each big-endian 16 bit pixel */
            for (i = 0; i < width; i++)
                row[i * 2] ^= 0x80;
            break;
        case 4:
        case 5:
            stream = FLD(igObject*, self, 8);
            VFN(stream, 0x60, ReadFn)(stream, row, 1, FLD(igS32, self, 0x2C));
            break;
        case 7:
        case 8:
        case 12:
            for (i = 0; i < width; i++) {
                fn_800D74CC(self, pixel);
                row[i] = pixel[0];
            }
            break;
        case 9:
            for (i = 0; i < width; i++) {
                fn_800D74CC(self, pixel);
                row[i * 2] = pixel[0] ^ 0x80;
                row[i * 2 + 1] = pixel[1];
            }
            break;
        case 10:
            for (i = 0; i < width; i++)
                fn_800D74CC(self, pixel);
            break;
        case 11:
            for (i = 0; i < width; i++)
                fn_800D74CC(self, pixel);
            break;
        }
        row += stride;
    }

    if (!bottomUp) {
        void* tmp = fn_8004B0E8(stride);
        igU8* top = pixels;
        igU8* bottom = pixels + (height - 1) * stride;
        for (igS32 y = 0; y < height >> 1; y++) {
            memcpy(tmp, top, stride);
            memcpy(top, bottom, stride);
            memcpy(bottom, tmp, stride);
            top += stride;
            bottom -= stride;
        }
        fn_8004B2E0(tmp);
    }
    fn_800CCF70(self, image, (igS32)pixels);
    fn_800CC1CC(image, pixels, format, width, height);
    if (clut) {
        if (fn_800CBB7C(format))
            fn_800C8CD0(image, clut);
        clut->release();
    }
    return fn_800D7320(self, (void*)1);
}
