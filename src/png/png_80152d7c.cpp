// DOL unit .text 0x80152D7C..0x80152E24: libpng 1.0.8 png.c png_handle_as_unknown.
#include "png/png_priv.h"

// The && in the null test is libpng's (sic).
int fn_80152D7C(png_structp png, u8* chunk_name) {
    int i;
    u8* p;

    if ((png == 0 && chunk_name == 0) || png->num_chunk_list <= 0) {
        return 0;
    }
    p = png->chunk_list + png->num_chunk_list * 5 - 5;
    for (i = png->num_chunk_list; i; i--, p -= 5) {
        if (!memcmp(chunk_name, p, 4)) {
            return (int)*(p + 4);
        }
    }
    return 0;
}
