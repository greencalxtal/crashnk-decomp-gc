// ig unit .text 0x800CC3D0-0x800CC6E4
// Engine unit (1 function): rearranges a linear image at +0x34 into GameCube
// texture tiles in dst, for 4, 8, 16 and 32 bits per pixel.
#include "ig/ig_types.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))

extern "C" void fn_800CC330(void* self, igU8* dst);

extern "C" void fn_800CC3D0(void* self, igU8* dst) {
    if (FLD(igU8, self, 0x50) != 0) {
        fn_800CC330(self, dst);
        return;
    }
    igS32 bpp = FLD(igS32, self, 0x1c) + (FLD(igS32, self, 0x20) + FLD(igS32, self, 0x24) +
                                          FLD(igS32, self, 0x28) + FLD(igS32, self, 0x48) +
                                          FLD(igS32, self, 0x40) + FLD(igS32, self, 0x54));
    igU32 th;
    igU32 tw;
    igU32 planes;
    switch (bpp) {
    case 4:
        th = 8;
        tw = 8;
        planes = 1;
        break;
    case 8:
        th = 4;
        tw = 8;
        planes = 2;
        break;
    case 16:
        th = 4;
        tw = 4;
        planes = 4;
        break;
    case 32:
        th = 4;
        tw = 4;
        planes = 8;
        break;
    default:
        return;
    }
    igU32 width = (FLD(igU32, self, 0x8) + (tw - 1)) & ~(tw - 1);
    igU32 height = (FLD(igU32, self, 0xc) + (th - 1)) & ~(th - 1);
    igU8* src = FLD(igU8*, self, 0x34);
    igU32 cols = width / tw;
    igU32 rows = height / th;
    for (igU32 ty = 0; ty < rows; ty++) {
        for (igU32 tx = 0; tx < cols; tx++) {
            igU8* out = dst + ((tw * (tx + ty * cols) * th * planes) >> 1);
            igU32 x = tx * tw;
            switch (bpp) {
            case 4:
                for (igU32 y = 0; y < th; y++) {
                    igU32 line = width * (ty * th + y);
                    for (igU32 i = 0; i < tw; i += 2) {
                        out[(i + y * tw) >> 1] = src[(x + i + line) >> 1];
                    }
                }
                break;
            case 8:
                for (igU32 y = 0; y < th; y++) {
                    igU32 line = width * (ty * th + y);
                    for (igU32 i = 0; i < tw; i++) {
                        out[y * tw + i] = src[x + i + line];
                    }
                }
                break;
            case 16:
                for (igU32 y = 0; y < th; y++) {
                    igU32 line = width * (ty * th + y);
                    for (igU32 i = 0; i < tw; i++) {
#ifdef PORT
                        // GX reads texels big-endian
                        ((igU16*)out)[y * tw + i] = __builtin_bswap16(((igU16*)src)[x + i + line]);
#else
                        ((igU16*)out)[y * tw + i] = ((igU16*)src)[x + i + line];
#endif
                    }
                }
                break;
            case 32:
                for (igU32 y = 0; y < th; y++) {
                    igU32 line = width * (ty * th + y);
                    for (igU32 i = 0; i < tw; i++) {
#ifdef PORT
                        // memory order, not a host word: AR half, then GB half
                        ((igU16*)out)[y * tw + i] = ((igU16*)src)[(x + i + line) * 2];
                        ((igU16*)(out + 0x20))[y * tw + i] = ((igU16*)src)[(x + i + line) * 2 + 1];
#else
                        igU32 pixel = ((igU32*)src)[x + i + line];
                        ((igU16*)out)[y * tw + i] = pixel >> 16;
                        ((igU16*)(out + 0x20))[y * tw + i] = pixel;
#endif
                    }
                }
                break;
            }
        }
    }
}
