// ig unit .text 0x800CBFAC-0x800CBFF4
// Engine unit (1 function): halves the byte at +3 of each 4-byte record when
// mode == 7 (rounded up on odd values). Other modes do nothing.
#include "ig/ig_types.h"

extern "C" void fn_800CBFAC(igU8* rec, igS32 count, igS32 mode) {
    if (mode != 7)
        return;
    for (igS32 i = 0; i < count; i++, rec += 4) {
        igU8 b = rec[3];
        rec[3] = (igU8)((b >> 1) + (b & 1));
    }
}
