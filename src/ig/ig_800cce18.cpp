// ig unit .text 0x800CCE18-0x800CCE90
// Engine unit (1 function): unpacks n nibbles from src into dst, one per byte,
// walking both buffers from the end.
#include "ig/ig_types.h"

extern "C" void fn_800CCE18(igU8* dst, igU8* src, igS32 n) {
    igU8* d = dst + (n - 1);
    igU8* s = src + (((n + 1) >> 1) - 1);
    igS32 odd = 0;
    if (n & 1) {
        igU8 t = *s;
        odd = 1;
        s -= 1;
        *d = (igU8)((t >> 4) & 0xF);
        d -= 1;
    }
    igU32 ctr = (igU32)((n + 1) - odd) >> 1;
    if (odd < n) {
        do {
            igU8 t = *s;
            s -= 1;
            d[0] = (igU8)((t >> 4) & 0xF);
            d[-1] = (igU8)(t & 0xF);
            d -= 2;
            ctr--;
        } while (ctr != 0);
    }
}
