// Engine unit .text 0x80006474..0x80006A18 (retail fn_80006474, fn_80006548).
// BMP header reader and BMP -> packed YUY2 converter (BT.601 limited range,
// rows flipped, 16-pixel padding). Flags: cflags_engine in configure.py.
// Equivalent, not matching: retail reads the little-endian BMP fields with
// lwz + byte swap; here they are assembled byte by byte so the C does not
// depend on the GameCube's byte order.

typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

extern "C" void OSReport(const char* msg, ...);
extern "C" void OSPanic(const char* file, int line, const char* msg, ...);

// Info block filled by fn_80006474 (fields at the retail offsets).
struct BmpInfo {
    u32 pixelOffset;   // 0x00: bfOffBits
    u32 width;         // 0x04
    u32 height;        // 0x08
    u16 bitCount;      // 0x0C
    u16 pad;           // 0x0E
    u32 compression;   // 0x10
    u32 unk14;         // 0x14, not read by the converter
    u32 paletteOffset; // 0x18: biSize + 14, the palette follows the info header
};

static u32 le32(const u8* p) {
    return (u32)p[0] | ((u32)p[1] << 8) | ((u32)p[2] << 16) | ((u32)p[3] << 24);
}

static u16 le16(const u8* p) {
    return (u16)(p[0] | (p[1] << 8));
}

extern "C" s32 fn_80006474(BmpInfo* info, const u8* file) {
    info->pixelOffset = le32(file + 0xA);
    info->width = le32(file + 0x12);
    info->height = le32(file + 0x16);
    info->bitCount = le16(file + 0x1C);
    info->compression = le32(file + 0x1E);
    info->paletteOffset = le32(file + 0xE) + 0xE;
    return 1;
}

// Clamp as retail does: values above hi go to hi, values below lo go to lo.
// The comparisons are made in f32.
static double clampf(double v, float lo, float hi) {
    if ((float)v > hi) return hi;
    if ((float)v < lo) return lo;
    return v;
}

extern "C" s32 fn_80006548(const BmpInfo* info, const u8* file, u8* out) {
    const u8* palette = file + info->paletteOffset;
    u32 stride = (((((u32)info->width * info->bitCount) + 7) >> 3) + 3) & ~3U;
    const u8* rowStart = file + info->pixelOffset + stride * (info->height - 1);
    u8* dst = out;
    u32 row;
    u32 col;

    for (row = 0; row < info->height; row++) {
        u8* rowDst = dst;
        const u8* src = rowStart;
        // Chroma history for the 1-2-1 filter: [0] is the previous pixel,
        // [1] the one before it. Set by the first pixel of each row.
        double cbPrev = 0.0, cbPrev2 = 0.0, crPrev = 0.0, crPrev2 = 0.0;
        double lastY = 0.0, lastCb = 0.0, lastCr = 0.0;

        for (col = 0; col < info->width; col++) {
            s32 b, g, r;
            switch (info->bitCount) {
            case 1: {
                const u8* e = palette + ((((s32)src[0] >> (7 - (col & 7))) * 4) & 4);
                b = e[0]; g = e[1]; r = e[2];
                break;
            }
            case 4: {
                const u8* e = palette + ((((s32)src[0] >> (4 - ((col * 4) & 4))) * 4) & 0x3C);
                b = e[0]; g = e[1]; r = e[2];
                break;
            }
            case 8: {
                const u8* e = palette + src[0] * 4;
                b = e[0]; g = e[1]; r = e[2];
                break;
            }
            case 24:
                b = src[0]; g = src[1]; r = src[2];
                break;
            default:
                OSReport("biBitCount %d is not supported\n", (s32)info->bitCount);
                OSPanic("bmp.c", 0xA5, "biBitCount %d is not supported\n");
                return 0;
            }

            double y = 0.5 + (16.0 + ((0.098 * b) + ((0.257 * r) + (0.504 * g))));
            double cb = 0.5 + (128.0 + ((0.439 * b) + ((-0.148 * r) - (0.291 * g))));
            double cr = 0.5 + (128.0 + -((0.071 * b) - ((0.439 * r) - (0.368 * g))));
            y = clampf(y, 16.0f, 235.0f);
            cb = clampf(cb, 16.0f, 240.0f);
            cr = clampf(cr, 16.0f, 240.0f);

            dst = rowDst + col * 2;
            dst[0] = (u8)(s32)y;
            if (col & 1) {
                // Odd pixel: U goes in byte -1 and V in byte +1 of the pair.
                dst[-1] = (u8)(s32)((0.25 * cb) + ((0.25 * cbPrev2) + (0.5 * cbPrev)));
                dst[1] = (u8)(s32)((0.25 * cr) + ((0.25 * crPrev2) + (0.5 * crPrev)));
            }
            if (col == 0) {
                cbPrev2 = cb;
                crPrev2 = cr;
            } else {
                cbPrev2 = cbPrev;
                crPrev2 = crPrev;
            }
            cbPrev = cb;
            crPrev = cr;
            lastY = y;
            lastCb = cb;
            lastCr = cr;

            // Source advance: 1 bpp per 8 pixels, 4 bpp per 2, else bitCount/8 bytes.
            if (info->bitCount == 1) {
                if ((col & 7) == 7) src += 1;
            } else if (info->bitCount == 4) {
                if (col & 1) src += 1;
            } else {
                src += (info->bitCount >> 3) & 0x1FFF;
            }
        }

        dst = rowDst + col * 2;
        if (col & 1) {
            // Odd width: the padding pixel repeats the last Y, chroma from the filter.
            dst[0] = (u8)(s32)lastY;
            dst[-1] = (u8)(s32)((0.25 * lastCb) + ((0.25 * cbPrev2) + (0.5 * cbPrev)));
            dst[1] = (u8)(s32)((0.25 * lastCr) + ((0.25 * crPrev2) + (0.5 * crPrev)));
            dst += 2;
            col++;
        }
        // Black pairs (Y 16, chroma 128) up to a multiple of 16 pixels.
        for (; col < ((info->width + 15) & ~15U); col += 2) {
            dst[0] = 0x10; dst[1] = 0x80; dst[2] = 0x10; dst[3] = 0x80;
            dst += 4;
        }
        rowStart -= stride;
        dst = rowDst + (((info->width + 15) * 2) & ~31U);
    }

    if (row & 1) {
        // Odd height: one black row, same padding as above.
        for (col = 0; col < ((info->width + 15) & ~15U); col += 2) {
            dst[0] = 0x10; dst[1] = 0x80; dst[2] = 0x10; dst[3] = 0x80;
            dst += 4;
        }
    }
    return 1;
}
