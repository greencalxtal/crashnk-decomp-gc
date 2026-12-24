// ig unit .text 0x800CCD74-0x800CCE18
// Engine unit (1 function): packs pairs of source bytes into one byte each
// (high nibble from src[1], low nibble from src[0]); an odd tail byte keeps its
// high nibble.
#include "ig/ig_types.h"

extern "C" void fn_800CCD74(igU8* dst, igU8* src, igS32 n) {
    igS32 done = 0;
    if (n > 1) {
        for (igS32 k = 0; k < (n >> 1); k++) {
            *dst++ = (igU8)(((src[1] << 4) & 0xF0) | (src[0] & 0xF));
            src += 2;
            done += 2;
        }
    }
    if (done < n)
        *dst = (igU8)((*src << 4) & 0xF0);
}
