// Engine unit .text 0x800BC460..0x800BC550: fn_800BC460, the PNG read-info
// step of the libpng 1.0.8 loader (continues ig_800bb7dc.cpp).
// Flags: cflags_engine (GC/2.7). The first argument (r3) is never read.

#include "ig/ig_types.h"

extern "C" {
void png_get_IHDR(void* png, void* info, igU32* width, igU32* height, int* bitDepth, int* colorType,
                  int* interlace, int* compression, int* filter);
void fn_80154B20(void* png);
void fn_80160D5C(void* png);
void fn_80154B30(void* png);
void fn_80154B40(void* png);
void fn_80154B50(void* png, void* fn);
igU32 fn_801530D0(void* png, void* info, igU32 flag);
void fn_800BB78C(void);
}

extern "C" igU8 fn_800BC460(void* self, void* png, void* info) {
    igU32 width;
    igU32 height;
    int bitDepth;
    int colorType;
    int interlace;
    int compression;
    int filter;
    (void)self;
    png_get_IHDR(png, info, &width, &height, &bitDepth, &colorType, &interlace, &compression, &filter);
    fn_80154B20(png);
    if (bitDepth < 8 && colorType == 3)
        fn_80160D5C(png);
    if (bitDepth < 8 && colorType == 0)
        fn_80154B30(png);
    if (fn_801530D0(png, info, 0x10) != 0 && !(colorType & 4) && !(colorType & 1))
        fn_80154B40(png);
    fn_80154B50(png, (void*)fn_800BB78C);
    return 1;
}
